#include "wave.h"

#include "../profile/game.h"
#include "../util.h"

namespace Impacto {
namespace Effects {

void Init() {
  WaveBG.Init();
  WaveEFF.Init();
  WaveCHA.Init();
}

void BGWave::Init() {
  const auto& waveEffects = Profile::WaveEffects::Get();
  WaveData.resize(waveEffects.WaveMaxCount);
  WavePos.resize((size_t)waveEffects.BGWaveGridSize.x *
                 (size_t)waveEffects.BGWaveGridSize.y);
  Vertices.resize((size_t)waveEffects.BGWaveGridSize.x *
                  (size_t)waveEffects.BGWaveGridSize.y);
  Indices.resize((waveEffects.BGWaveGridSize.x * 2 + 2) *
                     (waveEffects.BGWaveGridSize.y - 1) -
                 2);

  // triangle strips with degenerate triangles for restarting a row
  size_t i = 0;
  for (uint16_t y = 0; y < waveEffects.BGWaveGridSize.y - 1; y++) {
    for (uint16_t x = 0; x < waveEffects.BGWaveGridSize.x; x++) {
      const uint16_t firstIndex = y * waveEffects.BGWaveGridSize.x + x;
      Indices[i++] = firstIndex;
      Indices[i++] = firstIndex + waveEffects.BGWaveGridSize.x;
    }

    if (y != waveEffects.BGWaveGridSize.y - 2) {
      const uint16_t lastIndex = (y + 1) * waveEffects.BGWaveGridSize.x +
                                 (waveEffects.BGWaveGridSize.x - 1);
      const uint16_t nextIndex = (y + 1) * waveEffects.BGWaveGridSize.x;

      Indices[i++] = lastIndex;
      Indices[i++] = nextIndex;
    }
  }
}

void Wave::ClearWaves() { WaveCount = 0; }

void Wave::AddWave(WaveParams params) { WaveData[WaveCount++] = params; }

void Wave::SetWave(int index, WaveParams params) {
  if (params.Flags > -1) {
    WaveData[index].Flags = params.Flags;
  }
  if (params.Amplitude > -1) {
    WaveData[index].Amplitude = params.Amplitude;
  }
  if (params.TemporalFrequency > -1) {
    WaveData[index].TemporalFrequency = params.TemporalFrequency;
  }
  if (params.Phase > -1) {
    WaveData[index].Phase = params.Phase;
  }
  if (params.SpatialFrequency > -1) {
    WaveData[index].SpatialFrequency = params.SpatialFrequency;
  }
}

void BGWave::CalcPos(int startPhase, std::optional<float> alpha) {
  const auto& waveEffects = Profile::WaveEffects::Get();
  std::vector<float> left = std::vector(waveEffects.BGWaveGridSize.y, 0.0f);
  std::vector<float> right = std::vector(
      waveEffects.BGWaveGridSize.y, (float)Profile::Game::Get().DesignWidth);

  std::vector<float> top = std::vector(waveEffects.BGWaveGridSize.x, 0.0f);
  std::vector<float> bottom = std::vector(
      waveEffects.BGWaveGridSize.x, (float)Profile::Game::Get().DesignHeight);

  const uint16_t maxGridDimension =
      std::max(waveEffects.BGWaveGridSize.x, waveEffects.BGWaveGridSize.y);

  for (size_t i = 0; i < WaveCount; i++) {
    int currentPhase = WaveData[i].Phase + startPhase;
    const float amplitude = static_cast<float>(WaveData[i].Amplitude);
    const int frequency = WaveData[i].SpatialFrequency;
    const int flags = WaveData[i].Flags;
    const bool topFlag = flags & 4;
    const bool bottomFlag = flags & 8;
    const bool leftFlag = flags & 1;
    const bool rightFlag = flags & 2;

    for (size_t j = 0; j < maxGridDimension; j++) {
      currentPhase = (currentPhase + frequency) & 0xFFFF;
      const float ampedSin =
          amplitude * std::sin(ScrWorkAngleToRad(currentPhase));
      if (j < waveEffects.BGWaveGridSize.y) {
        if (leftFlag) {
          left[j] += ampedSin - amplitude;
        }

        if (rightFlag) {
          right[j] += ampedSin + amplitude;
        }
      }

      // top and bottom are switched since original engine has an upside-down
      // mesh
      if (j < waveEffects.BGWaveGridSize.x) {
        if (topFlag) {
          top[j] += ampedSin - amplitude;
        }

        if (bottomFlag) {
          bottom[j] += ampedSin + amplitude;
        }
      }
    }
  }

  std::vector<float> lerpStepX =
      std::vector(waveEffects.BGWaveGridSize.y, 0.0f);
  std::vector<float> lerpStepY =
      std::vector(waveEffects.BGWaveGridSize.x, 0.0f);
  const float HorzIntervalCountInverted =
      1.0f / (waveEffects.BGWaveGridSize.x - 1.0f);
  const float VertIntervalCountInverted =
      1.0f / (waveEffects.BGWaveGridSize.y - 1.0f);

  for (size_t i = 0; i < waveEffects.BGWaveGridSize.x; i++) {
    lerpStepY[i] = (bottom[i] - top[i]) * VertIntervalCountInverted;
  }

  for (size_t i = 0; i < waveEffects.BGWaveGridSize.y; i++) {
    lerpStepX[i] = (right[i] - left[i]) * HorzIntervalCountInverted;
  }

  for (size_t i = 0; i < waveEffects.BGWaveGridSize.y; i++) {
    float currentVal = left[i];
    const float step = lerpStepX[i];
    size_t rowStart = i * waveEffects.BGWaveGridSize.x;

    for (size_t j = 0; j < waveEffects.BGWaveGridSize.x; j++) {
      WavePos[rowStart + j].x = currentVal;
      currentVal += step;
    }
  }

  for (size_t j = 0; j < waveEffects.BGWaveGridSize.x; j++) {
    float currentVal = top[j];
    const float step = lerpStepY[j];

    for (size_t i = 0; i < waveEffects.BGWaveGridSize.y; i++) {
      WavePos[i * waveEffects.BGWaveGridSize.x + j].y = currentVal;
      currentVal += step;
    }
  }

  const glm::vec4 tint = glm::vec4(1.0f, 1.0f, 1.0f, alpha.value_or(1.0f));
  // update vertices
  for (size_t y = 0; y < waveEffects.BGWaveGridSize.y; y++) {
    float yUV = static_cast<float>(y) /
                static_cast<float>(waveEffects.BGWaveGridSize.y - 1);
    size_t row_start = y * waveEffects.BGWaveGridSize.x;
    for (size_t x = 0; x < waveEffects.BGWaveGridSize.x; x++) {
      float xUV = static_cast<float>(x) /
                  static_cast<float>(waveEffects.BGWaveGridSize.x - 1);

      size_t index = row_start + x;
      Vertices[index] = VertexBufferSprites{
          .Position = WavePos[index], .UV = {xUV, yUV}, .Tint = tint};
    }
  }
}

void EFFWave::Render(const Sprite& mask) {
  PrimitiveData primitives = GetPrimitives();
  Renderer->DrawPrimitives(mask.Sheet, nullptr, ShaderProgramType::Sprite,
                           primitives.Vertices, primitives.Indices,
                           glm::mat4(1.0f), glm::mat4(1.0f), false,
                           TopologyMode::TriangleStrips);
}

// TODO: Not implemented
void CHAWave::CalcPos(int startPhase, std::optional<float> alpha) {}
}  // namespace Effects
}  // namespace Impacto