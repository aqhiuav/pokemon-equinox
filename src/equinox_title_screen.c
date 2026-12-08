#include "global.h"
#include "equinox_gym1.h"
#include "main.h"
#include "palette.h"
#include "sprite.h"
#include "bg.h"
#include "gpu_regs.h"
#include "scanline_effect.h"
#include "window.h"
#include "text.h"
#include "menu.h"
#include "sound.h"
#include "constants/songs.h"
#include "constants/rgb.h"
#include "trig.h"
#include "malloc.h"
#include "task.h"

/* Weak fallback assets so the ROM builds cleanly before gbagfx/porytiles PNG conversions are linked.
 * Replace these weak symbols with your converted 4bpp tiles, tilemaps, and 16-color palettes. */
__attribute__((weak)) const u32 gEquinoxSkyTiles[8] = { 0 };
__attribute__((weak)) const u32 gEquinoxSkyTilemap[256] = { 0 };
__attribute__((weak)) const u16 gEquinoxSkyPalette[64] = {
    RGB(4, 3, 10), RGB(10, 6, 18), RGB(18, 9, 24), RGB(28, 17, 9),
    RGB(31, 25, 14), RGB(8, 22, 16), RGB(18, 11, 28), RGB_WHITE
};

__attribute__((weak)) const u32 gEquinoxMountainsTiles[8] = { 0 };
__attribute__((weak)) const u32 gEquinoxMountainsTilemap[256] = { 0 };

__attribute__((weak)) const u32 gEquinoxLogoTiles[8] = { 0 };
__attribute__((weak)) const u32 gEquinoxLogoTilemap[256] = { 0 };
__attribute__((weak)) const u16 gEquinoxLogoPalette[32] = {
    RGB_BLACK, RGB(24, 14, 31), RGB(16, 7, 25), RGB(31, 24, 9), RGB(22, 13, 4), RGB_WHITE
};

__attribute__((weak)) const u32 gEquinoxRayquazaGfx[512] = { 0 };
__attribute__((weak)) const u16 gEquinoxRayquazaPalette[16] = {
    RGB_BLACK, RGB(4, 4, 6), RGB(8, 8, 11), RGB(31, 23, 6), RGB(24, 8, 10), RGB(31, 28, 12), RGB_WHITE
};

#define TAG_EQUINOX_RAYQUAZA    0x4000
#define TITLE_DEMO_TIMEOUT      (60 * 12)

enum {
    TITLE_STATE_INIT = 0,
    TITLE_STATE_FADE_IN,
    TITLE_STATE_IDLE,
    TITLE_STATE_CONFIRM,
    TITLE_STATE_TO_MAIN_MENU,
    TITLE_STATE_TO_DEMO
};

struct EquinoxTitleState {
    u8 state;
    u8 raySpriteId;
    u16 frameCounter;
    u16 idleTimer;
    s16 skyScrollX;
    s16 mtnScrollX;
    s16 hoverPhase;
    bool8 promptVisible;
};

static EWRAM_DATA struct EquinoxTitleState *sTitle = NULL;

static const struct BgTemplate sEquinoxTitleBgTemplates[] = {
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0
    },
    {
        .bg = 1,
        .charBaseIndex = 1,
        .mapBaseIndex = 29,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 1,
        .baseTile = 0
    },
    {
        .bg = 2,
        .charBaseIndex = 2,
        .mapBaseIndex = 27,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 2,
        .baseTile = 0
    },
    {
        .bg = 3,
        .charBaseIndex = 3,
        .mapBaseIndex = 25,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 3,
        .baseTile = 0
    }
};

static const struct WindowTemplate sEquinoxTitleWinTemplates[] = {
    {
        .bg = 0,
        .tilemapLeft = 8,
        .tilemapTop = 17,
        .width = 14,
        .height = 2,
        .paletteNum = 15,
        .baseBlock = 0x001
    },
    DUMMY_WIN_TEMPLATE
};

