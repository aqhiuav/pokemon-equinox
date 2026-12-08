#ifndef GUARD_EQUINOX_GYM1_H
#define GUARD_EQUINOX_GYM1_H

#include "global.h"

/* Story & progression flags (ensure non-overlapping indices in include/constants/flags.h) */
#define FLAG_EQUINOX_INTRO_DONE         0x0900
#define FLAG_EQUINOX_GOT_STARTER        0x0901
#define FLAG_EQUINOX_RIVAL_103_DONE     0x0902
#define FLAG_EQUINOX_RIFT_1_CLEARED     0x0903
#define FLAG_EQUINOX_SHARD_1_OBTAINED   0x0904
#define FLAG_EQUINOX_RALTS_CAUGHT       0x0905
#define FLAG_EQUINOX_THICKET_GRUNT_DONE 0x0906
#define FLAG_EQUINOX_VESPER_PLAZA_DONE  0x0907
#define FLAG_EQUINOX_GYM1_PETRA_BEATEN  0x0908
#define FLAG_EQUINOX_HARD_MODE          0x0909
#define FLAG_EQUINOX_SHOW_FOLLOWER      0x090A

/* Dynamic state vars (ensure non-overlapping indices in include/constants/vars.h) */
#define VAR_EQUINOX_STORY_SCENE         0x40F0
#define VAR_EQUINOX_SHARDS_COUNT        0x40F1
#define VAR_EQUINOX_LEVEL_CAP           0x40F2
#define VAR_EQUINOX_WARDROBE_STYLE      0x40F3
#define VAR_EQUINOX_RIFT_LIGHT_METER    0x40F4
#define VAR_EQUINOX_STARTER_CHOICE      0x40F5

/* Soft level cap up to Gym 1 */
#define EQUINOX_CAP_GYM_1               17
#define EQUINOX_MAX_SHARDS              5

/* Wardrobe styles */
enum {
    WARDROBE_MIDNIGHT_INDIGO = 0,
    WARDROBE_VOLCANIC_CRIMSON,
    WARDROBE_CELESTIAL_SILVER,
    WARDROBE_FOREST_DUSK,
    WARDROBE_COUNT
};

/* Title screen & Gym 1 engine entry points */
void CB2_InitEquinoxTitleScreen(void);
u8 Equinox_GetCurrentLevelCap(void);
bool8 Equinox_IsBushRiftAnomaly(s16 x, s16 y);
void Equinox_TriggerBushRiftAnomaly(s16 x, s16 y);
void Equinox_UpdateWavyWindTiles(u16 frameCounter);
void Equinox_InteractWithFollower(void);
void Equinox_CycleWardrobeStyle(void);

#endif /* GUARD_EQUINOX_GYM1_H */
