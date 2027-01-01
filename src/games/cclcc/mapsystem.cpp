#include "mapsystem.h"

#include <array>
#include <algorithm>
#include <cstdint>

#include "../../log.h"
#include "../../util.h"
#include "../../mem.h"
#include "../../inputsystem.h"
#include "../../audio/audiosystem.h"
#include "../../vm/interface/input.h"
#include "../../profile/scriptvars.h"
#include "../../profile/games/cclcc/mapsystem.h"

namespace Impacto {
namespace UI {
namespace CCLCC {
using namespace Impacto::Vm::Interface;
using namespace Impacto::UI::Widgets;
using namespace Impacto::Profile::ScriptVars;

inline float toFlt(double d) { return static_cast<float>(d); }
inline float toFlt(int d) { return static_cast<float>(d); }
inline int toInt(float f) { return static_cast<int>(f); }

// TODO, move this crap to the lua file
constexpr int MapPhotoIdMap[11][4] = {
    // index 0 is map part for photos
    // index 3 is map part for article

    {0, 1, 2, 0x3e8},       {3, 4, 5, 0x3e9},       {6, 7, 8, 0x3ea},
    {9, 10, 11, 0x3eb},     {10, 0xff, 0xff, 0xff}, {12, 0xff, 0xff, 0xff},
    {13, 0xff, 0xff, 0xff}, {14, 0xff, 0xff, 0xff}, {15, 0xff, 0xff, 0xff},
    {16, 0xff, 0xff, 0xff}, {17, 0xff, 0xff, 0xff},
};

constexpr float MapPoolPosOffsets[][2] = {
    {2709.0, 200.0}, {2981.0, 214.0}, {3222.0, 203.0},  {2717.0, 332.0},
    {2984.0, 349.0}, {3236.0, 342.0}, {2713.0, 459.0},  {2974.0, 482.0},
    {3222.0, 485.0}, {2734.0, 596.0}, {2740.0, 784.0},  {3047.0, 787.0},
    {2754.0, 930.0}, {3066.0, 930.0}, {2755.0, 1072.0}, {3064.0, 1073.0},
};

constexpr float MapPoolArticleOffsets[][2] = {
    {2699.0, 200.0}, {3071.0, 214.0}, {2707.0, 482.0}, {3074.0, 499.0}};

constexpr float MapArticleOffsets[][12]{
    {1095.0, 813.0, 1143.0, 745.0, 1169.0, 676.0, 1048.0, 735.0, 898.0, 744.0,
     882.0, 849.0},
    {1095.0, 813.0, 1143.0, 745.0, 302.0, 1259.0, 390.0, 1093.0, 226.0, 982.0,
     218.0, 1094.0},
    {439.0, 1189.0, 481.0, 1113.0, 756.0, 1005.0, 607.0, 869.0, 478.0, 953.0,
     451.0, 843.0},
    {645.0, 975.0, 707.0, 881.0, 756.0, 1005.0, 607.0, 869.0, 478.0, 953.0,
     451.0, 843.0},
    {645.0, 975.0, 707.0, 881.0, 842.0, 621.0, 680.0, 564.0, 698.0, 432.0,
     864.0, 424.0},
    {680.0, 564.0, 779.0, 647.0, 842.0, 621.0, 680.0, 564.0, 698.0, 432.0,
     864.0, 424.0},
    {680.0, 564.0, 779.0, 647.0, 1361.0, 628.0, 1466.0, 484.0, 0.0, 0.0, 0.0,
     0.0},
    {0.0, 0.0, 0.0, 0.0, 155.0, 550.0, 308.0, 440.0, 0.0, 0.0, 0.0, 0.0},
    {0.0, 0.0, 0.0, 0.0, 1037.0, 1355.0, 1203.0, 1320.0, 0.0, 0.0, 0.0, 0.0},
    {1113.0, 1419.0, 1298.0, 1324.0, 1188.0, 1043.0, 1294.0, 934.0, 0.0, 0.0,
     0.0, 0.0},
    {1431.0, 980.0, 1390.0, 952.0, 515.0, 1412.0, 645.0, 1499.0, 0.0, 0.0, 0.0,
     0.0},
    {788.0, 1553.0, 750.0, 1511.0, 1132.0, 1139.0, 984.0, 1175.0, 0.0, 0.0, 0.0,
     0.0},
    {832.0, 1183.0, 1082.0, 1194.0, 1277.0, 52.0, 1430.0, 170.0, 0.0, 0.0, 0.0,
     0.0},
    {1589.0, 205.0, 1512.0, 183.0, 1339.0, 1243.0, 1536.0, 1264.0, 0.0, 0.0,
     0.0, 0.0},
    {1644.0, 1359.0, 1638.0, 1284.0, 1508.0, 1411.0, 1357.0, 1490.0, 0.0, 0.0,
     0.0, 0.0},
    {1306.0, 1596.0, 1453.0, 1509.0, 0.0, 0.0, 2658.0, 913.0, 2998.0, 915.0,
     3184.0, 921.0},
    {2803.0, 931.0, 2641.0, 866.0, 1298.0, 1257.0, 1458.0, 1131.0, 0.0, 0.0,
     0.0, 0.0},
    {1627.0, 1126.0, 1309.0, 1284.0, 0.0, 0.0, 205.0, 680.0, 205.0, 680.0,
     205.0, 680.0},
};

constexpr float PartsOffsetData[][3][4] = {{{1169.0, 676.0, 1048.0, 735.0},
                                            {898.0, 744.0, 882.0, 849.0},
                                            {1095.0, 813.0, 1143.0, 745.0}},

                                           {{302.0, 1259.0, 390.0, 1093.0},
                                            {226.0, 982.0, 218.0, 1094.0},
                                            {439.0, 1189.0, 481.0, 1113.0}},

                                           {{756.0, 1005.0, 607.0, 869.0},
                                            {478.0, 953.0, 451.0, 843.0},
                                            {645.0, 975.0, 707.0, 881.0}},

                                           {{842.0, 621.0, 680.0, 564.0},
                                            {698.0, 432.0, 864.0, 424.0},
                                            {620.0, 650.0, 779.0, 647.0}},

                                           {{756.0, 1005.0, 607.0, 869.0},
                                            {478.0, 953.0, 451.0, 843.0},
                                            {645.0, 975.0, 707.0, 881.0}},

                                           {{756.0, 1005.0, 607.0, 869.0},
                                            {478.0, 953.0, 451.0, 843.0},
                                            {645.0, 975.0, 707.0, 881.0}},

                                           {{756.0, 1005.0, 607.0, 869.0},
                                            {478.0, 953.0, 451.0, 843.0},
                                            {645.0, 975.0, 707.0, 881.0}},

                                           {{756.0, 1005.0, 607.0, 869.0},
                                            {478.0, 953.0, 451.0, 843.0},
                                            {645.0, 975.0, 707.0, 881.0}}};

constexpr int PartsIdMap[][4] = {{2, 0xff, 0xff, 0xff}};

constexpr uint32_t Tints[] = {
    0xB43C3C, 0xB43C3C, 0xCA2ECC, 0x387A21, 0xEFA918, 0xEFA918, 0x40D08A,
    0xABABAB, 0xE26E10, 0x1761F5, 0xABABAB, 0xE26E10, 0x1761F5, 0x387A21,
    0xB43C3C, 0xCA2ECC, 0xEFA0DE, 0x387A21, 0xCA2ECC, 0x40D08A, 0xEFA0DE,
    0xABABAB, 0xE26E10, 0xEFA918, 0x40D08A, 0xEFA0DE, 0x1761F5, 0x387A21,
    0x387A21, 0x1761F5, 0xEFA918, 0xEFA918, 0x40D08A, 0x40D08A, 0xEFA0DE,
    0xABABAB, 0x387A21, 0x1761F5, 0xEFA918, 0x40D08A, 0xEFA0DE, 0xABABAB,
    0xE26E10, 0xE26E10, 0xCA2ECC, 0xCA2ECC, 0x387A21, 0x1761F5, 0xEFA918,
    0x40D08A, 0xCA2ECC, 0xCA2ECC, 0xCA2ECC, 0xCA2ECC, 0xCA2ECC, 0xCA2ECC,
    0xCA2ECC, 0xCA2ECC, 0xCA2ECC, 0xCA2ECC, 0xCA2ECC, 0xCA2ECC, 0xCA2ECC,
    0xCA2ECC, 0xCA2ECC, 0xCA2ECC, 0xCA2ECC, 0xCA2ECC, 0xCA2ECC, 0xCA2ECC,
    0xCA2ECC, 0xCA2ECC, 0xE26E10, 0xE26E10, 0xE26E10, 0xE26E10, 0xE26E10,
    0xE26E10, 0xE26E10, 0xE26E10, 0xE26E10, 0x40D08A, 0xEFA0DE, 0xE26E10,
    0x40D08A, 0x40D08A};

constexpr uint32_t LineColors1[] = {
    0x10F050, 0x10F050, 0x10F050, 0x10F050, 0x10F050, 0x10F050, 0x10F050,
    0x10F050, 0x10F050, 0x10F050, 0x10F050, 0x10F050, 0x10F050, 0x10F050,
    0x10F050, 0x10F050, 0x0,      0xFDC000, 0xFDC000, 0x0,
};

constexpr uint32_t LineColors2[] = {
    0x1030F0, 0x1030F0, 0x1030F0, 0x1030F0, 0x1030F0, 0x1030F0, 0x1030F0,
    0x1030F0, 0x1030F0, 0xF01030, 0xF01030, 0xF01030, 0xF01030, 0xF01030,
    0xF01030, 0xF01030, 0x0,      0xFDC000, 0xFDC000, 0x0,      0x0,
    0x0,      0x0,      0xFDC000, 0x0,      0x0,      0x0,      0x0,
    0xDC0FA,  0xDC0FA,  0xDC0FA,  0xDC0FA,  0xDC0FA,  0xDC0FA,  0xDC0FA,
    0xDC0FA,  0xDC0FA,  0xDC0FA,  0xDC0FA,  0xDC0FA,  0xDC0FA,  0xDC0FA,
    0xDC0FA,  0xDC0FA,  0xDC0FA,
};

void MapSystem::MapInit() {
  // Silence unused var warning, this table is probably going to be useful later
  (void)MapArticleOffsets;

  ScrWork[SW_MAP_RENDER_ALPHA_1] = 0;
  ScrWork[SW_MAP_RENDER_ALPHA_2] = 0;
  ScrWork[SW_MAP_RENDER_ALPHA_3] = 0;

  MapPartsMax = 0;

  MapResetPoolAll(0);
  for (auto itr = MapPartsDisp.begin(); itr != MapPartsDisp.end(); ++itr) {
    *itr = MapPartsDispStruct{0xff, 0, Animation{}, Hidden, 0, 0, 0};
    itr->fadeAnim.DurationIn =
        Profile::CCLCC::MapSystem::Get().FadeAnimationDuration;
    itr->fadeAnim.DurationOut =
        Profile::CCLCC::MapSystem::Get().FadeAnimationDuration;
    itr->fadeAnim.SkipOnSkipMode = true;
  }
  for (size_t i = 0; i < MapGroup.size(); i++) {
    int i_i = static_cast<int>(i);
    MapGroup[i] = MapGroupStruct{i_i, i_i, i_i};
  }
  SetFlag(SF_MAP_RENDER_UNK1, 0);
  SetFlag(SF_MAP_RENDER_UNK2, 0);
  SetFlag(SF_MAP_RENDER_UNK3, 0);
  SetFlag(SF_MAP_RENDER_UNK4, 0);
  SetFlag(SF_MAP_NO_CLAMP, 0);
}

int MapSystem::MapLoad(uint8_t* data) {
  int dataSize = 0;
  memmove(&MapGroup, data, sizeof(MapGroup));
  dataSize += sizeof(MapGroup);
  for (size_t i = 0; i < MapPartsDisp.size(); i++) {
    MapPartsDisp[i].partId = data[dataSize];
    dataSize += 4;
    MapPartsDisp[i].type = data[dataSize];
    dataSize += 4;
    int shown = data[dataSize];
    dataSize += 4;

    int inOrOut = data[dataSize];
    dataSize += 4;
    if (shown == 1 && inOrOut == 1) {
      MapPartsDisp[i].state = Shown;
    } else if (shown == 0 && inOrOut == 1) {
      MapPartsDisp[i].state = Showing;
    } else if (shown == 1 && inOrOut == 0) {
      MapPartsDisp[i].state = Hiding;
    } else {
      MapPartsDisp[i].state = Hidden;
    }
    int progress = data[dataSize];
    dataSize += 4;
    float conversionFactor =
        Profile::CCLCC::MapSystem::Get().FadeAnimationDuration * 60.0f;
    MapPartsDisp[i].fadeAnim.Progress =
        (MapPartsDisp[i].state == Hiding || MapPartsDisp[i].state == Hidden)
            ? progress / conversionFactor
        : (MapPartsDisp[i].state == Showing || MapPartsDisp[i].state == Shown)
            ? 1 - progress / conversionFactor
            : 0;
    MapPartsDisp[i].fadeAnim.Direction =
        inOrOut ? AnimationDirection::In : AnimationDirection::Out;
    MapPartsDisp[i].delay = data[dataSize];
    dataSize += 4;
    MapPartsDisp[i].angle = data[dataSize];
    dataSize += 4;
    MapPartsDisp[i].dist = data[dataSize];
    dataSize += 4;
  }
  dataSize += (int)(800 - MapPartsDisp.size()) * 32;
  assert(dataSize == 0x65e0);
  for (size_t i = 0; i < MapPoolDisp.size(); i++) {
    int show = data[dataSize];
    dataSize += 4;
    int inOrOut = data[dataSize];
    dataSize += 4;
    if (show == 1 && inOrOut == 1) {
      MapPoolDisp[i].state = Shown;
    } else if (show == 0 && inOrOut == 1) {
      MapPoolDisp[i].state = Showing;
    } else if (show == 1 && inOrOut == 0) {
      MapPoolDisp[i].state = Hiding;
    } else {
      MapPoolDisp[i].state = Hidden;
    }

    int progress = data[dataSize];
    dataSize += 4;
    float conversionFactor =
        Profile::CCLCC::MapSystem::Get().FadeAnimationDuration * 60.0f;
    MapPoolDisp[i].fadeAnim.Progress =
        (MapPoolDisp[i].state == Hiding || MapPoolDisp[i].state == Shown)
            ? progress / conversionFactor
        : (MapPoolDisp[i].state == Showing || MapPoolDisp[i].state == Hidden)
            ? 1 - progress / conversionFactor
            : 0;
    MapPoolDisp[i].fadeAnim.Direction =
        inOrOut ? AnimationDirection::In : AnimationDirection::Out;
    MapPoolDisp[i].delay = data[dataSize];
    dataSize += 4;
    MapPoolDisp[i].angle = data[dataSize];
    dataSize += 4;
    dataSize += 4;  // padding?
  }
  assert(dataSize == 0x69a0);
  for (size_t i = 0; i < MapPool.size(); i++) {
    MapPool[i].id = data[dataSize];
    dataSize += 4;
    MapPool[i].type = data[dataSize];
    dataSize += 4;
    MapPool[i].button.Enabled = false;
  }
  assert(dataSize == 0x6a40);
  memmove(&MapPoolCurCt, data + dataSize, sizeof(MapPoolCurCt));
  dataSize += sizeof(MapPoolCurCt);
  assert(dataSize == 0x6a90);
  dataSize += 24;  // MapMoveAnimeInit and MapMoveAnimeMain which uses
                   // MapMoveAnime are not called in cclcc
  assert(dataSize == 0x6aa8);
  MapPartsMax = data[dataSize];
  dataSize += 4;
  HoverMapPoolIdx = data[dataSize];
  dataSize += 4;
  SelectedMapPoolIdx = data[dataSize];
  dataSize += 4;
  assert(dataSize == 0x6ab4);
  dataSize += 20;  // Variables used by MapMoveAnimeInit and MapMoveAnimeMain
  assert(dataSize == 0x6ac8);
  return dataSize;
}

int MapSystem::MapSave(uint8_t* data) {
  int dataSize = 0;
  memmove(data, &MapGroup, sizeof(MapGroup));
  dataSize += sizeof(MapGroup);
  const auto& mapSystem = Profile::CCLCC::MapSystem::Get();
  for (size_t i = 0; i < MapPartsDisp.size(); i++) {
    data[dataSize] = (uint8_t)MapPartsDisp[i].partId;
    dataSize += 4;
    data[dataSize] = (uint8_t)MapPartsDisp[i].type;
    dataSize += 4;
    switch (MapPartsDisp[i].state) {
      case Shown:
        data[dataSize] = 1;
        dataSize += 4;
        data[dataSize] = 1;
        break;
      case Showing:
        data[dataSize] = 0;
        dataSize += 4;
        data[dataSize] = 1;
        break;
      case Hiding:
        data[dataSize] = 1;
        dataSize += 4;
        data[dataSize] = 0;
        break;
      case Hidden:
        data[dataSize] = 0;
        dataSize += 4;
        data[dataSize] = 0;
        break;
    }
    dataSize += 4;
    data[dataSize] =
        (MapPartsDisp[i].state == Hiding || MapPartsDisp[i].state == Hidden)
            ? (uint8_t)(MapPartsDisp[i].fadeAnim.Progress *
                        mapSystem.FadeAnimationDuration * 60.0f)
        : (MapPartsDisp[i].state == Showing || MapPartsDisp[i].state == Shown)
            ? (uint8_t)((1 - MapPartsDisp[i].fadeAnim.Progress) *
                        mapSystem.FadeAnimationDuration * 60.0f)
            : 0;
    dataSize += 4;
    data[dataSize] = (uint8_t)MapPartsDisp[i].delay;
    dataSize += 4;
    data[dataSize] = (uint8_t)MapPartsDisp[i].angle;
    dataSize += 4;
    data[dataSize] = (uint8_t)MapPartsDisp[i].dist;
    dataSize += 4;
  }
  dataSize += (int)(800 - MapPartsDisp.size()) * 32;
  assert(dataSize == 0x65e0);
  for (size_t i = 0; i < MapPoolDisp.size(); i++) {
    switch (MapPoolDisp[i].state) {
      case Shown:
        data[dataSize] = 1;
        dataSize += 4;
        data[dataSize] = 1;
        break;
      case Showing:
        data[dataSize] = 0;
        dataSize += 4;
        data[dataSize] = 1;
        break;
      case Hiding:
        data[dataSize] = 1;
        dataSize += 4;
        data[dataSize] = 0;
        break;
      case Hidden:
        data[dataSize] = 0;
        dataSize += 4;
        data[dataSize] = 0;
        break;
    }
    dataSize += 4;
    data[dataSize] =
        (MapPoolDisp[i].state == Hiding || MapPoolDisp[i].state == Shown)
            ? (uint8_t)(MapPoolDisp[i].fadeAnim.Progress *
                        mapSystem.FadeAnimationDuration * 60.0f)
        : (MapPoolDisp[i].state == Showing || MapPoolDisp[i].state == Hidden)
            ? (uint8_t)((1 - MapPoolDisp[i].fadeAnim.Progress) *
                        mapSystem.FadeAnimationDuration * 60.0f)
            : 0;
    dataSize += 4;
    data[dataSize] = (uint8_t)MapPoolDisp[i].delay;
    dataSize += 4;
    data[dataSize] = (uint8_t)MapPoolDisp[i].angle;
    dataSize += 4;
    dataSize += 4;  // padding?
  }
  assert(dataSize == 0x69a0);
  for (size_t i = 0; i < MapPool.size(); i++) {
    data[dataSize] = (uint8_t)MapPool[i].id;
    dataSize += 4;
    data[dataSize] = (uint8_t)MapPool[i].type;
    dataSize += 4;
  }
  assert(dataSize == 0x6a40);
  memmove(data + dataSize, &MapPoolCurCt, sizeof(MapPoolCurCt));
  dataSize += sizeof(MapPoolCurCt);
  assert(dataSize == 0x6a90);
  dataSize += 24;  // MapMoveAnimeInit and MapMoveAnimeMain which uses
                   // MapMoveAnime are not called in cclcc
  assert(dataSize == 0x6aa8);
  data[dataSize] = (uint8_t)MapPartsMax;
  dataSize += 4;
  data[dataSize] = (uint8_t)HoverMapPoolIdx;
  dataSize += 4;
  data[dataSize] = (uint8_t)SelectedMapPoolIdx;
  dataSize += 4;
  assert(dataSize == 0x6ab4);
  dataSize += 20;  // Variables used by MapMoveAnimeInit and MapMoveAnimeMain
  assert(dataSize == 0x6ac8);
  return dataSize;
}
void MapSystem::MapSetFadein(int partId, int partType) {
  if (MapPartsMax != 0) {
    for (int i = 0; i < MapPartsMax; ++i) {
      if (MapPartsDisp[i].partId == partId &&
          MapPartsDisp[i].type == partType) {
        return;
      }
    }
  }
  MapPartsDisp[MapPartsMax].partId = partId;
  MapPartsDisp[MapPartsMax].type = partType;
  MapPartsDisp[MapPartsMax].state = Showing;
  MapPartsDisp[MapPartsMax].fadeAnim.Progress = 0;
  MapPartsDisp[MapPartsMax].delay = 0;

  if (partType == 0) {
    MapPartsDisp[MapPartsMax].angle = CALCrnd(12);
    MapPartsMax++;
  } else if (partType >= 1 && partType <= 4) {
    MapSetFadein_PhotoArticle(partId, partType);
  } else if (partType == 5) {
    MapPartsDisp[MapPartsMax].angle = CALCrnd(1820) - 910;
    MapPartsMax++;
  } else if (partType == 6 || partType == 7 || partType == 12 ||
             partType == 13 || partType == 14) {
    MapSetFadein_Line(partId, partType);
  }
}
void MapSystem::MapSetFadein_PhotoArticle(int partId, int partType) {
  MapPartsDisp[MapPartsMax].angle = CALCrnd(3640) - 1820;
  MapPartsMax++;
  if (partType > 0 && partType < 4 &&
      MapPhotoIdMap[partId][partType - 1] > 999) {
    return;
  }
  MapPartsDisp[MapPartsMax].partId = partId;
  MapPartsDisp[MapPartsMax].type = partType + 7;
  MapPartsDisp[MapPartsMax].state = Showing;
  MapPartsDisp[MapPartsMax].fadeAnim.Progress = 0;
  MapPartsDisp[MapPartsMax].delay = 16;
  MapPartsDisp[MapPartsMax].angle = CALCrnd(12);
  MapPartsMax++;
}
void MapSystem::MapSetFadein_Line(int partId, int partType) {
  if (partType == 7) {
    float pos1 = PartsOffsetData[partId][0][0] - PartsOffsetData[partId][0][2];
    float pos2 = PartsOffsetData[partId][0][1] - PartsOffsetData[partId][0][3];
    MapPartsDisp[MapPartsMax].dist =
        toInt(sqrt(pos1 * pos1 + pos2 * pos2) / 200.0f * 16.0f);
    if (MapPartsDisp[MapPartsMax].dist < 16) {
      MapPartsDisp[MapPartsMax].dist = 16;
    }
    MapPartsDisp[MapPartsMax].fadeAnim.DurationIn =
        MapPartsDisp[MapPartsMax].dist / 60.0f;
    MapPartsMax++;
    for (int i = 0; i < MapPartsMax; ++i) {
      if (MapPartsDisp[i].partId == partId && MapPartsDisp[i].type == 0) {
        MapPartsDisp[i].delay = MapPartsDisp[MapPartsMax - 1].dist - 16;
        MapPartsDisp[i].state = Hiding;
        MapPartsDisp[i].fadeAnim.Progress = 1;
        break;
      }
    }

    MapPartsDisp[MapPartsMax].partId = partId;
    MapPartsDisp[MapPartsMax].type = 0;
    MapPartsDisp[MapPartsMax].state = Showing;
    MapPartsDisp[MapPartsMax].fadeAnim.Progress = 0;
    MapPartsDisp[MapPartsMax].angle = CALCrnd(12);
    MapPartsDisp[MapPartsMax].delay = MapPartsDisp[MapPartsMax - 1].dist;
    MapPartsMax++;
    return;
  } else if (partType == 6 || (partType > 11 && partType < 15)) {
    int index = (partType == 6) ? 0 : partType - 11;
    int mappedId =
        (static_cast<size_t>(partId) < sizeof(PartsIdMap) / sizeof(float[4]))
            ? static_cast<int>(PartsIdMap[partId][index])
            : 0;
    if (mappedId == 0xff) return;
    float pos1 =
        PartsOffsetData[mappedId][0][2] - PartsOffsetData[partId][0][2];
    float pos2 =
        PartsOffsetData[mappedId][0][3] - PartsOffsetData[partId][0][3];
    MapPartsDisp[MapPartsMax].dist =
        toInt(sqrt(pos1 * pos1 + pos2 * pos2) / 200.0f * 16.0f);
    if (MapPartsDisp[MapPartsMax].dist < 16) {
      MapPartsDisp[MapPartsMax].dist = 16;
    }
    MapPartsDisp[MapPartsMax].fadeAnim.DurationIn =
        MapPartsDisp[MapPartsMax].dist / 60.0f;
    MapPartsMax++;
    for (int i = 0; i < MapPartsMax; i++) {
      if (MapPartsDisp[i].partId == PartsIdMap[partId][mappedId] &&
          MapPartsDisp[i].type == 8) {
        MapPartsDisp[i].delay = MapPartsDisp[MapPartsMax - 1].dist - 16;
        MapPartsDisp[i].state = Hiding;
        MapPartsDisp[i].fadeAnim.Progress = 1;
        break;
      }
    }
    MapPartsDisp[MapPartsMax].partId = PartsIdMap[partId][mappedId];
    MapPartsDisp[MapPartsMax].type = 8;
    MapPartsDisp[MapPartsMax].state = Showing;
    MapPartsDisp[MapPartsMax].fadeAnim.Progress = 0;
    MapPartsDisp[MapPartsMax].delay = MapPartsDisp[MapPartsMax - 1].dist;
    MapPartsDisp[MapPartsMax].angle = CALCrnd(12);
    MapPartsMax++;
    return;
  }
}
void MapSystem::MapSetGroup(int index, int mappedId1, int mappedId2,
                            int mappedId3) {
  if (index >= 40) return;
  MapGroup[index].groupId1 = mappedId1;
  MapGroup[index].groupId2 = mappedId2;
  MapGroup[index].groupId3 = mappedId3;
}
void MapSystem::MapSetFadeout(int partId, int partType) {
  bool flag = false;
  if (partType > 0 && partType <= 4) {
    if (MapPartsMax) {
      for (int i = 0; i < MapPartsMax; ++i) {
        if (MapPartsDisp[i].partId == partId &&
            MapPartsDisp[i].type == partType + 7) {
          MapPartsDisp[i].state = Hiding;
          MapPartsDisp[i].fadeAnim.Progress = 1;
          MapPartsDisp[i].delay = 0;
          flag = true;
          break;
        }
      }
    }
  } else if (partType == 7) {
    for (int i = 0; i < MapPartsMax; ++i) {
      if (MapPartsDisp[i].partId == partId && MapPartsDisp[i].type == 0) {
        MapPartsDisp[i].state = Hiding;
        MapPartsDisp[i].fadeAnim.Progress = 1;
        MapPartsDisp[i].delay = 0;
        flag = true;
        break;
      }
    }
  } else if (partType == 0) {
    for (int i = 0; i < MapPartsMax; ++i) {
      if (MapPartsDisp[i].partId == partId && MapPartsDisp[i].type == 7) {
        MapPartsDisp[i].state = Hiding;
        MapPartsDisp[i].fadeAnim.Progress = 1;
        MapPartsDisp[i].fadeAnim.DurationOut = MapPartsDisp[i].dist / 60.0f;
        MapPartsDisp[i].delay = 16;
        break;
      }
    }
  }

  for (int i = 0; i < MapPartsMax; ++i) {
    if (MapPartsDisp[i].partId == partId && MapPartsDisp[i].type == partType) {
      MapPartsDisp[i].state = Hiding;
      MapPartsDisp[i].fadeAnim.Progress = 1;
      MapPartsDisp[i].delay = flag ? 16 : 0;
      MapPartsDisp[i].fadeAnim.DurationOut =
          (partType == 7) ? MapPartsDisp[i].dist / 60.0f : 16.0f / 60.0f;
      return;
    }
  }
}
void MapSystem::MapSetDisp(int partId, int partType) {
  size_t partIdSt = static_cast<size_t>(partId);
  if (MapPartsMax != 0) {
    for (int i = 0; i < MapPartsMax; ++i) {
      if (MapPartsDisp[i].partId == partId &&
          MapPartsDisp[i].type == partType) {
        return;
      }
    }
  }
  MapPartsDisp[MapPartsMax].partId = partId;
  MapPartsDisp[MapPartsMax].type = partType;
  MapPartsDisp[MapPartsMax].state = Shown;
  MapPartsDisp[MapPartsMax].delay = 0;

  if (partType == 0) {
    MapPartsDisp[MapPartsMax].angle = CALCrnd(12);
    MapPartsMax++;
  } else if (partType >= 1 && partType <= 4) {
    MapPartsDisp[MapPartsMax].angle = CALCrnd(3640) - 1820;
    MapPartsMax++;
    if (MapPhotoIdMap[partId][partType - 1] >= 1000) {
      return;
    }
    MapPartsDisp[MapPartsMax].partId = partId;
    MapPartsDisp[MapPartsMax].type = partType + 7;
    MapPartsDisp[MapPartsMax].state = Showing;
    MapPartsDisp[MapPartsMax].fadeAnim.Progress = 0;
    MapPartsDisp[MapPartsMax].delay = 0;
    MapPartsDisp[MapPartsMax].angle = CALCrnd(12);
    MapPartsMax++;
  } else if (partType == 5) {
    MapPartsDisp[MapPartsMax].angle = CALCrnd(1820) - 910;
    MapPartsMax++;
  } else if ((partType > 11 && partType < 15) || partType == 6) {
    int index = (partType == 6) ? 0 : partType - 11;
    int mappedId = (partIdSt < sizeof(PartsIdMap) / sizeof(float[4]))
                       ? static_cast<int>(PartsIdMap[partId][index])
                       : 0;
    if (mappedId != 0xff) {
      float pos1 =
          PartsOffsetData[mappedId][0][2] - PartsOffsetData[partId][0][2];
      float pos2 =
          PartsOffsetData[mappedId][0][3] - PartsOffsetData[partId][0][3];
      MapPartsDisp[MapPartsMax].dist =
          toInt(sqrt(pos1 * pos1 + pos2 * pos2) / 200.0f * 16.0f);
    }
    if (MapPartsDisp[MapPartsMax].dist < 16) {
      MapPartsDisp[MapPartsMax].dist = 16;
    }
    MapPartsDisp[MapPartsMax].fadeAnim.DurationOut =
        MapPartsDisp[MapPartsMax].dist / 60.0f;
    MapPartsMax++;
  } else if (partType == 7) {
    float pos1 = PartsOffsetData[partId][0][0] - PartsOffsetData[partId][0][2];
    float pos2 = PartsOffsetData[partId][0][1] - PartsOffsetData[partId][0][3];
    MapPartsDisp[MapPartsMax].dist =
        toInt(sqrt(pos1 * pos1 + pos2 * pos2) / 200.0f * 16.0f);
    if (MapPartsDisp[MapPartsMax].dist < 16) {
      MapPartsDisp[MapPartsMax].dist = 16;
    }
    MapPartsDisp[MapPartsMax].fadeAnim.DurationOut =
        MapPartsDisp[MapPartsMax].dist / 60.0f;
    MapPartsMax++;
    for (int i = 0; i < MapPartsMax; ++i) {
      if (MapPartsDisp[i].partId == partId && MapPartsDisp[i].type == 0) {
        return;
      }
    }

    MapPartsDisp[MapPartsMax].partId = partId;
    MapPartsDisp[MapPartsMax].type = 0;
    MapPartsDisp[MapPartsMax].state = Shown;
    MapPartsDisp[MapPartsMax].angle = CALCrnd(12);
    MapPartsDisp[MapPartsMax].delay = 0;
    MapPartsMax++;
  }
}
void MapSystem::MapSetHide(int arg1, int arg2) {}
bool MapSystem::MapPoolFadeEndChk_Wait() {
  for (int i = 0; i < 20; ++i) {
    if (MapPool[i].id == 0xff) continue;
    if (MapPoolDisp[i * 2].state == Showing ||
        MapPoolDisp[i * 2].state == Hiding)
      return false;
    if (MapPoolDisp[i * 2 + 1].state == Showing ||
        MapPoolDisp[i * 2 + 1].state == Hiding)
      return false;
    if (MapPoolDisp[i * 2].delay != 0) return false;
    if (MapPoolDisp[i * 2 + 1].delay != 0) return false;
  }
  return true;
}
void MapSystem::MapMoveAnimeInit(int arg1, int arg2, int arg3) {}
bool MapSystem::MapMoveAnimeMain() { return true; }
void MapSystem::MapGetPos(int partId, int partType, int& getX, int& getY) {
  switch (partType) {
    case 0:
      getX = toInt(PartsOffsetData[partId][0][0]);
      getY = toInt(PartsOffsetData[partId][0][1]);
      break;
    case 1:
    case 8:
      getX = toInt(PartsOffsetData[partId][0][2]);
      getY = toInt(PartsOffsetData[partId][0][3]);
      break;
    case 2:
    case 9:
      getX = toInt(PartsOffsetData[partId][1][0]);
      getY = toInt(PartsOffsetData[partId][1][1]);
      break;
    case 3:
    case 10:
      getX = toInt(PartsOffsetData[partId][1][2]);
      getY = toInt(PartsOffsetData[partId][1][3]);
      break;
    case 5:
      getX = toInt(PartsOffsetData[partId][2][2]);
      getY = toInt(PartsOffsetData[partId][2][3]);
      break;
    case 11:
      getX = toInt(PartsOffsetData[partId][2][0]);
      getY = toInt(PartsOffsetData[partId][2][1]);
      break;
    default:
      break;
  }
}
void MapSystem::MapSetPool(int index, int id, int type) {
  MapPool[index].id = id;
  MapPool[index].type = type;
}
void MapSystem::MapResetPoolAll(int arg1) {
  for (int i = 0; i < 20; ++i) {
    MapPool[i].id = 0xff;
    MapPool[i].type = 0xff;
    MapPool[i].button.Enabled = false;
    MapPool[i].button.Id = 0xff;
    MapPool[i].button.HasFocus = false;
    MapPool[i].button.Bounds = {0, 0, 0, 0};
  }
  for (int i = 0; i < 40; ++i) {
    MapPoolDisp[i].state = Hidden;
    MapPoolDisp[i].fadeAnim.DurationIn =
        Profile::CCLCC::MapSystem::Get().FadeAnimationDuration;
    MapPoolDisp[i].fadeAnim.DurationOut =
        Profile::CCLCC::MapSystem::Get().FadeAnimationDuration;
    MapPoolDisp[i].fadeAnim.SkipOnSkipMode = true;
    MapPoolDisp[i].angle = 0;
  }
}
bool MapSystem::MapFadeEndChk_Wait() {
  for (int i = 0; i < MapPartsMax; ++i) {
    if (MapPartsDisp[i].state == Showing || MapPartsDisp[i].state == Hiding)
      return false;
    if (MapPartsDisp[i].delay != 0) return false;
  }
  return true;
}
void MapSystem::MapPoolShuffle(int param_1) {
  auto start = MapPool.begin() + param_1 * 10;
  auto end = start;

  // Find the end of the range to shuffle
  while (end != MapPool.end() && end->id != 255) {
    ++end;
  }

  std::random_device rd;
  std::mt19937 g(rd());

  // Why reinvent the wheel
  std::shuffle(start, end, g);
}

void MapSystem::MapPoolSetDisp(int arg1, int arg2) {}
void MapSystem::MapPoolSetHide(int arg1, int arg2) {}
void MapSystem::MapPoolSetFadein(int unused, int poolIdx) {
  // arg1 always 0 for cclcc?

  int id = MapPool[poolIdx].id;
  if (id != 0xff) {
    if (MapPoolDisp[poolIdx * 2].state == Hidden) {
      MapPoolDisp[poolIdx * 2].state = Showing;
      MapPoolDisp[poolIdx * 2].fadeAnim.Progress = 0;
      MapPoolDisp[poolIdx * 2].delay = 0;
      MapPoolDisp[poolIdx * 2].angle = CALCrnd(3640) - 1820;
    }
    int poolPinIndex = poolIdx * 2 + 1;
    if (MapPhotoIdMap[MapPool[poolIdx].id][MapPool[poolIdx].type] < 1000) {
      if (MapPoolDisp[poolPinIndex].state == Hidden) {
        MapPoolDisp[poolPinIndex].state = Showing;
        MapPoolDisp[poolPinIndex].fadeAnim.Progress = 0;
        MapPoolDisp[poolPinIndex].delay = 16;
        MapPoolDisp[poolPinIndex].pinId = CALCrnd(12);
      }
    } else {
      MapPoolDisp[poolPinIndex].state = Hidden;
      MapPoolDisp[poolPinIndex].delay = 0;
      MapPoolDisp[poolPinIndex].fadeAnim.Progress = 0;
    }
  }
}
void MapSystem::MapPoolSetFadeout(int unused, int poolIdx) {
  if (MapPoolDisp[poolIdx * 2].state == Shown ||
      MapPoolDisp[poolIdx * 2].state == Showing) {
    MapPoolDisp[poolIdx * 2].delay = 0x10;
    MapPoolDisp[poolIdx * 2].state = Hiding;
    MapPoolDisp[poolIdx * 2].fadeAnim.Progress = 1;
  }
  int poolPinIndex = poolIdx * 2 | 1;
  if (MapPoolDisp[poolPinIndex].state == Shown ||
      MapPoolDisp[poolPinIndex].state == Showing) {
    MapPoolDisp[poolPinIndex].delay = 0;
    MapPoolDisp[poolPinIndex].state = Hiding;
    MapPoolDisp[poolPinIndex].fadeAnim.Progress = 1;
  }
  return;
}

void MapSystem::HandlePoolUpDownNav(int maxPoolRow, int poolType, bool isUp) {
  if (HoverMapPoolIdx == 0xff) {
    for (int i = 0; i < 10; ++i) {
      if (MapPool[i].id != 0xff && MapPoolDisp[i * 2].state == Shown) {
        HoverMapPoolIdx = i;
        return;
      }
    }
  } else {
    int tmpPoolIdx;
    do {
      if (poolType == 3) {
        HoverMapPoolIdx =
            (HoverMapPoolIdx < 2) ? HoverMapPoolIdx + 2 : HoverMapPoolIdx - 2;
      } else {
        if (isUp)
          HoverMapPoolIdx =
              (HoverMapPoolIdx < 3) ? HoverMapPoolIdx + 6 : HoverMapPoolIdx - 3;
        else
          HoverMapPoolIdx =
              (HoverMapPoolIdx < 6) ? HoverMapPoolIdx + 3 : HoverMapPoolIdx - 6;
        if (MapPoolDisp[18].state == Shown && MapPool[9].id != 0xff) {
          HoverMapPoolIdx = 9;
          return;
        }
      }
      if (MapPool[HoverMapPoolIdx].id != 0xff &&
          MapPoolDisp[HoverMapPoolIdx * 2].state == Shown) {
        return;
      }
      int colNum = HoverMapPoolIdx % maxPoolRow;
      int rowNum = HoverMapPoolIdx / maxPoolRow;
      tmpPoolIdx = rowNum * maxPoolRow;

      if (colNum >= 0 && colNum <= 2) {
        constexpr int offsets[3][2] = {{1, 2}, {0, 2}, {1, 0}};

        for (int i = 0; i < 2; ++i) {
          if ((MapPool[tmpPoolIdx + offsets[colNum][i]].id != 0xff &&
               MapPoolDisp[(tmpPoolIdx + offsets[colNum][i]) * 2].state ==
                   Shown)) {
            tmpPoolIdx += offsets[colNum][i];
            break;
          }
          if (colNum < 2 && poolType == 3) break;
        }
      }
    } while (MapPool[tmpPoolIdx].id == 0xff ||
             MapPoolDisp[tmpPoolIdx * 2].state != Shown);
    HoverMapPoolIdx = tmpPoolIdx;
  }
}

void MapSystem::HandlePoolLeftRightNav(int maxPoolRow, int poolType,
                                       bool isLeft) {
  if (HoverMapPoolIdx == 0xff) {
    for (int i = 0; i < 10; ++i) {
      if (MapPool[i].id != 0xff && MapPoolDisp[i * 2].state == Shown) {
        HoverMapPoolIdx = i;
        return;
      }
    }
  } else {
    int mapId = HoverMapPoolIdx;
    do {
      if (poolType == 3) {
        if (HoverMapPoolIdx != 3)
          mapId = (HoverMapPoolIdx == 0 || HoverMapPoolIdx == 2)
                      ? HoverMapPoolIdx + 1
                      : HoverMapPoolIdx - 1;
        else
          mapId = 2;
      } else {
        if (HoverMapPoolIdx == 9) {
          mapId = (isLeft) ? 6 : 8;
        } else {
          if (isLeft) {
            if (HoverMapPoolIdx % 3 == 0) {
              mapId = HoverMapPoolIdx + 2;
            } else {
              mapId = HoverMapPoolIdx - 1;
            }
          } else {
            if (HoverMapPoolIdx % 3 == 2) {
              mapId = HoverMapPoolIdx - 2;
            } else {
              mapId = HoverMapPoolIdx + 1;
            }
          }
        }
      }
      HoverMapPoolIdx = mapId;
      if (MapPool[HoverMapPoolIdx].id != 0xff &&
          MapPoolDisp[HoverMapPoolIdx * 2].state == Shown)
        break;

      int rowNum = mapId / maxPoolRow;

      if (rowNum >= 0 && rowNum <= 2) {
        int offsets[3][2] = {{maxPoolRow, 2 * maxPoolRow},
                             {-maxPoolRow, maxPoolRow},
                             {-maxPoolRow, -2 * maxPoolRow}};

        for (int i = 0; i < 2; ++i) {
          mapId = HoverMapPoolIdx + offsets[rowNum][i];

          if (MapPool[mapId].id != 0xff &&
              MapPoolDisp[mapId * 2].state == Shown) {
            break;
          }
        }

        if ((rowNum == 2 && HoverMapPoolIdx == maxPoolRow * 2) ||
            (rowNum == 1 && HoverMapPoolIdx == 3) ||
            (rowNum == 0 && HoverMapPoolIdx == 0)) {
          if (MapPoolDisp[18].state == Shown && MapPool[9].id != 0xff) {
            mapId = 9;
            break;
          }
        }
      }
    } while (MapPool[mapId].id == 0xff ||
             MapPoolDisp[mapId * 2].state != Shown);
    HoverMapPoolIdx = mapId;
  }
}

bool MapSystem::MapPlayerPhotoSelect(int unused) {
  ScrWork[SW_MAP_PHOTO_SELECT_STATE] = 2;
  int oldHover = HoverMapPoolIdx;
  if (unused == 0) {
    int poolType = MapPool[0].type;
    int maxPoolRow =
        (poolType == 3) ? 2 : 3;  // 3 per row for photo, 2 for articles

    if (Input::CurrentInputDevice == Input::Device::Mouse ||
        Input::CurrentInputDevice == Input::Device::Touch) {
      for (size_t i = 0; i < MapPool.size(); i++) {
        if (MapPool[i].id != 0xff && MapPool[i].button.Enabled) {
          MapPool[i].button.UpdateInput(0.0f);
          MapPool[i].button.Update(0.0f);
          if (MapPool[i].button.Hovered) {
            HoverMapPoolIdx = (int)i;
          }
        }
      }
    }

    if (PADinputButtonWentDown & PAD1UP) {
      HandlePoolUpDownNav(maxPoolRow, poolType, true);
    } else if (PADinputButtonWentDown & PAD1DOWN) {
      HandlePoolUpDownNav(maxPoolRow, poolType, false);
    } else if (PADinputButtonWentDown & PAD1LEFT) {
      HandlePoolLeftRightNav(maxPoolRow, poolType, true);
    } else if (PADinputButtonWentDown & PAD1RIGHT) {
      HandlePoolLeftRightNav(maxPoolRow, poolType, false);
    } else if (PADinputButtonWentDown & PAD1A && (HoverMapPoolIdx != 0xff) &&
               (MapPoolCurCt[HoverMapPoolIdx] == 16)) {
      SelectedMapPoolIdx = HoverMapPoolIdx;
    }

    if (oldHover != HoverMapPoolIdx) {
      if (oldHover != 0xff) {
        MapPool[oldHover].button.HasFocus = false;
      }
      if (HoverMapPoolIdx != 0xff) {
        MapPool[HoverMapPoolIdx].button.HasFocus = true;
      }
    }

    if (SelectedMapPoolIdx != 0xff) {
      ScrWork[SW_MAP_SELECTED_POOL_INDEX] = SelectedMapPoolIdx;
      ScrWork[SW_MAP_SELECTED_POOL_ID] = MapPool[SelectedMapPoolIdx].id;
      ScrWork[SW_MAP_SELECTED_POOL_TYPE] = MapPool[SelectedMapPoolIdx].type;
      ScrWork[SW_MAP_PHOTO_SELECT_STATE] = 0;
      MapPool[SelectedMapPoolIdx].button.HasFocus = false;
      HoverMapPoolIdx = 0xff;
      SelectedMapPoolIdx = 0xff;
      return true;
    }
  } else {
    ImpLogSlow(LogLevel::Debug, LogChannel::VMStub,
               "MapPlayerPhotoSelect: arg1 != 0\n");
  }
  return false;
}

void MapSystem::MapResetPool(int poolIdx) {
  MapPool[poolIdx].id = 0xff;
  MapPool[poolIdx].type = 0xff;
  MapPool[poolIdx].button.Enabled = false;
  MapPool[poolIdx].button.Id = 0xff;
  MapPool[poolIdx].button.HasFocus = false;
  MapPool[poolIdx].button.Bounds = {0, 0, 0, 0};
}

void getMapPos(float newSize, float newX, float newY, float& setX, float& setY,
               float& setSize, float scaleX, float scaleY) {
  setSize = (newSize < 100) ? 100 : (newSize > 800) ? 800 : newSize;
  const auto& mapSystem = Profile::CCLCC::MapSystem::Get();
  float mapWidth = mapSystem.MapBgSprite.Sheet.DesignWidth * 100.0f / setSize;
  float mapHeight = mapSystem.MapBgSprite.Sheet.DesignHeight * 100.0f / setSize;
  float offsetMapX = newX - mapWidth * 0.5f;
  float offsetMapY = newY - mapHeight * 0.5f;

  if (!GetFlag(SF_MAP_NO_CLAMP)) {
    if (offsetMapX > mapSystem.MapBgSprite.Sheet.DesignWidth - mapWidth)
      offsetMapX = mapSystem.MapBgSprite.Sheet.DesignWidth - mapWidth;

    if (offsetMapX < 0) offsetMapX = 0;

    if (offsetMapY > mapSystem.MapBgSprite.Sheet.DesignHeight - mapHeight)
      offsetMapY = mapSystem.MapBgSprite.Sheet.DesignHeight - mapHeight;

    if (offsetMapY < 0) offsetMapY = 0;
  }

  setX = mapWidth * scaleX + offsetMapX;
  setY = mapHeight * scaleY + offsetMapY;
}

void MapSystem::MapSetGroupEx(int index, int type, int mappedId) {
  if (index >= 40) return;
  switch (type) {
    case 0:
      MapGroup[index].groupId1 = mappedId;
      break;
    case 1:
      MapGroup[index].groupId2 = mappedId;
      break;
    case 2:
      MapGroup[index].groupId3 = mappedId;
      break;
  }
}
void MapSystem::MapZoomInit(int mapX, int mapY, int size) {
  MapPosTransitions[MapZoom].End = {toFlt(mapX) * 1920.0f / 1280.0f,
                                    toFlt(mapY) * 1080.0f / 720.0f,
                                    toFlt(size * 4)};

  float zoomSize = 0.0f;
  getMapPos(toFlt(ScrWork[SW_MAP_ZOOM]), toFlt(ScrWork[SW_MAP_POS_X]),
            toFlt(ScrWork[SW_MAP_POS_Y]), MapPosTransitions[MapZoom].Start.x,
            MapPosTransitions[MapZoom].Start.y, zoomSize, toFlt(mapX) / 1280.0f,
            toFlt(mapY) / 720.0f);

  MapPosTransitions[MapZoom].Start.size = zoomSize * 4.0f;
  MapPosTransitions[MapZoom].Current = MapPosTransitions[MapZoom].Start;
  int steps = 0;
  if (MapPosTransitions[MapZoom].Current.size <
      MapPosTransitions[MapZoom].End.size) {
    for (int ticks = toInt(MapPosTransitions[MapZoom].Current.size);
         ticks < MapPosTransitions[MapZoom].End.size; ticks = ticks / 400 + 1) {
      steps = steps + 1;
    }
  } else if (MapPosTransitions[MapZoom].Current.size >
             MapPosTransitions[MapZoom].End.size) {
    for (int ticks = toInt(MapPosTransitions[MapZoom].Current.size);
         ticks < MapPosTransitions[MapZoom].End.size;
         ticks = (ticks - ticks / 400) - 1) {
      steps = steps + 1;
    }
  }

  MapZoomCtAcc.fill(0);

  for (int i = 6; i > 0; --i) {
    int uVar10 = 0;
    if (i != 0) {
      uVar10 = 3 * i * (i + 1);  // Sum of first i multiples of 6
    }

    if (uVar10 <= steps) {
      std::fill(MapZoomCtAcc.begin(), MapZoomCtAcc.begin() + i, 6);
      int ivar9 = (steps - uVar10) / (i + 1);
      MapZoomCtAcc[i] = ivar9;
      steps = (steps - uVar10) - (ivar9 * i + ivar9);
      if (steps != 0) {
        MapZoomCtAcc[steps - 1]++;
      }
      return;
    };
  }
  MapZoomCtAcc[0] = steps;
  return;
}

bool MapSystem::MapZoomMain() {
  int max = (GetFlag(SF_MESALLSKIP) == 0) ? 1 : 4;

  int zoomCounter = 0;
  for (int i = 0; i < max; i++) {
    int j = 0;
    while (j < 13 && MapZoomCtAcc[j] != 0) {
      j++;
    }
    if (j != 13) {
      MapZoomCtAcc[j] -= 1;
      int inc = (j + 1 < 8) ? j + 1 : 13 - j;
      zoomCounter += inc;
    }
  }
  if (MapPosTransitions[MapZoom].Current.size <
      MapPosTransitions[MapZoom].End.size) {
    for (int i = 0; i < zoomCounter; ++i) {
      MapPosTransitions[MapZoom].Current.size =
          MapPosTransitions[MapZoom].Current.size + 1 +
          MapPosTransitions[MapZoom].Current.size / 400;
    }
    if (MapPosTransitions[MapZoom].Current.size >
        MapPosTransitions[MapZoom].End.size)
      MapPosTransitions[MapZoom].Current.size =
          MapPosTransitions[MapZoom].End.size;
  } else if (MapPosTransitions[MapZoom].Current.size >
             MapPosTransitions[MapZoom].End.size) {
    for (int i = 0; i < zoomCounter; ++i) {
      MapPosTransitions[MapZoom].Current.size =
          (MapPosTransitions[MapZoom].Current.size - 1) -
          MapPosTransitions[MapZoom].Current.size / 400;
    }
    if (MapPosTransitions[MapZoom].End.size >
        MapPosTransitions[MapZoom].Current.size)
      MapPosTransitions[MapZoom].Current.size =
          MapPosTransitions[MapZoom].End.size;
  }
  ScrWork[SW_MAP_ZOOM] =
      (toInt(MapPosTransitions[MapZoom].Current.size) + 5) / 4;
  float clampedSize = (ScrWork[SW_MAP_ZOOM] < 100)   ? 100.0f
                      : (ScrWork[SW_MAP_ZOOM] > 800) ? 800.0f
                                                     : ScrWork[SW_MAP_ZOOM];
  float newMapPosX =
      MapPosTransitions[MapZoom].Current.x -
      (MapPosTransitions[MapZoom].End.x / 1920.0f + -0.5f) *
          (Profile::CCLCC::MapSystem::Get().MapBgSprite.Sheet.DesignWidth *
           100.0f) /
          clampedSize;

  float newMapPosY =
      MapPosTransitions[MapZoom].Current.y -
      (MapPosTransitions[MapZoom].End.y / 1080.0f + -0.5f) *
          (Profile::CCLCC::MapSystem::Get().MapBgSprite.Sheet.DesignHeight *
           100.0f) /
          clampedSize;

  ScrWork[SW_MAP_POS_X] = static_cast<int>(newMapPosX);
  ScrWork[SW_MAP_POS_Y] = static_cast<int>(newMapPosY);
  return toInt(MapPosTransitions[MapZoom].End.size) ==
         toInt(MapPosTransitions[MapZoom].Current.size);
}
void MapSystem::MapZoomInit2(int arg1, int arg2) {}
bool MapSystem::MapZoomMain3() {
  int max = (GetFlag(SF_MESALLSKIP) == 0) ? 1 : 4;

  int zoomCounter = 0;
  for (int i = 0; i < max; i++) {
    int j =
        static_cast<int>(std::find_if(MapZoomCtAcc.begin(), MapZoomCtAcc.end(),
                                      [](int x) { return x != 0; }) -
                         MapZoomCtAcc.begin());
    if (j != 13) {
      MapZoomCtAcc[j] -= 1;
      int inc = (j + 1 < 8) ? j + 1 : 13 - j;
      zoomCounter += inc;
    }
  }
  int newZoomCt = MapZoomCt + zoomCounter;
  if (MapZoomMode == 2 && MapZoomCt < 40) {
    zoomCounter = (newZoomCt < 40) ? 0 : newZoomCt - 40;
  }

  MapZoomCt = newZoomCt;

  if (MapZoomCt > MapZoomCtMax) {
    MapZoomCt = MapZoomCtMax;
  }

  if (MapPosTransitions[MapZoom3].Start.size <
      MapPosTransitions[MapZoom3].End.size) {
    for (int i = 0; i < zoomCounter; ++i) {
      MapPosTransitions[MapZoom3].Current.size +=
          1 + MapPosTransitions[MapZoom3].Current.size / 1000;
    }
    if (MapPosTransitions[MapZoom3].Current.size >
        MapPosTransitions[MapZoom3].End.size)
      MapPosTransitions[MapZoom3].Current.size =
          MapPosTransitions[MapZoom3].End.size;
  } else if (MapPosTransitions[MapZoom3].Start.size >
             MapPosTransitions[MapZoom3].End.size) {
    for (int i = 0; i < zoomCounter; ++i) {
      MapPosTransitions[MapZoom3].Current.size -=
          1 + MapPosTransitions[MapZoom3].Current.size / 1000;
    }
    if (MapPosTransitions[MapZoom3].Current.size <
        MapPosTransitions[MapZoom3].End.size)
      MapPosTransitions[MapZoom3].Current.size =
          MapPosTransitions[MapZoom3].End.size;
  }

  MapPosTransitions[MapZoom3].Current.x =
      MapPosTransitions[MapZoom3].Start.x +
      (MapPosTransitions[MapZoom3].End.x -
       MapPosTransitions[MapZoom3].Start.x) *
          ((float)MapZoomCt / MapZoomCtMax);

  MapPosTransitions[MapZoom3].Current.y =
      MapPosTransitions[MapZoom3].Start.y +
      (MapPosTransitions[MapZoom3].End.y -
       MapPosTransitions[MapZoom3].Start.y) *
          ((float)MapZoomCt / MapZoomCtMax);

  ScrWork[SW_MAP_ZOOM] =
      static_cast<int>((MapPosTransitions[MapZoom3].Current.size + 5) / 10);
  ScrWork[SW_MAP_POS_X] =
      static_cast<int>(MapPosTransitions[MapZoom3].Current.x);
  ScrWork[SW_MAP_POS_Y] =
      static_cast<int>(MapPosTransitions[MapZoom3].Current.y);
  return MapZoomCt == MapZoomCtMax;
}
bool MapSystem::MapZoomInit3(int setMapX, int setMapY, int setMapSize,
                             bool halfZoom) {
  if (halfZoom) {
    MapZoomMode = 1;
  } else {
    MapZoomMode = 0;
  }
  MapZoomCt = 0;
  float zoomSize = 0.0f;
  float mapX = 0.0f;
  float mapY = 0.0f;
  getMapPos(toFlt(ScrWork[SW_MAP_ZOOM]), toFlt(ScrWork[SW_MAP_POS_X]),
            toFlt(ScrWork[SW_MAP_POS_Y]), mapX, mapY, zoomSize, 0.5, 0.5);
  MapPosTransitions[MapZoom3].Start.size = 10 * zoomSize;
  MapPosTransitions[MapZoom3].Start.x = mapX;
  MapPosTransitions[MapZoom3].Start.y = mapY;

  if (setMapSize != 0) {
    getMapPos(toFlt(setMapSize), toFlt(setMapX), toFlt(setMapY), mapX, mapY,
              zoomSize, 0.5, 0.5);
  } else {
    getMapPos(zoomSize, toFlt(setMapX), toFlt(setMapY), mapX, mapY, zoomSize,
              0.5, 0.5);
  }

  MapPosTransitions[MapZoom3].End.size = 10 * zoomSize;
  MapPosTransitions[MapZoom3].End.x = mapX;
  MapPosTransitions[MapZoom3].End.y = mapY;

  MapPosTransitions[MapZoom3].Current.size =
      MapPosTransitions[MapZoom3].Start.size;
  MapPosTransitions[MapZoom3].Current.x = MapPosTransitions[MapZoom3].Start.x;
  MapPosTransitions[MapZoom3].Current.y = MapPosTransitions[MapZoom3].Start.y;

  if (MapPosTransitions[MapZoom3].End.x ==
          MapPosTransitions[MapZoom3].Start.x &&
      MapPosTransitions[MapZoom3].End.y ==
          MapPosTransitions[MapZoom3].Start.y &&
      MapPosTransitions[MapZoom3].End.size ==
          MapPosTransitions[MapZoom3].Start.size) {
    return false;
  }

  int steps = 0;
  MapZoomCtMax = (halfZoom) ? 40 : 0;
  if (setMapSize == 0) {
    float mapPosDiag = sqrt((MapPosTransitions[MapZoom3].End.x -
                             MapPosTransitions[MapZoom3].Start.x) *
                                (MapPosTransitions[MapZoom3].End.x -
                                 MapPosTransitions[MapZoom3].Start.x) +
                            (MapPosTransitions[MapZoom3].End.y -
                             MapPosTransitions[MapZoom3].Start.y) *
                                (MapPosTransitions[MapZoom3].End.y -
                                 MapPosTransitions[MapZoom3].Start.y));
    float mapBGNewHeight =
        Profile::CCLCC::MapSystem::Get().MapBgSprite.Sheet.DesignHeight *
        100.0f / zoomSize;
    float mapBGNewWidth =
        Profile::CCLCC::MapSystem::Get().MapBgSprite.Sheet.DesignWidth *
        100.0f / zoomSize;
    float mapBGDiag =
        sqrt(mapBGNewHeight * mapBGNewHeight + mapBGNewWidth * mapBGNewWidth);

    steps = toInt(mapPosDiag / (mapBGDiag / 400.0f));
    if (steps == 0) {
      MapZoomCtMax = 1;
      MapZoomCtAcc[0] = 1;
      std::fill(MapZoomCtAcc.begin() + 1, MapZoomCtAcc.end(), 1);
      return true;
    }
    MapZoomCtMax += steps;
  } else if (MapPosTransitions[MapZoom3].Start.size <
             MapPosTransitions[MapZoom3].End.size) {
    for (int ticks = toInt(MapPosTransitions[MapZoom3].Start.size);
         ticks < MapPosTransitions[MapZoom3].End.size;
         ticks += ticks / 1000 + 1) {
      steps = steps + 1;
    }
  } else if (MapPosTransitions[MapZoom3].Start.size >
             MapPosTransitions[MapZoom3].End.size) {
    for (int ticks = toInt(MapPosTransitions[MapZoom3].Start.size);
         ticks > MapPosTransitions[MapZoom3].End.size;
         ticks -= ticks / 1000 + 1) {
      steps = steps + 1;
    }
  }

  MapZoomCtMax += steps;

  std::fill(MapZoomCtAcc.begin(), MapZoomCtAcc.end(), 0);

  for (int i = 6; i > 0; --i) {
    int sixSum = 0;
    if (i != 0) {
      sixSum = 3 * i * (i + 1);  // Sum of first i multiples of 6
    }
    if (!halfZoom) sixSum *= 2;
    if (sixSum <= MapZoomCtMax) {
      std::fill(MapZoomCtAcc.begin(), MapZoomCtAcc.begin() + i, 6);
      if (!halfZoom)
        std::fill(MapZoomCtAcc.end() - i - 1, MapZoomCtAcc.end(), 6);
      int peakAcc = (MapZoomCtMax - sixSum) / (i + 1);
      MapZoomCtAcc[i] = peakAcc;
      int index = (MapZoomCtMax - sixSum) - peakAcc * (i + 1);
      if (index != 0) {
        MapZoomCtAcc[index - 1]++;
      }
      return true;
    };
  }
  MapZoomCtAcc[0] = MapZoomCtMax;
  return true;
}

bool MapSystem::MapMoveAnimeInit2(int setMapX, int setMapY,
                                  int setTransitionSize) {
  MapMoveMode = 0;
  if (!setTransitionSize || ScrWork[SW_MAP_ZOOM] < setTransitionSize) {
    setTransitionSize = ScrWork[SW_MAP_ZOOM];
  }
  getMapPos(toFlt(ScrWork[SW_MAP_ZOOM]), toFlt(ScrWork[SW_MAP_POS_X]),
            toFlt(ScrWork[SW_MAP_POS_Y]), MapPosTransitions[MapMove2].Start.x,
            MapPosTransitions[MapMove2].Start.y,
            MapPosTransitions[MapMove2].Start.size, 0.5f, 0.5f);
  getMapPos(toFlt(ScrWork[SW_MAP_ZOOM]), toFlt(setMapX), toFlt(setMapY),
            MapPosTransitions[MapMove2].End.x,
            MapPosTransitions[MapMove2].End.y,
            MapPosTransitions[MapMove2].End.size, 0.5, 0.5);
  if (setTransitionSize == ScrWork[SW_MAP_ZOOM]) {
    MapMoveMode = 99;
    return MapZoomInit3(static_cast<int>(MapPosTransitions[MapMove2].End.x),
                        static_cast<int>(MapPosTransitions[MapMove2].End.y), 0);
  } else {
    float MapMoveCenterPosX = (setMapX + ScrWork[SW_MAP_POS_X]) * 0.5f;
    float MapMoveCenterPosY = (setMapY + ScrWork[SW_MAP_POS_Y]) * 0.5f;
    float MapMoveLimitSize = 0;
    getMapPos(toFlt(setTransitionSize), MapMoveCenterPosX, MapMoveCenterPosY,
              MapMoveCenterPosX, MapMoveCenterPosY, MapMoveLimitSize, 0.5, 0.5);
    return MapZoomInit3(static_cast<int>(MapMoveCenterPosX),
                        static_cast<int>(MapMoveCenterPosY),
                        static_cast<int>(MapMoveLimitSize), true);
  }
}

bool MapSystem::MapMoveAnimeMain2() {
  bool ret = MapZoomMain3();
  if (MapMoveMode != 0) {
    return ret;
  }
  if (ret) {
    if (MapMoveMode == 99) {
      return true;
    }
    MapZoomInit3(static_cast<int>(MapPosTransitions[MapMove2].End.x),
                 static_cast<int>(MapPosTransitions[MapMove2].End.y),
                 static_cast<int>(MapPosTransitions[MapMove2].End.size), true);
    for (int i = 0; i < 6; ++i) {
      MapZoomCtAcc[MapZoomCtAcc.size() - i - 1] = MapZoomCtAcc[i];
    }
    std::fill(MapZoomCtAcc.begin(), MapZoomCtAcc.begin() + 6, 0);
    MapMoveMode++;
    MapZoomMode = 2;
  }
  return false;
}
void MapSystem::MapPlayerPotalSelectInit() {}
bool MapSystem::MapPlayerPotalSelect() { return false; }
void MapSystem::MapSystem_28() {}
void MapSystem::MapDispPhoto(int id, int photoGroupId) {
  int alpha = 256;
  float shadowZoom = 1.0f, zoomMulti = 1.0f;
  const auto& mapSystem = Profile::CCLCC::MapSystem::Get();
  if (MapPartsDisp[id].state == Hiding && !MapPartsDisp[id].delay) {
    zoomMulti = 16.0f - MapPartsDisp[id].fadeAnim.Progress * 60.0f *
                            mapSystem.FadeAnimationDuration;
    shadowZoom = (zoomMulti) / 24.0f + 1.0f;
    zoomMulti = zoomMulti / 32.0f + 1.0f;
    alpha = toInt(MapPartsDisp[id].fadeAnim.Progress * 60.0f *
                  mapSystem.FadeAnimationDuration * 16);
  } else if (MapPartsDisp[id].state == Showing) {
    zoomMulti = -MapPartsDisp[id].fadeAnim.Progress * 60.0f *
                mapSystem.FadeAnimationDuration;
    shadowZoom = (zoomMulti) / 24.0f + 1.6666f;
    zoomMulti = zoomMulti / 32.0f + 1.5f;
    alpha = toInt(MapPartsDisp[id].fadeAnim.Progress * 60.0f *
                  mapSystem.FadeAnimationDuration * 16);
  }

  float xOffset = toFlt(id);
  float yOffset = toFlt(id);
  int mappedId = id;
  int index = MapPartsDisp[id].partId;
  if (photoGroupId == 3) {
    index = (index < 40) ? MapGroup[index].groupId3 : index;
    xOffset = PartsOffsetData[MapPartsDisp[id].partId][1][2];
    yOffset = PartsOffsetData[MapPartsDisp[id].partId][1][3];
    mappedId = MapPhotoIdMap[index][2];
  } else if (photoGroupId == 2) {
    index = (index < 40) ? MapGroup[index].groupId2 : index;
    xOffset = PartsOffsetData[MapPartsDisp[id].partId][1][0];
    yOffset = PartsOffsetData[MapPartsDisp[id].partId][1][1];
    mappedId = MapPhotoIdMap[index][1];
  } else if (photoGroupId == 1) {
    index = (index < 40) ? MapGroup[index].groupId1 : index;
    xOffset = PartsOffsetData[MapPartsDisp[id].partId][0][2];
    yOffset = PartsOffsetData[MapPartsDisp[id].partId][0][3];
    mappedId = MapPhotoIdMap[index][0];
  }

  if (mappedId == 0xff) {
    return;
  }
  mappedId = (mappedId < 1000) ? mappedId : mappedId - 1000;

  const float scaledFactor = 1080.0f / MapBGHeight;
  zoomMulti *= scaledFactor;
  shadowZoom *= scaledFactor;

  Sprite displayedSprite = mapSystem.MapPartsPhotoSprites[mappedId];
  xOffset = xOffset - 16.0f - 82.0f;
  yOffset = yOffset - 10.0f;

  float xMapEdge = MapPosX + MapBGWidth;
  float yMapEdge = MapPosY + MapBGHeight;

  if (MapPosX <= xOffset + displayedSprite.Bounds.Width &&
      MapPosY <= yOffset + displayedSprite.Bounds.Height &&
      xOffset <= xMapEdge && yOffset <= yMapEdge) {
    float angle =
        toFlt(MapPartsDisp[id].angle * 2.0 * std::numbers::pi / 65536.0);

    xOffset = xOffset - MapPosX;
    yOffset = yOffset - MapPosY;

    float scaledPosOffsetX = (xOffset + 82) * scaledFactor;
    float scaledPosOffsetY = (yOffset + 10) * scaledFactor;

    // Shadow
    const glm::vec2 shadowPos = {(xOffset + 82 + 3) * scaledFactor - 82,
                                 (yOffset + 10 + 3) * scaledFactor - 10};
    const glm::mat4 shadowTransformation = TransformationMatrix(
        {82, 10}, {shadowZoom, shadowZoom}, {82, 10}, angle, shadowPos);
    Renderer->DrawSprite(displayedSprite, shadowTransformation,
                         {0.0f, 0.0f, 0.0f, (alpha / 2) / 256.0f});

    // Photo
    const glm::mat4 photoTransformation =
        TransformationMatrix({82, 10}, {zoomMulti, zoomMulti}, {82, 10}, angle,
                             {scaledPosOffsetX - 82, scaledPosOffsetY - 10});
    Renderer->DrawSprite(displayedSprite, photoTransformation,
                         {1.0f, 1.0f, 1.0f, alpha / 256.0f});
  }
}

void MapSystem::MapPoolDispPhoto(int poolId) {
  int mappedMapPoolId = MapPhotoIdMap[MapPool[poolId].id][MapPool[poolId].type];
  if (mappedMapPoolId == 0xff) return;

  Sprite displayedSprite;
  float xOffset;
  float yOffset;

  // Display Photo
  const auto& mapSystem = Profile::CCLCC::MapSystem::Get();
  if (mappedMapPoolId < 1000) {
    displayedSprite = mapSystem.MapPartsPhotoSprites[mappedMapPoolId];
    xOffset = MapPoolPosOffsets[poolId][0];
    yOffset = MapPoolPosOffsets[poolId][1];
  }
  // Display Article
  else {
    displayedSprite = mapSystem.MapPartsArticleSprites[mappedMapPoolId - 1000];
    xOffset = MapPoolArticleOffsets[poolId][0];
    yOffset = MapPoolArticleOffsets[poolId][1];
  }

  xOffset = xOffset - 16.0f - 82.0f;
  yOffset = yOffset - 10.0f;

  int alpha = 256;
  float shadowZoom = 1.0f, zoomMulti = 1.0f;
  if (MapPoolDisp[poolId * 2].state == Hiding &&
      !MapPoolDisp[poolId * 2].delay) {
    zoomMulti = 16.0f - MapPoolDisp[poolId * 2].fadeAnim.Progress * 60.0f *
                            mapSystem.FadeAnimationDuration;
    shadowZoom = (zoomMulti) / 24.0f + 1.0f;
    zoomMulti = zoomMulti / 32.0f + 1.0f;
    alpha = toInt(MapPoolDisp[poolId * 2].fadeAnim.Progress * 60.0f *
                  mapSystem.FadeAnimationDuration * 16);
  } else if (MapPoolDisp[poolId * 2].state == Showing) {
    zoomMulti = -MapPoolDisp[poolId * 2].fadeAnim.Progress * 60.0f *
                mapSystem.FadeAnimationDuration;
    shadowZoom = (zoomMulti) / 24.0f + 1.6666f;
    zoomMulti = zoomMulti / 32.0f + 1.5f;
    alpha = toInt(MapPoolDisp[poolId * 2].fadeAnim.Progress * 60.0f *
                  mapSystem.FadeAnimationDuration * 16);
  }
  float scaledFactor = 1080.0f / MapBGHeight;
  zoomMulti *= scaledFactor;
  shadowZoom *= scaledFactor;
  float xMapEdge = MapPosX + MapBGWidth;
  float yMapEdge = MapPosY + MapBGHeight;

  if (MapPosX <= xOffset + displayedSprite.Bounds.Width &&
      MapPosY <= yOffset + displayedSprite.Bounds.Height &&
      xOffset <= xMapEdge && yOffset <= yMapEdge) {
    float angle =
        toFlt(MapPoolDisp[poolId * 2].angle * 2.0 * std::numbers::pi / 65536.0);

    xOffset = xOffset - MapPosX;
    yOffset = yOffset - MapPosY;

    float scaledPosOffsetX = (xOffset + 82) * scaledFactor;
    float scaledPosOffsetY = (yOffset + 10) * scaledFactor;

    if (MapPoolCurCt[poolId] != 0) {
      float selectedTagXOffset =
          (MapPoolCurCt[poolId] * 50.0f / 16.0f + 78.0f) * 2;

      // HoverTag Tag
      const glm::vec2 origin = {selectedTagXOffset, 11};
      const glm::mat4 transformation = TransformationMatrix(
          origin, glm::vec2(zoomMulti / 2.0f), origin, angle,
          {scaledPosOffsetX - selectedTagXOffset, scaledPosOffsetY - 18});
      Renderer->DrawSprite(mapSystem.SelectedMapPoolTagSprite, transformation,
                           {1.0f, 1.0f, 1.0f, alpha / 256.0f});
    }
    // Shadow
    const glm::mat4 shadowTransformation =
        TransformationMatrix({82, 10}, glm::vec2(shadowZoom), {82, 10}, angle,
                             {(xOffset + 82 + 3) * scaledFactor - 82,
                              (yOffset + 10 + 3) * scaledFactor - 10});
    Renderer->DrawSprite(displayedSprite, shadowTransformation,
                         {0.0f, 0.0f, 0.0f, (alpha >> 1) / 256.0f});
    // Photo
    const glm::mat4 photoTransformation =
        TransformationMatrix({82, 10}, glm::vec2(zoomMulti), {82, 10}, angle,
                             {scaledPosOffsetX - 82, scaledPosOffsetY - 10});
    Renderer->DrawSprite(displayedSprite, photoTransformation,
                         {1.0f, 1.0f, 1.0f, alpha / 256.0f});
    if (!MapPool[poolId].button.Enabled) {
      MapPool[poolId].button.Enabled = true;
      MapPool[poolId].button.Id = poolId;
      MapPool[poolId].button.OnClickHandler = [this](Button* button) {
        SelectedMapPoolIdx = button->Id;
      };
    }

    MapPool[poolId].button.Bounds = {
        zoomMulti * displayedSprite.Bounds.Width * -0.25f +
            (scaledPosOffsetX - 82),
        scaledPosOffsetY - 10, zoomMulti * displayedSprite.Bounds.Width,
        zoomMulti * displayedSprite.Bounds.Height};
  }
}

void MapSystem::MapPoolDispPin(int poolId) {
  int poolDispIndex = poolId * 2 + 1;
  const auto& mapSystem = Profile::CCLCC::MapSystem::Get();
  Sprite displayedSprite =
      mapSystem.MapPartsPinSprites[MapPoolDisp[poolDispIndex].pinId];

  int alpha = 256;
  float zoomMulti = 1.0f;
  if (MapPoolDisp[poolDispIndex].state == Hiding &&
      !MapPoolDisp[poolDispIndex].delay) {
    zoomMulti = 16.0f - MapPoolDisp[poolDispIndex].fadeAnim.Progress * 60.0f *
                            mapSystem.FadeAnimationDuration;
    zoomMulti = zoomMulti / 32.0f + 1.0f;
    alpha = toInt(MapPoolDisp[poolDispIndex].fadeAnim.Progress * 60.0f *
                  mapSystem.FadeAnimationDuration * 16);
  } else if (MapPoolDisp[poolDispIndex].state == Showing) {
    zoomMulti = -MapPoolDisp[poolDispIndex].fadeAnim.Progress * 60.0f *
                mapSystem.FadeAnimationDuration;
    zoomMulti = zoomMulti / 32.0f + 1.5f;
    alpha = toInt(MapPoolDisp[poolDispIndex].fadeAnim.Progress * 60.0f *
                  mapSystem.FadeAnimationDuration * 16);
  }
  float scaledFactor = 1080.0f / MapBGHeight;
  zoomMulti *= scaledFactor;
  float xMapEdge = MapPosX + MapBGWidth;
  float yMapEdge = MapPosY + MapBGHeight;

  float xOffset = MapPoolPosOffsets[poolId][0] - 16.0f;
  float yOffset = MapPoolPosOffsets[poolId][1] - 29.0f;

  if (MapPosX <= xOffset + displayedSprite.Bounds.Width &&
      MapPosY <= yOffset + displayedSprite.Bounds.Height &&
      xOffset <= xMapEdge && yOffset <= yMapEdge) {
    xOffset = xOffset - MapPosX;
    yOffset = yOffset - MapPosY;

    float scaledPosOffsetX = (xOffset + 16.0f) * scaledFactor;
    float scaledPosOffsetY = (yOffset + 29.0f) * scaledFactor;

    glm::vec4 color = RgbIntToFloat(Tints[poolId]);
    color[3] = alpha / 256.0f;

    const RectF dest =
        displayedSprite.ScaledBounds()
            .Scale({zoomMulti, zoomMulti}, {16.0f, 29.0f})
            .Translate({scaledPosOffsetX - 16.0f, scaledPosOffsetY - 29.0f});
    Renderer->DrawSprite(displayedSprite, dest, color);
  }
}

void MapSystem::MapDispPin(int id) {
  const auto& mapSystem = Profile::CCLCC::MapSystem::Get();
  Sprite displayedSprite = mapSystem.MapPartsPinSprites[MapPartsDisp[id].angle];

  int alpha = 256;
  float zoomMulti = 1.0f;
  if (MapPartsDisp[id].state == Hiding && !MapPartsDisp[id].delay) {
    zoomMulti = 16.0f - MapPartsDisp[id].fadeAnim.Progress * 60.0f *
                            mapSystem.FadeAnimationDuration;
    zoomMulti = zoomMulti / 32.0f + 1.0f;
    alpha = toInt(MapPartsDisp[id].fadeAnim.Progress * 60.0f *
                  mapSystem.FadeAnimationDuration * 16);
  } else if (MapPartsDisp[id].state == Showing) {
    zoomMulti = -MapPartsDisp[id].fadeAnim.Progress * 60.0f *
                mapSystem.FadeAnimationDuration;
    zoomMulti = zoomMulti / 32.0f + 1.5f;
    alpha = toInt(MapPartsDisp[id].fadeAnim.Progress * 60.0f *
                  mapSystem.FadeAnimationDuration * 16);
  }

  float scaledFactor = 1080.0f / MapBGHeight;
  zoomMulti *= scaledFactor;
  float xMapEdge = MapPosX + MapBGWidth;
  float yMapEdge = MapPosY + MapBGHeight;

  int mappedId = MapPartsDisp[id].partId;
  float xOffset = 0.0;
  float yOffset = 0.0;
  switch (MapPartsDisp[id].type) {
    case 0:
      xOffset = PartsOffsetData[mappedId][0][0];
      yOffset = PartsOffsetData[mappedId][0][1];
      break;
    case 8:
      xOffset = PartsOffsetData[mappedId][0][2];
      yOffset = PartsOffsetData[mappedId][0][3];
      break;
    case 9:
      xOffset = PartsOffsetData[mappedId][1][0];
      yOffset = PartsOffsetData[mappedId][1][1];
      break;
    case 10:
      xOffset = PartsOffsetData[mappedId][1][2];
      yOffset = PartsOffsetData[mappedId][1][3];
      break;
    case 11:
      xOffset = PartsOffsetData[mappedId][2][0];
      yOffset = PartsOffsetData[mappedId][2][1];
      break;
    default:
      break;
  }
  xOffset = xOffset - 16.0f;
  yOffset = yOffset - 29.0f;

  if (MapPosX <= xOffset + displayedSprite.Bounds.Width &&
      MapPosY <= yOffset + displayedSprite.Bounds.Height &&
      xOffset <= xMapEdge && yOffset <= yMapEdge) {
    xOffset = xOffset - MapPosX;
    yOffset = yOffset - MapPosY;

    float scaledPosOffsetX = (xOffset + 16.0f) * scaledFactor;
    float scaledPosOffsetY = (yOffset + 29.0f) * scaledFactor;

    glm::vec4 color = RgbIntToFloat(Tints[mappedId + 27]);
    color[3] = alpha / 256.0f;

    const RectF dest =
        displayedSprite.ScaledBounds()
            .Scale({zoomMulti, zoomMulti}, {16, 29})
            .Translate({scaledPosOffsetX - 16.0f, scaledPosOffsetY - 29.0f});
    Renderer->DrawSprite(displayedSprite, dest, color);
  }
}

void MapSystem::MapDispArticle(int id) {
  int partId = MapPartsDisp[id].partId;

  int alpha = 256;
  float shadowZoom = 1.0f;
  float zoomMulti = 1.0f;
  const auto& mapSystem = Profile::CCLCC::MapSystem::Get();
  if (MapPartsDisp[id].state == Hiding && !MapPartsDisp[id].delay) {
    zoomMulti = 16.0f - MapPartsDisp[id].fadeAnim.Progress * 60.0f *
                            mapSystem.FadeAnimationDuration;
    shadowZoom = (zoomMulti) / 24.0f + 1.0f;
    zoomMulti = zoomMulti / 32.0f + 1.0f;
    alpha = toInt(MapPartsDisp[id].fadeAnim.Progress * 60.0f *
                  mapSystem.FadeAnimationDuration * 16);
  } else if (MapPartsDisp[id].state == Showing) {
    zoomMulti = -MapPartsDisp[id].fadeAnim.Progress * 60.0f *
                mapSystem.FadeAnimationDuration;
    shadowZoom = (zoomMulti) / 24.0f + 1.6666f;
    zoomMulti = zoomMulti / 32.0f + 1.5f;
    alpha = toInt(MapPartsDisp[id].fadeAnim.Progress * 60.0f *
                  mapSystem.FadeAnimationDuration * 16);
  }

  float xPartOffset = PartsOffsetData[partId][2][0] - 166;
  float yPartOffset = PartsOffsetData[partId][2][1] - 16;

  if (MapPosX <= xPartOffset + 354.0 && MapPosY <= yPartOffset + 247.0) {
    float scaledFactor = 1080.0f / MapBGHeight;
    float angle =
        toFlt(MapPartsDisp[id].angle * 2 * std::numbers::pi / 65536.0);

    xPartOffset = xPartOffset - MapPosX;
    yPartOffset = yPartOffset - MapPosY;

    float displayShadowPhotoX = (xPartOffset + 166 + 3) * scaledFactor - 166;
    float displayShadowPhotoY = (yPartOffset + 16 + 3) * scaledFactor - 16;

    float scaledPosOffsetX = (xPartOffset + 166) * scaledFactor;
    float scaledPosOffsetY = (yPartOffset + 16) * scaledFactor;
    float displayPhotoX = scaledPosOffsetX - 166;
    float displayPhotoY = scaledPosOffsetY - 16;

    // Shadow
    const glm::mat4 shadowTransformation = TransformationMatrix(
        {166.0f, 16.0f}, glm::vec2(shadowZoom * 0.5f * scaledFactor),
        {166.0f, 16.0f}, angle, {displayShadowPhotoX, displayShadowPhotoY});
    Renderer->DrawSprite(mapSystem.MapPartsArticleSprites[partId],
                         shadowTransformation,
                         {0.0f, 0.0f, 0.0f, (alpha >> 1) / 256.0f});
    // Photo
    const glm::mat4 photoTransformation = TransformationMatrix(
        {166.0f, 16.0f}, glm::vec2(zoomMulti * 0.5f * scaledFactor),
        {166.0f, 16.0f}, angle, {displayPhotoX, displayPhotoY});
    Renderer->DrawSprite(mapSystem.MapPartsArticleSprites[partId],
                         photoTransformation);
  }
}

void MapSystem::MapDispTag(int id) {
  const auto& mapSystem = Profile::CCLCC::MapSystem::Get();
  Sprite displayedSprite =
      mapSystem.MapPartsTagSprites[MapPartsDisp[id].partId];

  int alpha = 256;
  float zoomMulti = 1.0f;
  float shadowZoom = 1.0f;
  if (MapPartsDisp[id].state == Hiding && !MapPartsDisp[id].delay) {
    zoomMulti = 16.0f - MapPartsDisp[id].fadeAnim.Progress * 60.0f *
                            mapSystem.FadeAnimationDuration;
    shadowZoom = (zoomMulti) / 24.0f + 1.0f;
    zoomMulti = zoomMulti / 32.0f + 1.0f;
    alpha = toInt(MapPartsDisp[id].fadeAnim.Progress * 60.0f *
                  mapSystem.FadeAnimationDuration * 16);
  } else if (MapPartsDisp[id].state == Showing) {
    zoomMulti = -MapPartsDisp[id].fadeAnim.Progress * 60.0f *
                mapSystem.FadeAnimationDuration;
    shadowZoom = (zoomMulti) / 24.0f + 1.6666f;
    zoomMulti = zoomMulti / 32.0f + 1.5f;
    alpha = toInt(MapPartsDisp[id].fadeAnim.Progress * 60.0f *
                  mapSystem.FadeAnimationDuration * 16);
  }
  float scaledFactor = 1080.0f / MapBGHeight;
  zoomMulti *= scaledFactor;
  shadowZoom *= scaledFactor;
  float xMapEdge = MapPosX + MapBGWidth;
  float yMapEdge = MapPosY + MapBGHeight;

  float xOffset = PartsOffsetData[MapPartsDisp[id].partId][2][2] - 47.0f;
  float yOffset = PartsOffsetData[MapPartsDisp[id].partId][2][3] - 17.0f;

  if (MapPosX <= xOffset + displayedSprite.Bounds.Width &&
      MapPosY <= yOffset + displayedSprite.Bounds.Height &&
      xOffset <= xMapEdge && yOffset <= yMapEdge) {
    xOffset = xOffset - MapPosX;
    yOffset = yOffset - MapPosY;
    float angle =
        toFlt(MapPartsDisp[id].angle * 2 * std::numbers::pi / 65536.0);

    float shadowScaledPosOffsetX = (xOffset + 2.0f + 46.0f) * scaledFactor;
    float shadowScaledPosOffsetY = (yOffset + 2.0f + 16.0f) * scaledFactor;
    // Shadow
    const glm::mat4 shadowTransformation = TransformationMatrix(
        {46, 16}, glm::vec2(shadowZoom), {46, 16}, angle,
        {shadowScaledPosOffsetX - 46.0f, shadowScaledPosOffsetY - 16.0f});
    Renderer->DrawSprite(displayedSprite, shadowTransformation,
                         {0.0f, 0.0f, 0.0f, (alpha >> 1) / 256.0f});

    // Tag
    const glm::vec2 scaledPosOffset =
        glm::vec2(xOffset + 46.0f, yOffset + 16.0f) * scaledFactor;
    const glm::mat4 tagTransformation =
        TransformationMatrix({46, 16}, {zoomMulti, zoomMulti}, {46, 16}, angle,
                             scaledPosOffset - glm::vec2(46.0f, 16.0f));
    Renderer->DrawSprite(displayedSprite, tagTransformation,
                         {1.0f, 1.0f, 1.0f, alpha / 256.0f});
  }
}

void MapSystem::MapDispLine(int id, int partType) {
  size_t index = static_cast<size_t>(MapPartsDisp[id].partId);
  float xOffset1 = PartsOffsetData[index][0][2];
  float yOffset1 = PartsOffsetData[index][0][3];
  float xOffset2, yOffset2;
  glm::vec4 color;
  if (partType != 7 && index <= sizeof(PartsIdMap) / sizeof(int)) {
    index = (partType == 6) ? PartsIdMap[index][0]
            : (partType > 11 && partType < 15)
                ? PartsIdMap[index][partType - 11]
                : index;
  } else if (index > sizeof(PartsIdMap) / sizeof(int)) {
    index = 0;
  }
  if (partType == 7) {
    xOffset2 = PartsOffsetData[index][0][0];
    yOffset2 = PartsOffsetData[index][0][1];
    color = RgbIntToFloat(LineColors2[MapPartsDisp[id].partId]);
  } else {
    xOffset2 = PartsOffsetData[index][0][2];
    yOffset2 = PartsOffsetData[index][0][3];
    color = RgbIntToFloat(LineColors1[MapPartsDisp[id].partId]);
  }

  float linePercent = 1.0f;
  if (MapPartsDisp[id].state == Hiding && !MapPartsDisp[id].delay) {
    linePercent =
        toFlt(MapPartsDisp[id].fadeAnim.Progress * 60.0f *
              Profile::CCLCC::MapSystem::Get().FadeAnimationDuration) /
        MapPartsDisp[id].dist;
  } else if (MapPartsDisp[id].state == Showing) {
    linePercent =
        toFlt(MapPartsDisp[id].fadeAnim.Progress * 60.0f *
              Profile::CCLCC::MapSystem::Get().FadeAnimationDuration) /
        MapPartsDisp[id].dist;
  }
  float scaledFactor = 1080.0f / MapBGHeight;

  float xDist = xOffset2 - xOffset1;
  float yDist = yOffset1 - yOffset2;
  float dist = sqrt(xDist * xDist + yDist * yDist);

  float xMapEdge = MapPosX + MapBGWidth;
  float yMapEdge = MapPosY + MapBGHeight;
  float angle = atan2(yDist, xDist);

  if (MapPosX <= xOffset2 + 20 && MapPosY <= yOffset2 + 20 &&
      xOffset2 <= xMapEdge && yOffset2 <= yMapEdge) {
    float lineWidth = abs(dist) * linePercent;
    glm::vec4 shadowTint = {0.0f, 0.0f, 0.0f, 0.5f};
    float lineX2 = xOffset1 + cosf(angle) * dist * linePercent;
    float lineY2 = yOffset1 - sinf(angle) * dist * linePercent;
    float xPos = 0.5f * (xOffset1 + lineX2 - dist * linePercent) - MapPosX;
    float yPos = (yOffset1 + lineY2) / 2.0f - MapPosY - 5.0f;
    float yPosShadow = (xDist < 0 && yDist < 0)
                           ? (yOffset1 + lineY2 - 5.0f) / 2.0f - MapPosY - 5.0f
                           : (yOffset1 + lineY2 + 5.0f) / 2.0f - MapPosY - 5.0f;

    Sprite shortenedLine = Profile::CCLCC::MapSystem::Get().MapLine;
    shortenedLine.Bounds.Width = lineWidth;

    RectF lineShadowRect(xPos * scaledFactor, yPosShadow * scaledFactor,
                         lineWidth * scaledFactor, 10.0f * scaledFactor);
    Renderer->DrawSprite(shortenedLine,
                         lineShadowRect.RotateAroundCenter(-angle), shadowTint);
    RectF lineRect(xPos * scaledFactor, yPos * scaledFactor,
                   lineWidth * scaledFactor, 10.0f * scaledFactor);
    Renderer->DrawSprite(shortenedLine, lineRect.RotateAroundCenter(-angle),
                         color);
  }
}

void MapSystem::MapPartsSort() {
  if (MapPartsMax == 0) return;
  auto partsEnd = std::remove_if(
      MapPartsDisp.begin(), MapPartsDisp.begin() + MapPartsMax,
      [](MapPartsDispStruct& part) { return part.state == Hidden; });
  for (auto it = partsEnd; it != MapPartsDisp.begin() + MapPartsMax; ++it) {
    it->partId = 0xff;
  }
  MapPartsMax = static_cast<int>(partsEnd - MapPartsDisp.begin());
}

void MapSystem::MapSetPos(float dt) {
  float mapScaler = (ScrWork[SW_MAP_ZOOM] < 100) ? 100.0f
                    : (ScrWork[SW_MAP_ZOOM] > 800)
                        ? 800.0f
                        : toFlt(ScrWork[SW_MAP_ZOOM]);
  const auto& mapSystem = Profile::CCLCC::MapSystem::Get();
  float MapSheetWidth = mapSystem.MapBgSprite.Sheet.DesignWidth;
  float MapSheetHeight = mapSystem.MapBgSprite.Sheet.DesignHeight;

  MapBGWidth = mapSystem.MapBgSprite.Sheet.DesignWidth * 100.0f / mapScaler;
  MapBGHeight = mapSystem.MapBgSprite.Sheet.DesignHeight * 100.0f / mapScaler;

  MapPosX = ScrWork[SW_MAP_POS_X] - MapBGWidth / 2;
  MapPosY = ScrWork[SW_MAP_POS_Y] - MapBGHeight / 2;

  if (!GetFlag(SF_MAP_NO_CLAMP)) {
    if (MapPosX > MapSheetWidth - MapBGWidth) {
      MapPosX = MapSheetWidth - MapBGWidth;
    }
    if (MapPosY > MapSheetHeight - MapBGHeight) {
      MapPosY = MapSheetHeight - MapBGHeight;
    }
    if (MapPosX < 0.0) {
      MapPosX = 0.0;
    }
    if (MapPosY < 0.0) {
      MapPosY = 0.0;
    }
  }

  // MapScaleMode use??
  MapFadeMain(dt);

  for (size_t i = 0; i < MapPoolCurCt.size(); ++i) {
    if (static_cast<int>(i) == HoverMapPoolIdx) {
      MapPoolCurCt[i] += (MapPoolCurCt[i] >= 16) ? 0 : 2;
    } else if (MapPoolCurCt[i]) {
      MapPoolCurCt[i] -= 2;
    }
  }
}

void MapSystem::MapFadeMain(float dt) {
  for (int i = 0; i < MapPartsMax; ++i) {
    auto& partsDispElem = MapPartsDisp[i];
    if (partsDispElem.state == Shown || partsDispElem.state == Hidden) {
      continue;
    }
    if (!GetFlag(SF_MESALLSKIP) &&
        (partsDispElem.delay == 0 || --partsDispElem.delay == 0)) {
      if (partsDispElem.state == Showing) {
        if (partsDispElem.fadeAnim.IsIn()) {
          partsDispElem.state = Shown;
        } else if (partsDispElem.fadeAnim.State == AnimationState::Stopped) {
          if (partsDispElem.type == 0 ||
              (partsDispElem.type >= 8 && partsDispElem.type <= 11)) {
            Audio::PlayInGroup(Audio::ACG_SE, "sysse", 7, false, 0.0f);
          }
          partsDispElem.fadeAnim.StartIn(true);
        }
      } else if (partsDispElem.state == Hiding) {
        if (partsDispElem.fadeAnim.IsOut()) {
          partsDispElem.state = Hidden;
        } else if (partsDispElem.fadeAnim.State == AnimationState::Stopped) {
          if (partsDispElem.type == 0 ||
              (partsDispElem.type >= 8 && partsDispElem.type <= 11)) {
            Audio::PlayInGroup(Audio::ACG_SE, "sysse", 9, false, 0.0f);
          }
          partsDispElem.fadeAnim.StartOut(true);
        }
      }
      partsDispElem.fadeAnim.Update(dt);

    } else if (GetFlag(SF_MESALLSKIP)) {
      partsDispElem.state = partsDispElem.state == Showing ? Shown : Hidden;
      partsDispElem.delay = 0;
    }
  }
  MapPartsSort();

  for (size_t i = 0; i < MapPoolDisp.size(); ++i) {
    auto& poolDispElem = MapPoolDisp[i];
    if (poolDispElem.state == Shown || poolDispElem.state == Hidden) {
      continue;
    }
    // MapFadeFl = 1;
    if (GetFlag(SF_MESALLSKIP)) {
      poolDispElem.state = poolDispElem.state == Showing ? Shown : Hidden;
      poolDispElem.delay = 0;
      continue;
    }
    if (poolDispElem.delay == 0 || --poolDispElem.delay == 0) {
      if (poolDispElem.state == Showing) {
        if (poolDispElem.fadeAnim.IsIn()) {
          poolDispElem.state = Shown;
        } else if (poolDispElem.fadeAnim.State == AnimationState::Stopped) {
          if (i % 2 == 1) {
            Audio::PlayInGroup(Audio::ACG_SE, "sysse", 7, false, 0.0f);
          }
          poolDispElem.fadeAnim.StartIn(true);
        }

      } else if (poolDispElem.state == Hiding) {
        if (poolDispElem.fadeAnim.IsOut()) {
          poolDispElem.state = Hidden;
        } else if (poolDispElem.fadeAnim.State == AnimationState::Stopped) {
          if (i % 2 == 1) {
            Audio::PlayInGroup(Audio::ACG_SE, "sysse", 9, false, 0.0f);
          }
          poolDispElem.fadeAnim.StartOut(true);
        }
      }
      poolDispElem.fadeAnim.Update(dt);
    }
  }
}

void MapSystem::Update(float dt) {
  if (ScrWork[SW_MAP_ALPHA] && GetFlag(SF_MAPENABLE)) {
    MapSetPos(dt);
  }
}

void MapSystem::Render() {
  if (!GetFlag(SF_MAPENABLE)) {
    return;
  }

  constexpr size_t mapSystemFrameBufferId = 3;
  Renderer->SetFramebuffer(mapSystemFrameBufferId);

  // Render map bg
  Sprite mapBg = Profile::CCLCC::MapSystem::Get().MapBgSprite;
  mapBg.Bounds =
      Rect(static_cast<int>(MapPosX), static_cast<int>(MapPosY),
           static_cast<int>(MapBGWidth), static_cast<int>(MapBGHeight));
  Renderer->DrawSprite(mapBg, Rect(0, 0, 1920, 1080));

  // Render map parts
  for (int i = 0; i < MapPartsMax; ++i) {
    if (MapPartsDisp[i].state == Shown ||
        (MapPartsDisp[i].state == Showing && MapPartsDisp[i].delay == 0) ||
        MapPartsDisp[i].state == Hiding) {
      switch (MapPartsDisp[i].type) {
        case 1:
          MapDispPhoto(i, 1);
          break;
        case 2:
          if (PartsOffsetData[MapPartsDisp[i].partId][1][0] ||
              PartsOffsetData[MapPartsDisp[i].partId][1][1]) {
            MapDispPhoto(i, 2);
          }
          break;
        case 3:
          if (PartsOffsetData[MapPartsDisp[i].partId][1][2] ||
              PartsOffsetData[MapPartsDisp[i].partId][1][3]) {
            MapDispPhoto(i, 3);
          }
          break;
        case 4:
          MapDispArticle(i);
          break;
        case 5:
          MapDispTag(i);
          break;
        case 6:
          if (MapPartsDisp[i].partId > 0 ||
              PartsIdMap[MapPartsDisp[i].partId][0] != 0xff)
            MapDispLine(i, 6);
          break;
        case 7:
          MapDispLine(i, 7);
          break;
        case 12:
          if (MapPartsDisp[i].partId > 0 ||
              PartsIdMap[MapPartsDisp[i].partId][1] != 0xff)
            MapDispLine(i, 12);
          break;
        case 13:
          if (MapPartsDisp[i].partId > 0 ||
              PartsIdMap[MapPartsDisp[i].partId][2] != 0xff)
            MapDispLine(i, 13);
          break;
        case 14:
          if (MapPartsDisp[i].partId > 0 ||
              PartsIdMap[MapPartsDisp[i].partId][3] != 0xff)
            MapDispLine(i, 14);
          break;
        default:
          break;
      }
    }
  }
  for (int i = 0; i < MapPartsMax; ++i) {
    if (MapPartsDisp[i].state == Shown ||
        (MapPartsDisp[i].state == Showing && MapPartsDisp[i].delay == 0) ||
        MapPartsDisp[i].state == Hiding) {
      if (MapPartsDisp[i].type == 0 || MapPartsDisp[i].type == 8 ||
          MapPartsDisp[i].type == 11 ||
          (MapPartsDisp[i].type == 9 &&
           (PartsOffsetData[MapPartsDisp[i].partId][1][0] ||
            PartsOffsetData[MapPartsDisp[i].partId][1][1])) ||
          (MapPartsDisp[i].type == 10 &&
           (PartsOffsetData[MapPartsDisp[i].partId][1][2] ||
            PartsOffsetData[MapPartsDisp[i].partId][1][3]))) {
        MapDispPin(i);
      }
    }
  }
  // Render map pool
  for (int i = 0; i < 20; ++i) {
    if (MapPoolDisp[i * 2].state == Shown ||
        MapPoolDisp[i * 2].state == Hiding ||
        (MapPoolDisp[i * 2].state == Showing &&
         MapPoolDisp[i * 2].delay == 0)) {
      MapPoolDispPhoto(i);
    }
    if (MapPoolDisp[i * 2 + 1].state == Shown ||
        MapPoolDisp[i * 2 + 1].state == Hiding ||
        (MapPoolDisp[i * 2 + 1].state == Showing &&
         MapPoolDisp[i * 2 + 1].delay == 0)) {
      MapPoolDispPin(i);
    }
  }

  Renderer->SetFramebuffer(0);

  const RectF viewport = Window->GetViewport();
  SpriteSheet frameBufferSheet(viewport.Width, viewport.Height);
  frameBufferSheet.IsScreenCap = true;
  frameBufferSheet.Texture =
      Renderer->GetFramebufferTexture(mapSystemFrameBufferId);
  Sprite frameBufferSprite(frameBufferSheet, 0.0f, 0.0f, viewport.Width,
                           viewport.Height,
                           glm::vec2(Profile::Game::Get().DesignWidth,
                                     Profile::Game::Get().DesignHeight) /
                               viewport.GetSize());

  Renderer->DrawSprite(frameBufferSprite, {0.0f, 0.0f},
                       {1.0f, 1.0f, 1.0f, ScrWork[SW_MAP_ALPHA] / 255.0f});
}
}  // namespace CCLCC
}  // namespace UI
}  // namespace Impacto