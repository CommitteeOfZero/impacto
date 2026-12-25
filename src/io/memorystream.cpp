#include "memorystream.h"

#include <algorithm>

namespace Impacto {
namespace Io {

MemoryStream::~MemoryStream() {
  if (FreeOnClose) free(Memory);
}

MemoryStream::MemoryStream(void* mem, int64_t size, bool freeOnClose)
    : Memory(mem), FreeOnClose(freeOnClose) {
  Meta.Size = size;
  IsMemory = true;
}

int64_t MemoryStream::Read(void* buffer, int64_t sz) {
  if (sz < 0) return IoError_Fail;
  if (Position == Meta.Size) return IoError_Eof;
  if (buffer == nullptr) return 0;
  sz = std::min(Meta.Size - Position, sz);
  memcpy(buffer, (uint8_t*)Memory + Position, sz);
  Position += sz;
  return sz;
}

int64_t MemoryStream::Write(const void* buffer, int64_t sz, size_t cnt) {
  if (sz < 0) return IoError_Fail;
  if (Position == Meta.Size) return IoError_Eof;
  if (buffer == nullptr) return 0;
  int64_t bytesToWrite = std::min(Meta.Size - Position, sz * (int64_t)cnt);
  memcpy((uint8_t*)Memory + Position, buffer, bytesToWrite);
  Position += bytesToWrite;
  return bytesToWrite;
}

int64_t MemoryStream::Seek(int64_t offset, int origin) {
  int64_t newPos = Position;
  if (origin == IoSeek::Set) {
    newPos = offset;
  } else if (origin == IoSeek::Cur) {
    newPos += offset;
  } else if (origin == IoSeek::End) {
    newPos = Meta.Size - offset;
  } else {
    return IoError_Fail;
  }
  if (newPos < 0 || newPos > Meta.Size) return IoError_Fail;
  Position = newPos;
  return newPos;
}

IoError MemoryStream::Duplicate(Stream** outStream) {
  MemoryStream* result = new MemoryStream(*this);
  result->FreeOnClose = false;
  *outStream = (Stream*)result;
  return IoError_OK;
}

}  // namespace Io
}  // namespace Impacto