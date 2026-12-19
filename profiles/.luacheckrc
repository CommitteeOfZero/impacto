globals = {
  "root",
}

-- Ensure this is synced with DefineEnum list in profile_internal.cpp
read_globals = {
  "include",
  "RendererType",
  "VideoPlayerType",
  "AudioBackendType",
  "TextAlignment",
  "GameFeature",
  "CharacterTypeFlags",
  "InstructionSet",
  "DrawComponentType",
  "SaveDataType",
  "AchievementDataType",
  "AchievementRarity",
  "TipsSystemType",
  "CommonMenuType",
  "SystemMenuType",
  "TitleMenuType",
  "SaveMenuType",
  "OptionsMenuType",
  "TrophyMenuType",
  "HelpMenuType",
  "BacklogMenuType",
  "EntryHighlightLocationType",
  "TipsMenuType",
  "LibraryMenuType",
  "ClearListMenuType",
  "AlbumMenuType",
  "MusicMenuType",
  "MovieMenuType",
  "ActorsVoiceMenuType",
  "DateDisplayType",
  "WaitIconType",
  "AutoIconType",
  "SkipIconType",
  "SaveIconType",
  "NametagType",
  "TipsNotificationType",
  "DialogueBoxType",
  "SysMesBoxType",
  "FontType",
  "OpacityCurve",
  "LKMVersion",
  "ShaderProgramType",
  "AutoQuickSaveType",
  "GameSpecificType",
  "DateFormatType",
  "SubtitleAssBackendType",
  "SubtitleBmpBackendType",
  "SubtitleTextBackendType",
  "SubtitleType",
  "SubtitleConfigType",
  "KeyboardScanCode",
  "ControllerButton",
  "ControllerAxis",
  "NameDispModeType",
  "NameAlignmentType",
  "WaitIconDispModeType",
  "BgEffTypeEnum",
  "StringUnitEncoding",
}

allow_defined_top = true

ignore = {
  "6", -- All formatting stuff
  "131", -- Unused globals
}

max_line_length = false
max_code_line_length = false
max_string_line_length = false
max_comment_line_length = false