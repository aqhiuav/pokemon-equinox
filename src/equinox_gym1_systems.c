#include "global.h"
#include "equinox_gym1.h"
#include "event_data.h"
#include "pokemon.h"
#include "constants/species.h"
#include "constants/moves.h"
#include "constants/items.h"
#include "constants/abilities.h"
#include "constants/trainers.h"

u8 Equinox_GetCurrentLevelCap(void)
{
    u16 cap = VarGet(VAR_EQUINOX_LEVEL_CAP);
    if (cap == 0)
        return EQUINOX_CAP_GYM_1;
    return (u8)cap;
}

bool8 Equinox_IsBushRiftAnomaly(s16 x, s16 y)
{
    u32 hash = (u32)(x * 73856093) ^ (u32)(y * 19349663) ^ (u32)(VarGet(VAR_EQUINOX_SHARDS_COUNT) * 83492791);
    return (hash & 0x0F) == 0;
}

void Equinox_TriggerBushRiftAnomaly(s16 x, s16 y)
{
    VarSet(VAR_0x8004, (u16)x);
    VarSet(VAR_0x8005, (u16)y);
    VarSet(VAR_SPECIAL_4, TRUE);
}

void Equinox_UpdateWavyWindTiles(u16 frameCounter)
{
    u8 windFrame = (frameCounter >> 3) & 0x03;
    VarSet(VAR_0x8006, windFrame);
}

void Equinox_InteractWithFollower(void)
{
    u16 species = GetMonData(&gPlayerParty[0], MON_DATA_SPECIES, NULL);
    VarSet(VAR_0x8004, species);
}

void Equinox_CycleWardrobeStyle(void)
{
    u16 style = VarGet(VAR_EQUINOX_WARDROBE_STYLE);
    style = (style + 1) % WARDROBE_COUNT;
    VarSet(VAR_EQUINOX_WARDROBE_STYLE, style);
}

static const struct TrainerMonItemCustom sPetraHardcoreParty[] = {
    {
        .iv = 31,
        .lvl = 16,
        .species = SPECIES_NOSEPASS,
        .heldItem = ITEM_ORAN_BERRY,
        .moves = { MOVE_ROCK_TOMB, MOVE_THUNDER_WAVE, MOVE_HARDEN, MOVE_TACKLE }
    },
    {
        .iv = 31,
        .lvl = 16,
        .species = SPECIES_ANORITH,
        .heldItem = ITEM_ORAN_BERRY,
        .moves = { MOVE_FURY_CUTTER, MOVE_ROCK_TOMB, MOVE_MUD_SPORT, MOVE_METAL_CLAW }
    },
    {
        .iv = 31,
        .lvl = 16,
        .species = SPECIES_LILEEP,
        .heldItem = ITEM_LEFTOVERS,
        .moves = { MOVE_MEGA_DRAIN, MOVE_CONSTRICT, MOVE_CONFUSE_RAY, MOVE_INGRAIN }
    },
    {
        .iv = 31,
        .lvl = 17,
        .species = SPECIES_GEODUDE,
        .heldItem = ITEM_HARD_STONE,
        .moves = { MOVE_MAGNITUDE, MOVE_ROCK_TOMB, MOVE_ROLLOUT, MOVE_DEFENSE_CURL }
    },
    {
        .iv = 31,
        .lvl = 17,
        .species = SPECIES_ONIX,
        .heldItem = ITEM_SOFT_SAND,
        .moves = { MOVE_ROCK_TOMB, MOVE_DIG, MOVE_DRAGON_BREATH, MOVE_SCREECH }
    },
    {
        .iv = 31,
        .lvl = 18,
        .species = SPECIES_AERODACTYL,
        .heldItem = ITEM_SITRUS_BERRY,
        .moves = { MOVE_WING_ATTACK, MOVE_ROCK_TOMB, MOVE_BITE, MOVE_SUPERSONIC }
    }
};

const struct TrainerMonItemCustom *Equinox_GetPetraParty(u8 *outCount)
{
    if (FlagGet(FLAG_EQUINOX_HARD_MODE))
    {
        *outCount = ARRAY_COUNT(sPetraHardcoreParty);
        return sPetraHardcoreParty;
    }
    *outCount = 3;
    return sPetraHardcoreParty;
}
