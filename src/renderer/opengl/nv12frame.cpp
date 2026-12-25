#include "nv12frame.h"
#include "../../log.h"

#include <glad/glad.h>

namespace Impacto {
namespace OpenGL {

void GLNV12Frame::Init(float width, float height) {
  Width = width;
  Height = height;
  GLuint yuv[2];

  GLint prevTex = 0;
  glGetIntegerv(GL_TEXTURE_BINDING_2D, &prevTex);

  glGenTextures(2, yuv);
  LumaId = yuv[0];

  glBindTexture(GL_TEXTURE_2D, LumaId);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, (GLsizei)Width, (GLsizei)Height, 0,
               GL_RED, GL_UNSIGNED_BYTE, nullptr);
  CbCrId = yuv[1];
  glBindTexture(GL_TEXTURE_2D, CbCrId);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RG8, (GLsizei)(Width / 2),
               (GLsizei)(Height / 2), 0, GL_RG, GL_UNSIGNED_BYTE, nullptr);

  glBindTexture(GL_TEXTURE_2D, prevTex);
}

void Impacto::OpenGL::GLNV12Frame::Submit(const void* luma, int lumaStride,
                                          const void* cbcr, int cbcrStride) {
  glBindTexture(GL_TEXTURE_2D, LumaId);
  glPixelStorei(GL_UNPACK_ROW_LENGTH, lumaStride);
  glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, (GLsizei)Width, (GLsizei)Height,
                  GL_RED, GL_UNSIGNED_BYTE, luma);

  glBindTexture(GL_TEXTURE_2D, CbCrId);
  glPixelStorei(GL_UNPACK_ROW_LENGTH, cbcrStride / 2);
  glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, (GLsizei)(Width / 2),
                  (GLsizei)(Height / 2), GL_RG, GL_UNSIGNED_BYTE, cbcr);
  glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
}

void GLNV12Frame::Release() {
  GLuint yuv[2];
  yuv[0] = LumaId;
  yuv[1] = CbCrId;
  glDeleteTextures(2, yuv);
}

}  // namespace OpenGL
}  // namespace Impacto