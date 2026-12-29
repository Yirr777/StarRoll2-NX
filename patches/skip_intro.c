#include "patches.h"

// Skip Intro (the Switch build's General tab; mp2_skip_intro, src/game/recomp_api.cpp, is 0 elsewhere): the game starts
// on its title. At boot the game plays the logos (overlay 0x57: Nintendo 64, Nintendo, Hudson, one after another in
// func_80102AD8_36DC78_BootLogos, which sets D_801011FC_101DFC when they end), and func_80102A04_36DBA4_BootLogos then
// calls the title's overlay (0x62) at its entry 1, the opening story before the title, setting the scene history so that
// a return from the menus comes back to its entry 0, the title alone. With Skip Intro the logos end at once (the screen
// stays black until the title fades in) and the title is called at entry 0 itself, with the same history.

s32 mp2_skip_intro(void);

// The logos' calls, as the decomp's ovl_57_BootLogos declares them.
void SprAnimKill(s16);
s16 func_8001A2F8_1AEF8(s32);
void espDispOn(s32);
void espPosSet(s32, s32, s32);
void func_8001A788_1B388(s32, u16);
s32 func_8001AAAC_1B6AC(s16, s32, s32);
void func_8001AC44_1B844(u16);

extern u16 D_801011FC_101DFC;
extern s32 D_80102D50_36DEF0_BootLogos;

RECOMP_PATCH void func_80102AD8_36DC78_BootLogos(void) {
    // @recomp With Skip Intro, no logos: the next step (func_80102950_36DAF0_BootLogos) fades out and goes on.
    if (mp2_skip_intro()) {
        D_801011FC_101DFC = 1;
        while (1) {
            HuPrcVSleep();
        }
    }
    {
        s16 temp_v0;
        u16 temp_s0;

        temp_v0 = func_8001A2F8_1AEF8(0x90000);
        temp_s0 = func_8001AAAC_1B6AC(temp_v0, 0, 1);
        espPosSet(temp_s0, 0xA0, 0x78);
        espDispOn(temp_s0);
        func_8001A788_1B388(temp_s0, 0xFFFF);
        InitFadeIn(0, 0x1E);
        while (func_8008F618_90218() != 0) {
            HuPrcVSleep();
        }
        HuPrcSleep(45);
        InitFadeOut(0, 9);
        while (func_8008F618_90218() != 0) {
            HuPrcVSleep();
        }
        func_8001AC44_1B844(temp_s0);
        SprAnimKill(temp_v0);
        HuPrcSleep(9);
        temp_v0 = func_8001A2F8_1AEF8(0x90001);
        temp_s0 = func_8001AAAC_1B6AC(temp_v0, 0, 1);
        espPosSet(temp_s0, 0xA0, 0x78);
        espDispOn(temp_s0);
        func_8001A788_1B388(temp_s0, -1);
        InitFadeIn(0, 9);
        while (func_8008F618_90218() != 0) {
            HuPrcVSleep();
        }
        HuPrcSleep(45);
        InitFadeOut(0, 9);
        while (func_8008F618_90218() != 0) {
            HuPrcVSleep();
        }
        func_8001AC44_1B844(temp_s0);
        SprAnimKill(temp_v0);
        HuPrcSleep(9);
        temp_s0 = func_8001AAAC_1B6AC(func_8001A2F8_1AEF8(0x90002), 0, 1);
        espPosSet(temp_s0, 0xA0, 0x78);
        espDispOn(temp_s0);
        func_8001A788_1B388(temp_s0, -1);
        InitFadeIn(0, 9);
        while (func_8008F618_90218() != 0) {
            HuPrcVSleep();
        }
        HuPrcSleep(45);
        D_801011FC_101DFC = 1;
        while (1) {
            HuPrcVSleep();
        }
    }
}

RECOMP_PATCH void func_80102A04_36DBA4_BootLogos(void) {
    if (func_8008F618_90218() == 0) {
        // @recomp Straight to the title (entry 0) with Skip Intro, past the opening story (entry 1).
        const s16 entry = mp2_skip_intro() ? 0 : 1;
        if (D_80102D50_36DEF0_BootLogos != 0) {
            omOvlGotoEx(0x62, entry, 0x193);
            return;
        }
        omOvlCallEx(0x62, entry, 0x193);
        omOvlHisChg(1, 0x62, 0, 0x192);
    }
}