static const u16 sPromptPalette[] = {
    RGB_BLACK,
    RGB(31, 28, 18),
    RGB(14, 10, 24),
    RGB_WHITE
};

static const u8 sText_PressStart[] = _("PRESS START");

static void SpriteCB_EquinoxRayquaza(struct Sprite *sprite)
{
    if (sTitle == NULL)
        return;

    sTitle->hoverPhase = (sTitle->hoverPhase + 2) & 0xFF;
    sprite->y2 = Sin(sTitle->hoverPhase, 3);
}

static const struct OamData sOamData_EquinoxRayquaza = {
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(64x64),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(64x64),
    .tileNum = 0,
    .priority = 2,
    .paletteNum = 0,
    .affineParam = 0
};

static const struct SpriteSheet sSpriteSheet_EquinoxRayquaza = {
    .data = gEquinoxRayquazaGfx,
    .size = 64 * 64 / 2,
    .tag = TAG_EQUINOX_RAYQUAZA
};

static const struct SpritePalette sSpritePalette_EquinoxRayquaza = {
    .data = gEquinoxRayquazaPalette,
    .tag = TAG_EQUINOX_RAYQUAZA
};

static const struct SpriteTemplate sSpriteTemplate_EquinoxRayquaza = {
    .tileTag = TAG_EQUINOX_RAYQUAZA,
    .paletteTag = TAG_EQUINOX_RAYQUAZA,
    .oam = &sOamData_EquinoxRayquaza,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_EquinoxRayquaza
};

static void DrawPressStartPrompt(void)
{
    FillWindowPixelBuffer(0, PIXEL_FILL(0));
    AddTextPrinterParameterized(0, FONT_SMALL, sText_PressStart, 18, 2, 0, NULL);
    CopyWindowToVram(0, COPYWIN_GFX);
}

static void UpdateTitleScroll(void)
{
    sTitle->frameCounter++;

    if ((sTitle->frameCounter & 1) == 0)
        sTitle->mtnScrollX = (sTitle->mtnScrollX + 1) & 0xFF;

    if ((sTitle->frameCounter & 3) == 0)
        sTitle->skyScrollX = (sTitle->skyScrollX + 1) & 0xFF;

    SetGpuReg(REG_OFFSET_BG1HOFS, sTitle->mtnScrollX);
    SetGpuReg(REG_OFFSET_BG1VOFS, 0);
    SetGpuReg(REG_OFFSET_BG3HOFS, sTitle->skyScrollX);
    SetGpuReg(REG_OFFSET_BG3VOFS, 0);
}

static void UpdatePromptBlink(void)
{
    bool8 show;

    if (sTitle->state == TITLE_STATE_CONFIRM)
        show = ((sTitle->frameCounter >> 2) & 1) == 0;
    else
        show = (sTitle->frameCounter % 52) < 32;

    if (show != sTitle->promptVisible)
    {
        sTitle->promptVisible = show;
        if (show)
            PutWindowTilemap(0);
        else
            ClearWindowTilemap(0);
        CopyBgTilemapBufferToVram(0);
    }
}

