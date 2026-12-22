#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace Impacto::Discord {

enum class Opcode : uint32_t {
  Handshake = 0,
  Frame = 1,
  Close = 2,
  Ping = 3,
  Pong = 4,
};

struct Message {
  Opcode Op;
  std::string Payload;
};

class IpcConnection {
 public:
  IpcConnection() = default;
  ~IpcConnection() { Disconnect(); }

  IpcConnection(IpcConnection const&) = delete;
  IpcConnection& operator=(IpcConnection const&) = delete;

  bool Connect();
  void Disconnect();
  bool IsConnected() const { return Handle != InvalidHandle; }

  bool Send(Opcode op, std::string_view payload);
  bool Receive();
  std::optional<Message> NextMessage();

  static int64_t GetProcessId();

 private:
  static constexpr intptr_t InvalidHandle = -1;

  bool Write(std::string_view data);

  intptr_t Handle = InvalidHandle;
  std::string ReadBuffer;
};

}  // namespace Impacto::Discord
