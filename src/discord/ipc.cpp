#include "ipc.h"

#include <algorithm>
#include <array>
#include <cstdlib>
#include <cstring>
#include <vector>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <cerrno>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#endif

namespace Impacto::Discord {

constexpr int PipeCount = 10;
constexpr size_t HeaderSize = sizeof(uint32_t) * 2;

#ifdef _WIN32

static HANDLE ToHandle(const intptr_t handle) {
  return reinterpret_cast<HANDLE>(handle);
}

bool IpcConnection::Connect() {
  Disconnect();

  for (int i = 0; i < PipeCount; i++) {
    const std::wstring path = L"\\\\?\\pipe\\discord-ipc-" + std::to_wstring(i);
    const HANDLE pipe = CreateFileW(path.c_str(), GENERIC_READ | GENERIC_WRITE,
                                    0, nullptr, OPEN_EXISTING, 0, nullptr);
    if (pipe != INVALID_HANDLE_VALUE) {
      Handle = reinterpret_cast<intptr_t>(pipe);
      return true;
    }
  }

  return false;
}

void IpcConnection::Disconnect() {
  if (IsConnected()) CloseHandle(ToHandle(Handle));
  Handle = InvalidHandle;
  ReadBuffer.clear();
}

bool IpcConnection::Write(std::string_view data) {
  while (!data.empty()) {
    DWORD written = 0;
    if (!WriteFile(ToHandle(Handle), data.data(),
                   static_cast<DWORD>(data.size()), &written, nullptr) ||
        written == 0) {
      return false;
    }
    data.remove_prefix(written);
  }
  return true;
}

bool IpcConnection::Receive() {
  if (!IsConnected()) return false;

  while (true) {
    DWORD available = 0;
    if (!PeekNamedPipe(ToHandle(Handle), nullptr, 0, nullptr, &available,
                       nullptr)) {
      return false;
    }
    if (available == 0) return true;

    std::array<char, 4096> chunk;
    const DWORD toRead = std::min(available, static_cast<DWORD>(chunk.size()));
    DWORD read = 0;
    if (!ReadFile(ToHandle(Handle), chunk.data(), toRead, &read, nullptr) ||
        read == 0) {
      return false;
    }
    ReadBuffer.append(chunk.data(), read);
  }
}

int64_t IpcConnection::GetProcessId() {
  return static_cast<int64_t>(GetCurrentProcessId());
}

#else

static std::vector<std::string> GetSocketDirectories() {
  std::string base = "/tmp";
  for (char const* const variable :
       {"XDG_RUNTIME_DIR", "TMPDIR", "TMP", "TEMP"}) {
    char const* const value = std::getenv(variable);
    if (value != nullptr && *value != '\0') {
      base = value;
      break;
    }
  }
  while (base.size() > 1 && base.back() == '/') base.pop_back();

  return {
      base,
      base + "/app/com.discordapp.Discord",
      base + "/.flatpak/com.discordapp.Discord/xdg-run",
      base + "/snap.discord",
  };
}

bool IpcConnection::Connect() {
  Disconnect();

  for (std::string const& directory : GetSocketDirectories()) {
    for (int i = 0; i < PipeCount; i++) {
      const std::string path = directory + "/discord-ipc-" + std::to_string(i);

      sockaddr_un address{};
      address.sun_family = AF_UNIX;
      if (path.size() >= sizeof(address.sun_path)) continue;
      std::memcpy(address.sun_path, path.c_str(), path.size() + 1);

      const int fd = socket(AF_UNIX, SOCK_STREAM, 0);
      if (fd < 0) return false;

#ifdef SO_NOSIGPIPE
      const int noSigPipe = 1;
      setsockopt(fd, SOL_SOCKET, SO_NOSIGPIPE, &noSigPipe, sizeof(noSigPipe));
#endif

      if (connect(fd, reinterpret_cast<sockaddr const*>(&address),
                  sizeof(address)) == 0) {
        Handle = fd;
        return true;
      }
      close(fd);
    }
  }

  return false;
}

void IpcConnection::Disconnect() {
  if (IsConnected()) close(static_cast<int>(Handle));
  Handle = InvalidHandle;
  ReadBuffer.clear();
}

bool IpcConnection::Write(std::string_view data) {
#ifdef MSG_NOSIGNAL
  constexpr int flags = MSG_NOSIGNAL;
#else
  constexpr int flags = 0;
#endif

  while (!data.empty()) {
    const ssize_t written =
        send(static_cast<int>(Handle), data.data(), data.size(), flags);
    if (written < 0 && errno == EINTR) continue;
    if (written <= 0) return false;
    data.remove_prefix(static_cast<size_t>(written));
  }
  return true;
}

bool IpcConnection::Receive() {
  if (!IsConnected()) return false;

  while (true) {
    std::array<char, 4096> chunk;
    const ssize_t read = recv(static_cast<int>(Handle), chunk.data(),
                              chunk.size(), MSG_DONTWAIT);
    if (read > 0) {
      ReadBuffer.append(chunk.data(), static_cast<size_t>(read));
      continue;
    }
    if (read == 0) return false;
    if (errno == EINTR) continue;
    return errno == EAGAIN || errno == EWOULDBLOCK;
  }
}

int64_t IpcConnection::GetProcessId() { return static_cast<int64_t>(getpid()); }

#endif

bool IpcConnection::Send(const Opcode op, const std::string_view payload) {
  if (!IsConnected()) return false;

  const std::array<uint32_t, 2> header{static_cast<uint32_t>(op),
                                       static_cast<uint32_t>(payload.size())};
  static_assert(sizeof(header) == HeaderSize);

  std::string packet(HeaderSize, '\0');
  std::memcpy(packet.data(), header.data(), HeaderSize);
  packet.append(payload);
  return Write(packet);
}

std::optional<Message> IpcConnection::NextMessage() {
  if (ReadBuffer.size() < HeaderSize) return std::nullopt;

  std::array<uint32_t, 2> header;
  std::memcpy(header.data(), ReadBuffer.data(), HeaderSize);

  const size_t packetSize = HeaderSize + header[1];
  if (ReadBuffer.size() < packetSize) return std::nullopt;

  Message message{
      .Op = static_cast<Opcode>(header[0]),
      .Payload = ReadBuffer.substr(HeaderSize, header[1]),
  };
  ReadBuffer.erase(0, packetSize);
  return message;
}

}  // namespace Impacto::Discord