static void VBlankCB_EquinoxTitle(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void MainCB2_EquinoxTitle(void)
{
    if (sTitle == NULL)
        return;

    switch (sTitle->state)
    {
    case TITLE_STATE_INIT:
        sTitle->state = TITLE_STATE_FADE_IN;
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        break;

    case TITLE_STATE_FADE_IN:
        UpdateTitleScroll();
        if (!gPaletteFade.active)
        {
            sTitle->state = TITLE_STATE_IDLE;
            sTitle->idleTimer = 0;
            PutWindowTilemap(0);
            CopyBgTilemapBufferToVram(0);
            sTitle->promptVisible = TRUE;
        }
        break;

    case TITLE_STATE_IDLE:
        UpdateTitleScroll();
        UpdatePromptBlink();

        if (JOY_NEW(START_BUTTON | A_BUTTON))
        {
            PlaySE(SE_SELECT);
            sTitle->frameCounter = 0;
            sTitle->state = TITLE_STATE_CONFIRM;
            break;
        }

        if (++sTitle->idleTimer >= TITLE_DEMO_TIMEOUT)
        {
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
            sTitle->state = TITLE_STATE_TO_DEMO;
        }
        break;

    case TITLE_STATE_CONFIRM:
        UpdateTitleScroll();
        UpdatePromptBlink();

        if (++sTitle->frameCounter >= 24)
        {
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
            sTitle->state = TITLE_STATE_TO_MAIN_MENU;
        }
        break;

    case TITLE_STATE_TO_MAIN_MENU:
    case TITLE_STATE_TO_DEMO:
        UpdateTitleScroll();
        if (!gPaletteFade.active)
        {
            FREE_AND_SET_NULL(sTitle);
            SetMainCallback2(CB2_InitMainMenu);
        }
        break;
    }

    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
}

void CB2_InitEquinoxTitleScreen(void)
{
    SetVBlankCallback(NULL);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);

    ScanlineEffect_Stop();
    ResetTasks();
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetPaletteFade();

    sTitle = AllocZeroed(sizeof(*sTitle));
    if (sTitle == NULL)
    {
        SetMainCallback2(CB2_InitMainMenu);
        return;
    }

    sTitle->state = TITLE_STATE_INIT;
    sTitle->promptVisible = FALSE;

    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sEquinoxTitleBgTemplates, ARRAY_COUNT(sEquinoxTitleBgTemplates));

    SetBgTilemapBuffer(0, AllocZeroed(BG_SCREEN_SIZE));
    SetBgTilemapBuffer(1, AllocZeroed(BG_SCREEN_SIZE));
    SetBgTilemapBuffer(2, AllocZeroed(BG_SCREEN_SIZE));
    SetBgTilemapBuffer(3, AllocZeroed(BG_SCREEN_SIZE));

    LoadBgTiles(3, gEquinoxSkyTiles, sizeof(gEquinoxSkyTiles), 0);
    CopyToBgTilemapBuffer(3, gEquinoxSkyTilemap, 0, 0);

    LoadBgTiles(1, gEquinoxMountainsTiles, sizeof(gEquinoxMountainsTiles), 0);
    CopyToBgTilemapBuffer(1, gEquinoxMountainsTilemap, 0, 0);

    LoadBgTiles(2, gEquinoxLogoTiles, sizeof(gEquinoxLogoTiles), 0);
    CopyToBgTilemapBuffer(2, gEquinoxLogoTilemap, 0, 0);

    LoadPalette(gEquinoxSkyPalette, 0x00, sizeof(gEquinoxSkyPalette));
    LoadPalette(gEquinoxLogoPalette, 0x40, sizeof(gEquinoxLogoPalette));
    LoadPalette(sPromptPalette, 0xF0, sizeof(sPromptPalette));

    InitWindows(sEquinoxTitleWinTemplates);
    DrawPressStartPrompt();

    CopyBgTilemapBufferToVram(1);
    CopyBgTilemapBufferToVram(2);
    CopyBgTilemapBufferToVram(3);

    LoadSpriteSheet(&sSpriteSheet_EquinoxRayquaza);
    LoadSpritePalette(&sSpritePalette_EquinoxRayquaza);
    sTitle->raySpriteId = CreateSprite(&sSpriteTemplate_EquinoxRayquaza, 120, 92, 2);

    ShowBg(0);
    ShowBg(1);
    ShowBg(2);
    ShowBg(3);

    SetGpuReg(REG_OFFSET_DISPCNT,
              DISPCNT_OBJ_1D_MAP |
              DISPCNT_OBJ_ON |
              DISPCNT_BG0_ON |
              DISPCNT_BG1_ON |
              DISPCNT_BG2_ON |
              DISPCNT_BG3_ON);

    PlayBGM(MUS_TITLE);

    SetVBlankCallback(VBlankCB_EquinoxTitle);
    SetMainCallback2(MainCB2_EquinoxTitle);
}
