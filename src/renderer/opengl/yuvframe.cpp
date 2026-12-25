#include "yuvframe.h"
#include "../../log.h"

#include <glad/glad.h>

namespace Impacto {
namespace OpenGL {

void GLYUVFrame::Init(float width, float height) {
  Width = width;
  Height = height;
  GLuint yuv[3];

  GLint prevTex = 0;
  glGetIntegerv(GL_TEXTURE_BINDING_2D, &prevTex);

  glGenTextures(3, yuv);
  LumaId = yuv[0];
  glBindTexture(GL_TEXTURE_2D, LumaId);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, (GLsizei)Width, (GLsizei)Height, 0,
               GL_RED, GL_UNSIGNED_BYTE, nullptr);

  CbId = yuv[1];
  glBindTexture(GL_TEXTURE_2D, CbId);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, (GLsizei)(Width / 2),
               (GLsizei)(Height / 2), 0, GL_RED, GL_UNSIGNED_BYTE, nullptr);

  CrId = yuv[2];
  glBindTexture(GL_TEXTURE_2D, CrId);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, (GLsizei)(Width / 2),
               (GLsizei)(Height / 2), 0, GL_RED, GL_UNSIGNED_BYTE, nullptr);

  glBindTexture(GL_TEXTURE_2D, prevTex);
}

void GLYUVFrame::Submit(const void* luma, const void* cb, const void* cr) {
  glBindTexture(GL_TEXTURE_2D, LumaId);
  glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, (GLsizei)Width, (GLsizei)Height,
                  GL_RED, GL_UNSIGNED_BYTE, luma);

  glBindTexture(GL_TEXTURE_2D, CbId);
  glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, (GLsizei)(Width / 2),
                  (GLsizei)(Height / 2), GL_RED, GL_UNSIGNED_BYTE, cb);

  glBindTexture(GL_TEXTURE_2D, CrId);
  glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, (GLsizei)(Width / 2),
                  (GLsizei)(Height / 2), GL_RED, GL_UNSIGNED_BYTE, cr);
}

void GLYUVFrame::Release() {
  GLuint yuv[3];
  yuv[0] = LumaId;
  yuv[1] = CbId;
  yuv[2] = CrId;
  glDeleteTextures(3, yuv);
}

}  // namespace OpenGL
}  // namespace Impacto