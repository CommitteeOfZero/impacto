local cgCount = 94 - 9;

root.AchievementData = {
    Type = AchievementDataType.None,

    PlatinumId = 0,
    CGAchievements = {
        { AchievementId = 42, CGsRequired = math.ceil(cgCount * 0.25) },
        { AchievementId = 43, CGsRequired = math.ceil(cgCount * 0.50) },
        { AchievementId = 44, CGsRequired = math.ceil(cgCount * 0.75) },
        { AchievementId = 45, CGsRequired = cgCount },
    },
    SpeedKingId = 48,
    AllTipsId = 50,
};
