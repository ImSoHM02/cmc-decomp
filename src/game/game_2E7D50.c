#include "common.h"
#include "game/script.h"
#include "game/cardman.h"
#include "game/battle.h"
#include "alchemy/igMatrixStack.h"
#include "string.h"
#include "game/stage.h"
#include "game/shop.h"
#include "game/options.h"
extern "C" u8 D_004933B0[];
extern "C" void func_0038D180(UnkActor *actor, s32 arg1, s32 arg2);
extern "C" s32 func_003937C0(UnkActor *actor, s32 id);
extern "C" s32 func_00393950(UnkActor *actor, u16 id);
extern "C" UnkBattleState *D_00493350[2];
extern "C" u8 D_00417800[][0x1C];
extern "C" u64 func_003D4B70(void);
extern "C" void func_003D4B80(void *dst, void *src, u32 size);
extern "C" s32 func_003189D0(u16 first, u16 count);
extern "C" void func_003188D0(u16 first, u16 count, u16 value);
extern "C" s32 func_00318890(u16 flag);
extern "C" s32 func_002AD940(UnkStage *stage, s32 slot, s32 owner, u32 flags, UnkObjList *list);
extern "C" s32 func_002ADCC0(UnkStage *stage, s32 slot);
extern "C" void func_00339460(UnkStageEntry *entry, s32 arg1);
extern "C" igRef<UnkObjList> func_00361BA0(void *size);
/* A saved copy of the battle state block (0x2868 bytes; func_002F3180 and func_00381500 copy it
 * whole). A unit view; UnkBattleState now has the s64 too (vars.unk158). */
typedef struct UnkBattleSave {
    /* 0x000 */ char pad000[0x158];
    /* 0x158 */ s64 unk158;
} UnkBattleSave;
extern "C" UnkBattleSave *D_00493358[];
/* D_0048FDE0 + 0x158, the live copy of UnkBattleSave.unk158. */
extern "C" s64 D_0048FF38;

extern "C" s32 func_003D4DA0(void);

/* A saved script context at D_00492460 (func_002F4FD0): the battle state block, the script's
 * call stack, its current position as a pointer and the stack depth. */
/* The first 0x198 bytes of the battle state block (battle.h's UnkBattleState). */
typedef struct UnkBattleHead {
    /* 0x000 */ s32 unk0;
    /* 0x004 */ char pad004[0xB0];
    /* 0x0B4 */ u8 flags[0x90]; /* game flags 0x580-0x9FF (the live ones are kept on a restore) */
    /* 0x144 */ char pad144[0xB];
    /* 0x14F */ u8 round;
    /* 0x150 */ char pad150[0x33];
    /* 0x183 */ u8 unk183;
    /* 0x184 */ u8 unk184;
    /* 0x185 */ u8 unk185;
    /* 0x186 */ char pad186[0x12];
} UnkBattleHead;
typedef struct UnkScriptSave {
    /* 0x000 */ UnkBattleHead battle;
    /* 0x198 */ u8 *stack[16];
    /* 0x1D8 */ u8 *code;
    /* 0x1DC */ u16 depth;
} UnkScriptSave;
/* A board cell (view of board.h's UnkBoardCell, 16 bytes). */
typedef struct UnkCell2E7 {
    /* 0x00 */ char pad00[0xC];
    /* 0x0C */ s8 height;
    /* 0x0D */ char pad0D[3];
} UnkCell2E7;
typedef struct UnkBoard2E7 {
    /* 0x00 */ char pad00[4];
    /* 0x04 */ u8 *sizes[8]; /* width and height first */
    /* 0x24 */ s32 size;
    /* 0x28 */ char pad28[8];
    /* 0x30 */ UnkCell2E7 *cells;
    /* 0x34 */ char pad34[0x10];
    /* 0x44 */ u8 unk44;
    /* 0x45 */ char pad45[0x93];
    /* 0xD8 */ s32 slot; /* a stage entry slot (func_002F06E0) */
} UnkBoard2E7;
typedef struct UnkFloat12 {
    /* 0x00 */ f32 m[12];
    /* 0x30 */ s32 w;
} UnkFloat12;
typedef struct UnkFlags122 {
    /* 0x000 */ char padF122[0x122];
    /* 0x122 */ u16 flags;
    /* 0x124 */ u16 unk124;
    /* 0x126 */ u16 unk126;
    /* 0x128 */ u16 unk128;
} UnkFlags122;
extern "C" UnkFlags122 *D_00486818;
extern "C" s32 (*jtbl_00415F10[])(void);
extern "C" s32 (*jtbl_00415F80[])(void);
extern "C" void func_003D4CA0(void);
extern "C" void func_003D4CD0(void);
extern "C" void func_003D3340(void);

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

typedef struct UnkPair {
    s32 a;
    s32 b;
} UnkPair;

typedef struct UnkVec4 {
    f32 x, y, z, w;
} UnkVec4;

/* Three vectors, a word and a matrix, copied member by member by __ct__12UnkPlacementFRC12UnkPlacement. */
typedef struct UnkPlacement {
    /* 0x00 */ UnkVec4 a;
    /* 0x10 */ UnkVec4 b;
    /* 0x20 */ UnkVec4 c;
    /* 0x30 */ s32 flags;
    /* 0x34 */ igMatrix44f m;
} UnkPlacement;

extern "C" UnkVec4 *__ct__11UnkWorldPosFRC11UnkWorldPos(UnkVec4 *dst, const UnkVec4 *src); /* UnkWorldPos's copy constructor (game/worldpos.h) */

extern "C" {

/* Handlers of func_002E8AE0, one per state. */
extern s32 (*jtbl_00415F00[])(void);
extern UnkBoard2E7 *D_005033A0;

s32 func_002DE550(s32 n);
/* The flag setters take an int here (signed compares, no truncation at the call). */
void func_003187D0(s32 flag);
void func_00318810(s32 flag);
void func_00318850(s32 flag);
void func_00318A60(s32 first, u8 count);
void func_00318C00(s32 first, u8 count);
void func_003D4AC0(void);
void func_003D4C70(void);
s32 func_002E7D50(void);
s32 func_002E7DA0(void);
s32 func_002E7DC0(void);
s32 func_002E7DE0(void);
s32 func_002E8AE0(void);
UnkPair *func_002EFEA0(UnkPair *dst, const UnkPair *src);
UnkVec4 *__ct__11UnkPlaceVecFRC11UnkPlaceVec(UnkVec4 *dst, const UnkVec4 *src);
s32 func_002F1630(void);
s32 func_002F42A0(void);
void func_003D3380(void);
s32 func_003D4D00(s32 cmd, s32 arg);
void func_003D4DD0(void);
s32 func_002F4C90(void);

}

/* Matches, but its handler table template (D_00415ED0) is in the data the image keeps as
 * assembly; it links from C once this unit's .rodata is split. */
/* Calls the handler for the current state (D_0048FDA1). */
s32 func_002E7D50(void) {
    s32 (*handlers[3])(void) = { func_002E7DA0, func_002E7DC0, func_002E7DE0 };

    return handlers[D_0048FD40.args[0]]();
}

s32 func_002E7DA0(void) {
    D_0048FD40.pos = 5;
    return 1;
}

s32 func_002E7DC0(void) {
    D_0048FD40.pos++;
    return 1;
}

s32 func_002E7DE0(void) {
    return 1;
}

extern "C" {
extern u16 D_00486652;
extern u16 D_0048FF24;
extern u8 D_0048FF2A;
u8 *func_0030BEF0(UnkMsgTable *table, s32 group, u16 n, s32 *size);
UnkBattleObj *func_00305BF0(UnkBattleMgr *mgr, u8 side, u16 a, u16 b, u16 c);
void func_00305D00(UnkBattleMgr *mgr, u8 side);
UnkTextWindow *func_00305E80(UnkBattleMgr *mgr, UnkBattleObj *obj);
void func_003060A0(UnkBattleObj *obj, u8 a);
void func_003061A0(UnkBattleObj *obj, s16 x, s16 y, u16 c, s32 d);
void func_00306310(UnkBattleObj *obj, const void *src, u32 size);
void func_0030B290(UnkTextBuf *buf, s32 tag, s32 value);
void func_002A9A00(u8 arg0, u16 arg1);
bool func_002A9B80(void);
void func_002DDF90(s32 which);
s32 func_002B17D0(s32 arg0, s32 arg1, s32 arg2);
s32 func_002B1F30(s32 handle);
}
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E7DF0);

/* Script opcode (step D_0048FD40.step, state in regs[0..2]): picks a message file and a script
 * from a window (pad 0x10/0x40 the file in 0..op[1], 0x1000/0x8000 the script in 0..op[2]).
 * 0x4000 loads file regs[1] of group 4 into the script's buffer and, with op[0] set, jumps to
 * script regs[2] & 0x7F of it, else stores the choice in variable 8; 0x2000 jumps by op[4..3]
 * (a jump to 0 keeps the window). The window closes at step 9. */
extern "C" s32 func_002E85E0(void) {
    s32 handle = D_0048FD40.regs[0].w;
    s32 file = D_0048FD40.regs[1].w;
    s32 script = D_0048FD40.regs[2].w;
    s32 old1 = -1;
    s32 old2 = -1;
    u8 *op = D_0048FD40.code + 1;
    u8 jump = op[0];
    u8 files = op[1];
    u8 scripts = op[2];
    s32 size;

    D_0048FD40.pos = 6;
    switch (D_0048FD40.step) {
    case 0: {
        UnkBattleObj *obj = func_00305BF0(D_004FDFD0, 0, 0xCC, 0x2C, 0x3FA);

        func_00306310(obj, func_0030BEF0(D_004FDFD0->msgs, 0xF, 0x3FA, &size), size);
        obj->flags |= 2;
        func_003061A0(obj, 0x1A4, 0x10, 0, 0);
        func_003060A0(obj, 1);
        file = 0;
        script = 0;
        D_00486818->flags |= 0x50;
        D_00486818->unk126 = 10;
        D_00486818->unk128 = 4;
    }
    case 1:
        if (D_0048FD40.step != 0) {
            old1 = file;
            old2 = script;
        } else {
            D_0048FD40.step++;
        }
        if (D_00486652 & 0x10) {
            file++;
        }
        if (D_00486652 & 0x40) {
            file--;
        }
        if (file < 0) {
            file = files;
        }
        if (file > files) {
            file = 0;
        }
        if (D_00486652 & 0x1000) {
            script++;
        }
        if (D_00486652 & 0x8000) {
            script--;
        }
        if (script < 0) {
            script = scripts;
        }
        if (script > scripts) {
            script = 0;
        }
        if (D_00486652 & 0x4000) {
            D_0048FF24 = file;
            D_0048FF2A = file - 1;
            func_002A9A00(0, 10);
            D_0048FD40.step++;
            break;
        }
        if (D_00486652 & 0x2000) {
            D_0048FD40.pos = (s16)((op[4] << 8) | op[3]);
            D_0048FD40.pos += 4;
            if (D_0048FD40.pos != 0) {
                D_0048FD40.step = 9;
                break;
            }
        }
        if (old1 != file || old2 != script) {
            UnkBattleObj *obj = D_004FDFD0->objs[0];
            UnkTextBuf *text = UnkTextBuf_create();
            UnkTextWindow *win;

            func_0030B8F0(text, 8, 8);
            func_0030B790(text, func_0030BEF0(D_004FDFD0->msgs, 4, script + 0xF0, &size));
            func_0030B8F0(text, 0xA0, 8);
            func_0030B290(text, 0x502, file);
            func_0030BB00(text);
            win = func_00305E80(D_004FDFD0, obj);
            win->x = 0;
            win->y = 0;
            win = func_00305E80(D_004FDFD0, obj);
            if (!(win->flags & 0x800000)) {
                win->speed = 0.0f;
            }
            func_0030C5D0(func_00305E80(D_004FDFD0, obj), text->data);
            func_0030A250(text, 1);
        }
        break;
    case 2:
        if (func_002A9B80()) {
            handle = func_002B17D0((s32)D_0048FD40.buf0, 4, (u16)file);
            if (handle != -1) {
                D_0048FD40.step++;
            }
        }
        break;
    case 3:
        if (func_002B1F30(handle)) {
            if (jump) {
                if (D_0048FD40.depth == 16) {
                    func_002DDF90(2);
                }
                D_0048FD40.code = (u8 *)D_0048FD40.buf0 + (script & 0x7F) * 4;
                D_0048FD40.code += (D_0048FD40.code[3] << 24) | (D_0048FD40.code[2] << 16) |
                                   (D_0048FD40.code[1] << 8) | D_0048FD40.code[0];
                D_0048FD40.pos = 0;
            } else {
                D_004935B0[8] = script;
            }
            D_0048FD40.step = 9;
        }
        break;
    }
    if (D_0048FD40.step == 9) {
        func_00305D00(D_004FDFD0, 0);
        return 1;
    }
    D_0048FD40.regs[0].w = handle;
    D_0048FD40.regs[1].w = file;
    D_0048FD40.regs[2].w = script;
    return 0x80;
}

s32 func_002E8AE0(void) {
    return jtbl_00415F00[D_0048FD40.args[0]]();
}

extern "C" s32 func_002E8B10(void) {
    if ((u32)D_0048FD40.regs[4].w >= 0x20) {
        D_0048FD40.regs[4].w = 0;
    }
    if ((u32)D_0048FD40.regs[5].w >= 0x115) {
        D_0048FD40.regs[5].w = 0;
    }
    D_0048FD40.regs[6].w = 1;
    D_0048FD40.regs[7].w = 0;
    D_00486818->flags |= 0xA0;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E8B70);

/* Puts a new card (id regs[5], level regs[6]) in battle slot regs[4] and makes it the current
 * actor: slots 0 and 16 take the fixed id 0x115. regs[1]: the load result; regs[2]: the side. */
extern "C" s32 func_002E9000(void) {
    UnkActor *actor;
    s32 slot = D_0048FD40.regs[4].b;
    UnkBattleCard *card = &D_0048FDE0.cards[slot];

    card->flags = 1;
    card->unk2 = 0;
    card->unk4 = 0;
    card->id = D_0048FD40.regs[5].w;
    card->flag4 = 0;
    card->unk6_5 = 1;
    card->level = D_0048FD40.regs[6].w;
    card->exp = 0;
    D_004934D0.index = 0;
    D_004933B0[D_004934D0.index] = slot;
    D_0048FD40.regs[0].w = 1;
    actor = &D_004FEA30[slot];
    if (slot == 0 || slot == 16) {
        card->id = 0x115;
        D_0048FD40.regs[1].w = func_003937C0(actor, 0x115);
    } else {
        func_0038D180(actor, D_0048FDE0.cards[slot].id, 1);
        D_0048FD40.regs[1].w = func_00393950(actor, actor->info->id);
    }
    D_0048FD40.regs[2].w = slot / 16;
    D_0048FD40.regs[3].w = slot;
    D_00503230.current = slot;
    return 1;
}

extern "C" s32 func_002E91B0(void) {
    return 1;
}

extern "C" s32 func_002E91C0(void) {
    return 1;
}

extern "C" s32 func_002E91D0(void) {
    return jtbl_00415F10[D_0048FD40.args[0]]();
}

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E9200);

extern "C" s32 func_002E96C0(void) {
    return 0x80;
}

extern "C" s32 func_002E96D0(void) {
    return 0x80;
}

extern "C" s32 func_002E96E0(void) {
    return 1;
}

extern "C" s32 func_002E96F0(void) {
    return 1;
}

extern "C" {
extern u16 D_00486650;
extern u16 D_00486652;
void func_0030B290(UnkTextBuf *buf, s32 tag, s32 value);
extern s32 D_0049B948;
extern s32 D_0049B950;
u8 *func_0030BEF0(UnkMsgTable *table, s32 group, u16 n, s32 *size);
void func_00361920(u8 *size, s32 width, s32 height);
void func_0035E3E0(struct UnkBoard2E7 *board, s32 size);
}
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E9700);

#ifdef NON_MATCHING
/* Battle opcode (step D_0048FD40.step): the board size editor. Step 0 takes the width and height
 * of the board's current size into D_0049B948/D_0049B950; step 1 toggles which one the pad
 * changes (0xA0), changes it by one (0x10 up, 0x40 down; ten with 0x800 held, kept in 1..99)
 * and redraws window 0 with both, sets the size on 0x4000 and leaves on 0x2000. */
extern "C" s32 func_002E9A90(void) {
    UnkBattleObj *obj = D_004FDFD0->objs[0];
    UnkBattleSide *side = D_004FDFD0->sides[0];
    UnkTextWindow *win = D_004FDFD0->msgs->windows[0];
    u8 *size = D_005033A0->sizes[D_005033A0->size];
    u8 changed = 0;
    s32 step;
    UnkTextBuf *text;

    switch (D_0048FD40.step) {
    case 0: {
        UnkFlags122 *flags = D_00486818;

        changed = 1;
        flags->flags = 0x50;
        flags->unk126 = 10;
        flags->unk128 = 4;
        D_0049B948 = D_005033A0->sizes[D_005033A0->size][0];
        D_0049B950 = D_005033A0->sizes[D_005033A0->size][1];
        D_0048FD40.step++;
    }
    case 1:
        if (D_00486652 & 0x4000) {
            func_00361920(size, D_0049B948, D_0049B950);
            func_0035E3E0(D_005033A0, D_005033A0->size);
            D_0048FD40.step++;
            break;
        }
        if (D_00486652 & 0x2000) {
            D_0048FD40.step++;
            break;
        }
        if (D_00486652 & 0xA0) {
            obj->flags |= 4;
            side->base ^= 1;
        }
        step = 0;
        if (D_00486652 & 0x10) {
            step = 1;
        } else if (D_00486652 & 0x40) {
            step = -1;
        }
        if (D_00486650 & 0x800) {
            step *= 10;
        }
        if (step != 0 || changed) {
            if (step != 0) {
                if (side->base != 0) {
                    D_0049B950 += step;
                    if (D_0049B950 <= 0) {
                        D_0049B950 = 1;
                    } else if (D_0049B950 >= 100) {
                        D_0049B950 = 99;
                    }
                } else {
                    D_0049B948 += step;
                    if (D_0049B948 <= 0) {
                        D_0049B948 = 1;
                    } else if (D_0049B948 >= 100) {
                        D_0049B948 = 99;
                    }
                }
                obj->flags |= 4;
            }
            text = UnkTextBuf_create();
            func_0030C580(win);
            func_0030A2A0(text);
            func_0030A2A0(&win->buf);
            text->data[text->writePos++] = 0x13;
            win->buf.data[win->buf.writePos++] = 0x28;
            win->buf.data[win->buf.writePos++] = 0x18;
            func_0030B790(text, func_0030BEF0(D_004FDFD0->msgs, 4, 0xEB, NULL));
            text->data[text->writePos++] = 0x13;
            win->buf.data[win->buf.writePos++] = 0x40;
            win->buf.data[win->buf.writePos++] = 0x18;
            func_0030B290(text, 0x4102, D_0049B948);
            text->data[text->writePos++] = 0x13;
            win->buf.data[win->buf.writePos++] = 0xA0;
            win->buf.data[win->buf.writePos++] = 0x18;
            func_0030B790(text, func_0030BEF0(D_004FDFD0->msgs, 4, 0xEC, NULL));
            text->data[text->writePos++] = 0x13;
            win->buf.data[win->buf.writePos++] = 0xC0;
            win->buf.data[win->buf.writePos++] = 0x18;
            func_0030B290(text, 0x4102, D_0049B950);
            func_0030BB00(text);
            if (!(win->flags & 0x800000)) {
                win->speed = 0.0f;
            }
            func_0030C5D0(win, text->data);
            func_0030A250(text, 1);
        }
        break;
    case 2:
        return 1;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E9A90);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E9F40);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002EAC20);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002EB3E0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002EC720);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002ED600);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002EE6A0);

extern "C" {
extern u16 D_004FE920;
extern u16 D_004FE922;
extern u16 D_00486652;
extern u8 D_0041BE60[][8];
void func_00306210(UnkBattleObj *obj);
s32 func_0036A5B0(void *board, u16 x, u16 y);
void func_00306350(UnkBattleObj *obj);
void func_0030B290(UnkTextBuf *buf, s32 tag, s32 value);
void func_00345060(UnkTextBuf *a, UnkTextBuf *b, s32 arg2);
}

extern "C" {
extern s32 D_0049BAF8;
extern u8 D_004206D0[][8];
void func_00344CB0(UnkTextBuf *a, UnkTextBuf *b, s32 arg2);
}
#ifdef NON_MATCHING
/* Battle opcode (step D_0048FD40.step): func_002EEFF0's twin for the tile values. Step 0 shows
 * tile D_0048FDE0.vars.unk14E in window 0; step 1 steps the tile (pad 0x800/0x400, wrapping at
 * 64), moves side 0's cursor (0x20/0x80), changes the tile's value under it by one (0x10 up to
 * 100, 0x40 down to 0) and redraws, and leaves on 0x2000. */
extern "C" s32 func_002EEC30(void) {
    s32 i = 0;
    UnkBattleObj *obj = D_004FDFD0->objs[i];
    UnkBattleSide *side = D_004FDFD0->sides[0];
    UnkTextWindow *win = D_004FDFD0->msgs->windows[0];
    bool changed = false;
    UnkTextBuf *text;

    switch (D_0048FD40.step) {
    case 0:
        D_0049BAF8 = D_0048FDE0.vars.unk14E;
        text = UnkTextBuf_create();
        func_0030C580(win);
        func_0030A2A0(text);
        func_0030A2A0(&win->buf);
        func_0030B290(text, 0x4102, D_0048FDE0.vars.unk14E);
        func_0030BB00(text);
        if (!(win->flags & 0x800000)) {
            win->speed = 0.0f;
        }
        func_0030C5D0(win, text->data);
        obj->flags |= 4;
        func_0030A250(text, 1);
        D_0048FD40.step++;
        break;
    case 1:
        if (D_00486652 & 0x2000) {
            return 1;
        }
        if (D_00486652 & 0x800) {
            changed = true;
            D_0049BAF8--;
        } else if (D_00486652 & 0x400) {
            changed = true;
            D_0049BAF8++;
        }
        if (D_0049BAF8 < 0) {
            D_0049BAF8 += 64;
        } else if (D_0049BAF8 >= 64) {
            D_0049BAF8 -= 64;
        }
        if (D_00486652 & 0x20) {
            side->base++;
            if (side->base >= side->unk06) {
                side->base -= side->unk06;
            }
            changed = true;
        } else if (D_00486652 & 0x80) {
            if (side->base == 0) {
                side->base = side->unk06 - 1;
            } else {
                side->base--;
            }
            changed = true;
        }
        if (D_00486652 & 0x10) {
            D_004206D0[D_0048FDE0.vars.unk14E][side->base]++;
            if (D_004206D0[D_0048FDE0.vars.unk14E][side->base] > 100) {
                D_004206D0[D_0048FDE0.vars.unk14E][side->base] = 100;
            }
            changed = true;
        } else if (D_00486652 & 0x40) {
            if (D_004206D0[D_0048FDE0.vars.unk14E][side->base] > 0) {
                D_004206D0[D_0048FDE0.vars.unk14E][side->base]--;
            }
            changed = true;
        }
        if (changed) {
            D_0048FDE0.vars.unk14E = D_0049BAF8;
            text = UnkTextBuf_create();
            func_0030C580(win);
            func_0030A2A0(text);
            func_0030A2A0(&win->buf);
            func_0030B290(text, 0x4102, D_0048FDE0.vars.unk14E);
            func_0030BB00(text);
            if (!(win->flags & 0x800000)) {
                win->speed = 0.0f;
            }
            func_0030C5D0(win, text->data);
            func_00306350(obj);
            obj->flags |= 2;
            func_0030A250(text, 1);
            func_00306210(D_004FDFD0->objs[9]);
            func_00344CB0(D_004FDFD0->texts[9], D_004FDFD0->texts2[9], 0);
            func_00306350(D_004FDFD0->objs[9]);
            D_004FDFD0->objs[9]->flags |= 2;
        }
        break;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002EEC30);
#endif

/* Battle opcode (step D_0048FD40.step): the level editor of the board cell under the cursor.
 * Step 0 shows the value of entry side 0's cursor in window 0; step 1 moves the cursor (pad
 * 0x20/0x80, wrapping at the side's count), changes the value by one (0x10 up to 100, 0x40 down
 * to 0) and redraws, and leaves on 0x2000. The object index is a local: the game copies the
 * manager pointer (`addu v0, v1, zero`) before loading objs[0], as a zero index in a register. */
extern "C" s32 func_002EEFF0(void) {
    s32 i = 0;
    UnkBattleObj *obj = D_004FDFD0->objs[i];
    UnkBattleSide *side = D_004FDFD0->sides[0];
    UnkTextWindow *win = D_004FDFD0->msgs->windows[0];
    u16 x = D_004FE920;
    u16 y = D_004FE922;
    s32 row = func_0036A5B0(D_005033A0, x, y);
    bool changed = false;
    UnkTextBuf *text;

    switch (D_0048FD40.step) {
    case 0:
        text = UnkTextBuf_create();
        func_0030C580(win);
        func_0030A2A0(text);
        func_0030A2A0(&win->buf);
        func_0030B290(text, 0x4102, D_0048FDE0.vars.unk14E);
        func_0030BB00(text);
        if (!(win->flags & 0x800000)) {
            win->speed = 0.0f;
        }
        func_0030C5D0(win, text->data);
        obj->flags |= 4;
        func_0030A250(text, 1);
        D_0048FD40.step++;
        break;
    case 1:
        if (D_00486652 & 0x2000) {
            return 1;
        }
        if (D_00486652 & 0x20) {
            side->base++;
            if (side->base >= side->unk06) {
                side->base -= side->unk06;
            }
            changed = true;
        } else if (D_00486652 & 0x80) {
            if (side->base == 0) {
                side->base = side->unk06 - 1;
            } else {
                side->base--;
            }
            changed = true;
        }
        if (D_00486652 & 0x10) {
            D_0041BE60[row][side->base]++;
            if (D_0041BE60[row][side->base] > 100) {
                D_0041BE60[row][side->base] = 100;
            }
            changed = true;
        } else if (D_00486652 & 0x40) {
            if (D_0041BE60[row][side->base] > 0) {
                D_0041BE60[row][side->base]--;
            }
            changed = true;
        }
        if (changed) {
            text = UnkTextBuf_create();
            func_0030C580(win);
            func_0030A2A0(text);
            func_0030A2A0(&win->buf);
            func_0030B290(text, 0x4102, D_0048FDE0.vars.unk14E);
            func_0030BB00(text);
            if (!(win->flags & 0x800000)) {
                win->speed = 0.0f;
            }
            func_0030C5D0(win, text->data);
            func_00306350(obj);
            obj->flags |= 2;
            func_0030A250(text, 1);
            func_00306210(D_004FDFD0->objs[8]);
            func_00345060(D_004FDFD0->texts[8], D_004FDFD0->texts2[8], 0);
            func_00306350(D_004FDFD0->objs[8]);
            D_004FDFD0->objs[8]->flags |= 2;
        }
        break;
    }
    return 0x80;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002EF320);

UnkPair *func_002EFEA0(UnkPair *dst, const UnkPair *src) {
    dst->a = src->a;
    dst->b = src->b;
    return dst;
}

typedef struct UnkFloat2 {
    f32 x, y;
} UnkFloat2;

typedef struct UnkShorts4 {
    s16 v[4];
} UnkShorts4;

typedef struct UnkWords15 {
    s32 w[15];
} UnkWords15;

/* A placement with two float blocks, two vectors, a word block and a matrix (0x1C4 bytes),
 * copied member by member by __ct__14UnkPlacementExFRC14UnkPlacementEx. */
typedef struct UnkPlacementEx {
    /* 0x000 */ UnkPlacement place;
    /* 0x074 */ u16 unk74;
    /* 0x076 */ u16 unk76;
    /* 0x078 */ s32 unk78;
    /* 0x07C */ s32 unk7C;
    /* 0x080 */ UnkFloat12 f0;
    /* 0x0B4 */ UnkFloat12 f1;
    /* 0x0E8 */ UnkVec4 v0;
    /* 0x0F8 */ UnkVec4 v1;
    /* 0x108 */ UnkVec4 unk108;
    /* 0x118 */ f32 unk118;
    /* 0x11C */ UnkFloat2 unk11C;
    /* 0x124 */ UnkFloat2 unk124;
    /* 0x12C */ u8 unk12C;
    /* 0x130 */ s32 unk130;
    /* 0x134 */ UnkWords15 words;
    /* 0x170 */ UnkShorts4 unk170;
    /* 0x178 */ igMatrix44f m;
    /* 0x1B8 */ s32 unk1B8;
    /* 0x1BC */ s32 unk1BC;
    /* 0x1C0 */ s32 unk1C0;
} UnkPlacementEx;

extern "C" UnkPlacement *__ct__12UnkPlacementFRC12UnkPlacement(UnkPlacement *dst, const UnkPlacement *src);
extern "C" UnkFloat12 *__ct__10UnkFloat12FRC10UnkFloat12(UnkFloat12 *dst, const UnkFloat12 *src);

extern "C" UnkPlacementEx *__ct__14UnkPlacementExFRC14UnkPlacementEx(UnkPlacementEx *dst, const UnkPlacementEx *src) {
    __ct__12UnkPlacementFRC12UnkPlacement(&dst->place, &src->place);
    dst->unk74 = src->unk74;
    dst->unk76 = src->unk76;
    dst->unk78 = src->unk78;
    dst->unk7C = src->unk7C;
    __ct__10UnkFloat12FRC10UnkFloat12(&dst->f0, &src->f0);
    __ct__10UnkFloat12FRC10UnkFloat12(&dst->f1, &src->f1);
    __ct__11UnkWorldPosFRC11UnkWorldPos(&dst->v0, &src->v0);
    __ct__11UnkWorldPosFRC11UnkWorldPos(&dst->v1, &src->v1);
    dst->unk108 = src->unk108;
    dst->unk118 = src->unk118;
    dst->unk11C = src->unk11C;
    dst->unk124 = src->unk124;
    dst->unk12C = src->unk12C;
    dst->unk130 = src->unk130;
    dst->words = src->words;
    dst->unk170 = src->unk170;
    func_001D9F90(&dst->m, &src->m);
    dst->unk1B8 = src->unk1B8;
    dst->unk1BC = src->unk1BC;
    dst->unk1C0 = src->unk1C0;
    return dst;
}

extern "C" UnkFloat12 *__ct__10UnkFloat12FRC10UnkFloat12(UnkFloat12 *dst, const UnkFloat12 *src) {
    dst->m[0] = src->m[0];
    dst->m[1] = src->m[1];
    dst->m[2] = src->m[2];
    dst->m[3] = src->m[3];
    dst->m[4] = src->m[4];
    dst->m[5] = src->m[5];
    dst->m[6] = src->m[6];
    dst->m[7] = src->m[7];
    dst->m[8] = src->m[8];
    dst->m[9] = src->m[9];
    dst->m[10] = src->m[10];
    dst->m[11] = src->m[11];
    dst->w = src->w;
    return dst;
}

extern "C" UnkPlacement *__ct__12UnkPlacementFRC12UnkPlacement(UnkPlacement *dst, const UnkPlacement *src) {
    __ct__11UnkWorldPosFRC11UnkWorldPos(&dst->a, &src->a);
    __ct__11UnkPlaceVecFRC11UnkPlaceVec(&dst->b, &src->b);
    __ct__11UnkWorldPosFRC11UnkWorldPos(&dst->c, &src->c);
    dst->flags = src->flags;
    func_001D9F90(&dst->m, &src->m);
    return dst;
}

UnkVec4 *__ct__11UnkPlaceVecFRC11UnkPlaceVec(UnkVec4 *dst, const UnkVec4 *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = src->w;
    return dst;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F0110);

extern "C" s32 func_002F06D0(void) {
    return 1;
}

/* Script opcode: replaces the board's stage entry (slot at 0xD8) with a new one built on
 * func_00361BA0's list for the board's size record. */
extern "C" s32 func_002F06E0(void) {
    func_002ADCC0(D_004869B0, D_005033A0->slot);
    D_005033A0->slot = func_002AD940(D_004869B0, -1, D_005033A0->unk44, 0,
                                     func_00361BA0(D_005033A0->sizes[0]));
    func_00339460(D_004869B0->entries[D_005033A0->slot], 0);
    return 1;
}

/* The game flag functions the opcodes below call. */
extern "C" {
s32 func_00318890(u16 flag);
void func_003188D0(u16 first, u16 count, u16 value);
s32 func_003189D0(u16 first, u16 count);
}

extern "C" s32 func_002F07C0(void) {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F07D0);

#ifdef NON_MATCHING
/* Script opcode: clears the height of every board cell (hard-functions.md: the game copies
 * the loop test above the loop and leaves a nop after it). */
extern "C" s32 func_002F0D70(void) {
    s32 i;
    for (i = 0; i < D_005033A0->sizes[D_005033A0->size][0] * D_005033A0->sizes[D_005033A0->size][1]; i++) {
        D_005033A0->cells[i].height = 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F0D70);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F0E00);

extern "C" {
extern u8 D_0048FF78[];
extern u8 D_004900B8[];
extern u8 D_00490180[];
extern u8 D_00490728[];
extern u8 D_00490CE8[];
extern u8 D_004917D8[];
extern u8 D_00492458[];

}
extern "C" s32 func_002F1610(void);
extern "C" s32 func_002F1620(void);

/* Calls the handler for the current state (D_0048FDA1). */
extern "C" s32 func_002F15C0(void) {
    s32 (*handlers[3])(void) = { func_002F1610, func_002F1620, func_002F1630 };

    return handlers[D_0048FD40.args[0]]();
}

extern "C" s32 func_002F1610(void) {
    return 1;
}

extern "C" s32 func_002F1620(void) {
    return 1;
}

s32 func_002F1630(void) {
    D_0048FD40.pos++;
    return 1;
}

#ifdef NON_MATCHING
/* Battle opcode (sub-opcode D_0048FD40.args[0]): sets up the debug duel. 0 sets the duel
 * defaults (two duelists named "MILLENARY SYMBOL", 500 points each) and the settings bits, 1
 * clears the battle state block first, 2 only clears it; then sets flag 0x4DC and clears 0x4A7. */
extern "C" s32 func_002F1650(void) {
    extern UnkScriptSave D_00492460;
    s32 off = 0;

    s32 step = D_0048FD40.args[0];

    if (step == 0) {
        D_0048FDE0.vars.unk186 = 0;
        D_0048FDE0.vars.unk187 = 0x80;
        D_0048FDE0.vars.unk0 = 500;
        D_0048FDE0.vars.unk14C = 1;
        D_0048FDE0.vars.unk14A = 0;
        D_00492640.bit0 = 1;
        D_00492640.bit1 = 1;
        D_00492640.bit2 = off;
        D_00492640.bit3 = off;
        func_00318810(0x403);
        D_00492640.bit4 = off;
        D_00492640.bit5 = 1;
        D_0048FDE0.vars.unk144 = 0xFFFF;
        D_00493370.unk1_3 = off;
        D_00493370.unk1_4 = off;
        D_00493370.skipText = off;
        D_00493370.unk1_6 = off;
        D_00493370.unk1_7 = off;
        D_00493370.unk2_5 = off;
        D_0048FDE0.unk8A0[0] = 'M';
        D_0048FDE0.unk8A0[1] = 'I';
        D_0048FDE0.unk8A0[2] = 'L';
        D_0048FDE0.unk8A0[3] = 'L';
        D_0048FDE0.unk8A0[4] = 'E';
        D_0048FDE0.unk8A0[5] = 'N';
        D_0048FDE0.unk8A0[6] = 'A';
        D_0048FDE0.unk8A0[7] = 'R';
        D_0048FDE0.unk8A0[8] = 'Y';
        D_0048FDE0.unk8A0[9] = ' ';
        D_0048FDE0.unk8A0[10] = 'S';
        D_0048FDE0.unk8A0[11] = 'Y';
        D_0048FDE0.unk8A0[12] = 'M';
        D_0048FDE0.unk8A0[13] = 'B';
        D_0048FDE0.unk8A0[14] = 'O';
        D_0048FDE0.unk8A0[15] = 'L';
        D_0048FDE0.unk8A0[16] = 0x1F;
        D_0048FDE0.players[0].unk2C[0] = 'M';
        D_0048FDE0.players[0].unk2C[1] = 'I';
        D_0048FDE0.players[0].unk2C[2] = 'L';
        D_0048FDE0.players[0].unk2C[3] = 'L';
        D_0048FDE0.players[0].unk2C[4] = 'E';
        D_0048FDE0.players[0].unk2C[5] = 'N';
        D_0048FDE0.players[0].unk2C[6] = 'A';
        D_0048FDE0.players[0].unk2C[7] = 'R';
        D_0048FDE0.players[0].unk2C[8] = 'Y';
        D_0048FDE0.players[0].unk2C[9] = ' ';
        D_0048FDE0.players[0].unk2C[10] = 'S';
        D_0048FDE0.players[0].unk2C[11] = 'Y';
        D_0048FDE0.players[0].unk2C[12] = 'M';
        D_0048FDE0.players[0].unk2C[13] = 'B';
        D_0048FDE0.players[0].unk2C[14] = 'O';
        D_0048FDE0.players[0].unk2C[15] = 'L';
        D_0048FDE0.players[0].unk2C[16] = 0x1F;
        D_0048FDE0.players[0].unk00 = 0;
        D_0048FDE0.players[0].unk02 = 500;
        D_0048FDE0.players[0].unk11 = 1;
        D_0048FDE0.players[0].unk13 = 2;
        D_0048FDE0.players[0].unk12 = 2;
        D_0048FDE0.players[0].unk0E = 6;
        D_0048FDE0.players[0].unk10 = 1;
        D_0048FDE0.players[0].money = 0;
        D_0048FDE0.players[0].unk15 = 0;
        D_0048FDE0.players[0].unk18 = 0.0f;
        D_0048FDE0.players[0].bits1C.bit0 = off;
        D_0048FDE0.players[0].bits1C.bit1 = off;
        D_0048FDE0.players[0].bits1C.bits2 = off;
        D_0048FDE0.players[0].unk25_4 = off;
        D_0048FDE0.players[0].unk20 = 0xE6;
        D_0048FDE0.players[0].unk1E = 0x82;
        D_0048FDE0.players[0].unk22 = 0x1E;
        D_0048FDE0.players[0].unk1D = 0x14;
        D_0048FDE0.players[0].unk24_0 = off;
        D_0048FDE0.players[0].unk24_4 = off;
        D_0048FDE0.players[0].unk25_0 = off;
        D_0048FDE0.players[0].unk14 = D_0048FDE0.players[0].unk1D;
        D_0048FDE0.players[1].unk00 = 0;
        D_0048FDE0.players[1].unk02 = 500;
        D_0048FDE0.players[1].unk11 = 0;
        D_0048FDE0.players[1].unk13 = 0;
        D_0048FDE0.players[1].unk12 = 0;
        D_0048FDE0.players[1].unk0E = 6;
        D_0048FDE0.players[1].unk10 = 0x12;
        D_0048FDE0.players[1].money = 0;
        D_0048FDE0.players[1].unk15 = 0;
        D_0048FDE0.players[1].unk18 = 0.0f;
        D_0048FDE0.players[1].bits1C.bit0 = off;
        D_0048FDE0.players[1].bits1C.bit1 = off;
        D_0048FDE0.players[1].bits1C.bits2 = off;
        D_0048FDE0.players[1].unk25_4 = off;
        D_0048FDE0.players[1].unk20 = 500;
        D_0048FDE0.players[1].unk1E = 100;
        D_0048FDE0.players[1].unk22 = 0x1E;
        D_0048FDE0.players[1].unk1D = 0x32;
        D_0048FDE0.players[1].unk24_0 = off;
        D_0048FDE0.players[1].unk24_4 = off;
        D_0048FDE0.players[1].unk25_0 = off;
        D_0048FDE0.players[1].unk14 = D_0048FDE0.players[1].unk1D;
        D_0048FDE0.vars.stage = 1;
        D_0048FDE0.vars.bits18A.bit0 = off;
        D_0048FDE0.vars.bits18A.bit1 = off;
        D_0048FDE0.vars.unk158 = 0;
    } else if (step == 1) {
        memset(D_0048FDE0.vars.flags, 0, 0x140);
        memset(D_0048FF78, 0, 0x140);
        memset(D_004900B8, 0, 0xC8);
        memset(D_00490180, 0, 0x500);
        memset(D_0048FDE0.unk8A0, 0, 0xA8);
        memset(D_00490728, 0, 0x5C0);
        memset(D_00490CE8, 0, 0xAF0);
        memset(D_004917D8, 0, 0xC80);
        memset(D_00492458, 0, 8);
        memset(&D_00492460, 0, 0x1E0);
        D_0048FDE0.vars.unk186 = 0;
        D_0048FDE0.vars.unk187 = 0x80;
        D_0048FDE0.vars.unk0 = 500;
        D_0048FDE0.vars.unk14C = 1;
        D_0048FDE0.vars.unk14A = 0;
        D_00492640.bit5 = 1;
        D_0048FDE0.vars.unk144 = 0xFFFF;
        D_0048FDE0.unk8A0[0] = 'M';
        D_0048FDE0.unk8A0[1] = 'I';
        D_0048FDE0.unk8A0[2] = 'L';
        D_0048FDE0.unk8A0[3] = 'L';
        D_0048FDE0.unk8A0[4] = 'E';
        D_0048FDE0.unk8A0[5] = 'N';
        D_0048FDE0.unk8A0[6] = 'A';
        D_0048FDE0.unk8A0[7] = 'R';
        D_0048FDE0.unk8A0[8] = 'Y';
        D_0048FDE0.unk8A0[9] = ' ';
        D_0048FDE0.unk8A0[10] = 'S';
        D_0048FDE0.unk8A0[11] = 'Y';
        D_0048FDE0.unk8A0[12] = 'M';
        D_0048FDE0.unk8A0[13] = 'B';
        D_0048FDE0.unk8A0[14] = 'O';
        D_0048FDE0.unk8A0[15] = 'L';
        D_0048FDE0.unk8A0[16] = 0x1F;
        D_0048FDE0.players[0].unk2C[0] = 'M';
        D_0048FDE0.players[0].unk2C[1] = 'I';
        D_0048FDE0.players[0].unk2C[2] = 'L';
        D_0048FDE0.players[0].unk2C[3] = 'L';
        D_0048FDE0.players[0].unk2C[4] = 'E';
        D_0048FDE0.players[0].unk2C[5] = 'N';
        D_0048FDE0.players[0].unk2C[6] = 'A';
        D_0048FDE0.players[0].unk2C[7] = 'R';
        D_0048FDE0.players[0].unk2C[8] = 'Y';
        D_0048FDE0.players[0].unk2C[9] = ' ';
        D_0048FDE0.players[0].unk2C[10] = 'S';
        D_0048FDE0.players[0].unk2C[11] = 'Y';
        D_0048FDE0.players[0].unk2C[12] = 'M';
        D_0048FDE0.players[0].unk2C[13] = 'B';
        D_0048FDE0.players[0].unk2C[14] = 'O';
        D_0048FDE0.players[0].unk2C[15] = 'L';
        D_0048FDE0.players[0].unk2C[16] = 0x1F;
        D_0048FDE0.players[0].unk00 = 0;
        D_0048FDE0.players[0].unk02 = 500;
        D_0048FDE0.players[0].unk11 = 1;
        D_0048FDE0.players[0].unk13 = 2;
        D_0048FDE0.players[0].unk12 = 2;
        D_0048FDE0.players[0].unk0E = 6;
        D_0048FDE0.players[0].unk10 = 1;
        D_0048FDE0.players[0].money = 0;
        D_0048FDE0.players[0].unk15 = 0;
        D_0048FDE0.players[0].unk18 = 0.0f;
        D_0048FDE0.players[0].bits1C.bit0 = off;
        D_0048FDE0.players[0].bits1C.bit1 = off;
        D_0048FDE0.players[0].bits1C.bits2 = off;
        D_0048FDE0.players[0].unk25_4 = off;
        D_0048FDE0.players[0].unk20 = 0xE6;
        D_0048FDE0.players[0].unk1E = 0x82;
        D_0048FDE0.players[0].unk22 = 0x1E;
        D_0048FDE0.players[0].unk1D = 0x14;
        D_0048FDE0.players[0].unk24_0 = off;
        D_0048FDE0.players[0].unk24_4 = off;
        D_0048FDE0.players[0].unk25_0 = off;
        D_0048FDE0.players[0].unk14 = D_0048FDE0.players[0].unk1D;
        D_0048FDE0.players[1].unk00 = 0;
        D_0048FDE0.players[1].unk02 = 500;
        D_0048FDE0.players[1].unk11 = 0;
        D_0048FDE0.players[1].unk13 = 0;
        D_0048FDE0.players[1].unk12 = 0;
        D_0048FDE0.players[1].unk0E = 6;
        D_0048FDE0.players[1].unk10 = 0x12;
        D_0048FDE0.players[1].money = 0;
        D_0048FDE0.players[1].unk15 = 0;
        D_0048FDE0.players[1].unk18 = 0.0f;
        D_0048FDE0.players[1].bits1C.bit0 = off;
        D_0048FDE0.players[1].bits1C.bit1 = off;
        D_0048FDE0.players[1].bits1C.bits2 = off;
        D_0048FDE0.players[1].unk25_4 = off;
        D_0048FDE0.players[1].unk20 = 500;
        D_0048FDE0.players[1].unk1E = 100;
        D_0048FDE0.players[1].unk22 = 0x1E;
        D_0048FDE0.players[1].unk1D = 0x32;
        D_0048FDE0.players[1].unk24_0 = off;
        D_0048FDE0.players[1].unk24_4 = off;
        D_0048FDE0.players[1].unk25_0 = off;
        D_0048FDE0.players[1].unk14 = D_0048FDE0.players[1].unk1D;
        D_0048FDE0.vars.stage = 1;
        D_0048FDE0.vars.bits18A.bit0 = off;
        D_0048FDE0.vars.bits18A.bit1 = off;
        D_0048FDE0.vars.unk158 = 0;
    } else if (step == 2) {
        memset(D_0048FDE0.vars.flags, 0, 0x140);
        memset(D_0048FF78, 0, 0x140);
        memset(D_004900B8, 0, 0xC8);
        memset(D_00490180, 0, 0x500);
        memset(D_0048FDE0.unk8A0, 0, 0xA8);
        memset(D_00490728, 0, 0x5C0);
        memset(D_00490CE8, 0, 0xAF0);
        memset(D_004917D8, 0, 0xC80);
        memset(D_00492458, 0, 8);
        memset(&D_00492460, 0, 0x1E0);
        D_0048FDE0.vars.unk158 = 0;
    }
    func_003187D0(0x4DC);
    func_00318810(0x4A7);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F1650);
#endif

extern "C" s32 func_002F2300(void) {
    s32 flag = (u16)((D_0048FD40.args[1] << 8) + D_0048FD40.args[0]);

    if (flag >= 0xC000) {
        func_00318850(flag & 0x3FFF);
    } else if (flag >= 0x8000) {
        func_003187D0(flag & 0x3FFF);
    } else {
        func_00318810(flag);
    }
    return 1;
}

extern "C" s32 func_002F2380(void) {
    func_003188D0((u16)((D_0048FD40.args[2] << 8) + D_0048FD40.args[1]), D_0048FD40.args[0],
                  (u16)((D_0048FD40.args[4] << 8) + D_0048FD40.args[3]));
    return 1;
}

extern "C" s32 func_002F23E0(void) {
    s32 first = (u16)((D_0048FD40.args[2] << 8) + D_0048FD40.args[1]);
    s32 count = D_0048FD40.args[0];

    if (first >= 0x8000) {
        func_00318A60(first & 0x7FFF, count);
    } else {
        func_00318C00(first, count);
    }
    return 1;
}

/* Script opcode: jumps to the s16 operand when the game flag in the first operand is clear
 * (bit 15 set: when it is set). */
extern "C" s32 func_002F2450(void) {
    u16 flag = (D_0048FD40.args[1] << 8) + D_0048FD40.args[0];

    if (flag >= 0x8000) {
        flag &= 0x7FFF;
        if (!func_00318890(flag)) {
            return 1;
        }
    } else {
        if (func_00318890(flag)) {
            return 1;
        }
    }
    D_0048FD40.pos = (s16)(D_0048FD40.args[3] << 8 | D_0048FD40.args[2]);
    D_0048FD40.pos += 3;
    return 1;
}

/* Script opcode: compares the game value in the second operand (its low 14 bits) with the
 * third, the top two bits picking the test (bits 14-15: 0 equal, 1 different, 2 above,
 * 3 below; the game value against the third), and jumps to the s16 operand when it holds. */
extern "C" s32 func_002F2500(void) {
    s32 value = (u16)((D_0048FD40.args[4] << 8) + D_0048FD40.args[3]);
    s32 id = (u16)((D_0048FD40.args[2] << 8) + D_0048FD40.args[1]);
    s32 result = (u16)func_003189D0(id & 0x3FFF, D_0048FD40.args[0]);

    if (id < 0x4000) {
        if ((u16)result != (u16)value) {
            return 1;
        }
    } else if (id < 0x8000) {
        if ((u16)result == (u16)value) {
            return 1;
        }
    } else if (id < 0xC000) {
        if ((u16)result <= (u16)value) {
            return 1;
        }
    } else {
        if ((u16)result >= (u16)value) {
            return 1;
        }
    }
    D_0048FD40.pos = (s16)(D_0048FD40.args[6] << 8 | D_0048FD40.args[5]);
    D_0048FD40.pos += 6;
    return 1;
}

extern "C" s32 func_002B75F0(s32 range);

/* Script opcode: counts the u16 entries after the operand up to the 0xFFFF end, picks one with
 * func_002B75F0 and jumps by its s16 offset. */
extern "C" s32 func_002F2640(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    u16 count = 0;
    s32 i = 0;
    s32 n;

    while (op[i + 1] != 0xFF || op[i] != 0xFF) {
        i += 2;
        count++;
    }
    n = (u16)func_002B75F0(count) * 2;
    D_0048FD40.pos += (s16)((op[n + 1] << 8) | op[n]);
    D_0048FD40.pos += n;
    return 1;
}

extern "C" void func_0035A640(void);
extern "C" void func_0036EB50(void);
extern "C" void func_00305A90(void);
extern "C" void func_0033C3D0(void);
extern "C" void func_0031EBB0(void);
extern "C" s32 func_002AE340(UnkStage *stage, s32 slot);
extern "C" void func_00321BA0(void *arg);
extern "C" s32 func_002A97E0(void);
extern "C" void func_002AA810(void *slot);
extern "C" void func_002A9900(void);
extern "C" void func_0031EB70(void);
extern "C" void func_0033C380(void);
extern "C" void func_00305A30(void);
extern "C" void func_0036EB00(void);
extern "C" void func_0035A5E0(void);
extern "C" void *D_00486518;
extern "C" u8 D_00486550;
extern "C" s64 D_00493380;

/* Multi-step opcode (D_0048FD40.step): step 0 calls five subsystem routines and func_002AE340
 * on the 256 stage slots, step 1 waits until no clip has flags bit 0, step 7 calls the seven
 * matching routines in reverse order; returns 0x81 at step 8. */
extern "C" s32 func_002F2710(void) {
    s32 i;
    u16 step = D_0048FD40.step;

    switch (step) {
    case 0:
        func_0035A640();
        func_0036EB50();
        func_00305A90();
        func_0033C3D0();
        func_0031EBB0();
        for (i = 0; i < 256; i++) {
            func_002AE340(D_004869B0, i);
        }
        D_0048FD40.step++;
    case 1:
        for (i = 0; i < 320; i++) {
            UnkClip *clip = &D_004869B0->clips[(u32)i];
            if (clip && (clip->flags & 1) == 1) {
                break;
            }
        }
        if (i == 320) {
            func_00321BA0(D_00486518);
            D_0048FD40.step++;
        }
        break;
    case 2:
        if (func_002A97E0() == 0) {
            D_0048FD40.step++;
        }
        break;
    case 3:
    case 4:
    case 5:
        D_0048FD40.step = step + 1;
        break;
    case 6:
        D_0048FD40.step = step + 1;
        break;
    case 7:
        D_00493380 = 0;
        func_002AA810(&D_00486550);
        func_002A9900();
        func_0031EB70();
        func_0033C380();
        func_00305A30();
        func_0036EB00();
        func_0035A5E0();
        D_0048FD40.step++;
        break;
    case 8:
        return 0x81;
    }
    return 0x80;
}

extern "C" {
s32 func_002B75F0(s32 range);
s32 func_002DE5B0(s32 arg0, s32 arg1);
}

#ifdef NON_MATCHING
/* Script opcode: a weighted random jump. The operands are 4-byte entries (u16 weight first)
 * up to a weight of 0xFFFF; one is picked by func_002B75F0 over the total and branched to
 * through func_002DE5B0 (operand size 3). The second loop stops on the running sum reaching
 * 0xFFFF, not on the end marker, as the game does (hard-functions.md: registers only). */
extern "C" s32 func_002F28F0(void) {
    u8 *p;
    s32 w;
    s32 total;
    s32 n;
    s32 i;
    s32 r;
    s32 sum;

    total = 0;
    n = 0;
    i = 0;
    p = D_0048FD40.code + 1;
    for (;;) {
        w = p[i] + (p[i + 1] << 8);
        if (w == 0xFFFF) {
            break;
        }
        total += w;
        i += 4;
        n++;
    }
    r = func_002B75F0(total);
    sum = 0;
    n = 0;
    i = 0;
    for (;;) {
        w = p[i] + (p[i + 1] << 8);
        if (sum == 0xFFFF) {
            break;
        }
        sum += w;
        if (r < sum) {
            return func_002DE5B0(n * 2, 3);
        }
        i += 4;
        n++;
    }
    D_0048FD40.pos = n * 4 + 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F28F0);
#endif

/* Script opcode: jumps to the s32 operand when the game flag in the first operand is clear
 * (bit 15 set: when it is set). */
extern "C" s32 func_002F29D0(void) {
    u16 flag = (D_0048FD40.args[1] << 8) + D_0048FD40.args[0];

    if (flag >= 0x8000) {
        flag &= 0x7FFF;
        if (!func_00318890(flag)) {
            return 1;
        }
    } else {
        if (func_00318890(flag)) {
            return 1;
        }
    }
    D_0048FD40.pos = D_0048FD40.args[5] << 24 | D_0048FD40.args[4] << 16 |
                     D_0048FD40.args[3] << 8 | D_0048FD40.args[2];
    D_0048FD40.pos += 3;
    return 1;
}

extern "C" s32 func_002F2AA0(void) {
    return jtbl_00415F80[D_0048FD40.args[0]]();
}

/* Battle opcode: steps 0 and 4 run card commands 0 (operand 0), 2 and 6; step 2 the same with
 * operand 1. Each wait step goes back on error 1, turns error 6 into 8 when the card has less
 * than 0x115 free, and ends on errors 0, 2 and 11; step 1 keeps the error in unk020, step 3
 * ends when the error is below it and marks a repeated error 8 with bit 4. */
extern "C" s32 func_002F2AD0(void) {
    switch (D_0048FD40.step) {
    case 0:
    case 4:
        func_003D4DD0();
        func_003D4D00(0, 0);
        func_003D4D00(2, 0);
        func_003D4D00(6, 0);
        D_0048FD40.step++;
        break;
    case 1:
        if (func_003D4DA0()) {
            switch (D_0050A250.error) {
            case 0:
            case 2:
            case 11:
                return 1;
            case 1:
                D_0048FD40.step--;
                break;
            case 6:
                if (D_0050A250.free[D_0050A250.port] < 0x115) {
                    D_0050A250.error = 8;
                }
            default:
                D_0050A250.unk020 = D_0050A250.error;
                D_0048FD40.step++;
                break;
            }
        }
        break;
    case 2:
        func_003D4DD0();
        func_003D4D00(0, 1);
        func_003D4D00(2, 0);
        func_003D4D00(6, 0);
        D_0048FD40.step++;
        break;
    case 3:
        if (func_003D4DA0()) {
            switch (D_0050A250.error) {
            case 0:
            case 2:
            case 11:
                return 1;
            case 1:
                D_0048FD40.step--;
                break;
            case 6:
                if (D_0050A250.free[D_0050A250.port] < 0x115) {
                    D_0050A250.error = 8;
                }
            default:
                if (D_0050A250.unk020 > D_0050A250.error) {
                    return 1;
                }
                if (D_0050A250.unk020 == D_0050A250.error && D_0050A250.error == 8) {
                    D_0050A250.error |= 0x10;
                    return 1;
                }
                D_0048FD40.step++;
                break;
            }
        }
        break;
    case 5:
        if (func_003D4DA0()) {
            switch (D_0050A250.error) {
            case 1:
                D_0048FD40.step--;
                break;
            case 6:
                if (D_0050A250.free[D_0050A250.port] < 0x115) {
                    D_0050A250.error = 8;
                }
            default:
                return 1;
            }
        }
        break;
    }
    return 0x80;
}

#ifdef NON_MATCHING
/* Script opcode: walks the 3-byte entries (a u16 offset, a key) to the one whose key is the
 * card manager's error or 0xFF, and jumps by its offset (hard-functions.md: block layout and
 * the nop after a call block). */
extern "C" s32 func_002F2DF0(void) {
    s32 key = D_0050A250.error;
    for (;;) {
        u8 *op = &D_0048FD40.code[D_0048FD40.pos];
        if (key == op[2] || op[2] == 0xFF) {
            D_0048FD40.pos = (s16)(D_0048FD40.pos + (D_0048FD40.code[D_0048FD40.pos + 1] << 8 | op[0]));
            func_003D4DD0();
            break;
        }
        D_0048FD40.pos += 3;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F2DF0);
#endif

/* Battle opcode: step 0 runs command 2 of game_3D3290's queue; step 1 waits for it and goes on
 * by the card manager's error (0 becomes 1; 7 runs command 3 and moves to step 2); step 2 waits. */
extern "C" s32 func_002F2E80(void) {
    switch (D_0048FD40.step) {
    case 0:
        func_003D4DD0();
        func_003D4D00(2, 0);
        D_0048FD40.step++;
        break;
    case 1:
        if (func_003D4DA0()) {
            switch (D_0050A250.error) {
            case 0:
                D_0050A250.error = 1;
            case 1:
            case 10:
            default:
                return 1;
            case 7:
                func_003D4DD0();
                func_003D4D00(3, 0);
                D_0048FD40.step++;
                break;
            }
        }
        break;
    case 2:
        if (func_003D4DA0()) {
            return 1;
        }
        break;
    }
    return 0x80;
}

/* Battle opcode: step 0 runs command 4 of game_3D3290's queue; step 1 waits for it. */
extern "C" s32 func_002F2F90(void) {
    switch (D_0048FD40.step) {
    case 0:
        func_003D4DD0();
        func_003D4D00(4, 0);
        D_0048FD40.step++;
        break;
    case 1:
        if (func_003D4DA0()) {
            return 1;
        }
        break;
    }
    return 0x80;
}

#ifdef NON_MATCHING
/* NonMatching: each wait step's "return 1" on a card error is a separate block in the game,
 * reached by a branch with the 1 in its slot; see docs/hard-functions.md */
/* Battle opcode: step 0 runs card command 2, step 1 command 8 for record unk010 once it is done,
 * step 2 copies that record (record unk010 % 3 of the card buffer, past its first word) over
 * the battle state, error 5 when its round byte is 0xFF. Any card error ends the opcode. */
extern "C" s32 func_002F3010(void) {
    switch (D_0048FD40.step) {
    case 0:
        if (D_0050A250.error != 0) {
            return 1;
        }
        func_003D4DD0();
        func_003D4D00(2, 0);
        D_0048FD40.step++;
        break;
    case 1:
        if (func_003D4DA0()) {
            switch (D_0050A250.error) {
            default:
                return 1;
            case 0:
                func_003D4DD0();
                func_003D4D00(8, D_0050A250.unk010);
                D_0048FD40.step++;
                break;
            }
        }
        break;
    case 2:
        if (func_003D4DA0()) {
            switch (D_0050A250.error) {
            case 0:
                memcpy(&D_0048FDE0, &D_0050A240->records[D_0050A250.unk010 % 3], sizeof(UnkCardRecord));
                if (D_0048FDE0.vars.round == 0xFF) {
                    D_0050A250.error = 5;
                    return 1;
                }
            default:
                return 1;
            }
        }
        break;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F3010);
#endif

/* Draft kept out of the build (equiv_check WARN on the unrolled stores; the body is in commit ddc97346, game101; hard-functions.md): the card-error returns' blocks (as func_002F3010), the
 * switch bodies' placement and the game's 8-way unrolled loops. Battle opcode: saves the battle
 * state to card record unk010 (file unk010 / 3): checks the file's records (command 12 for an
 * empty file, else 8), formats it on error 2 or 6, restores the saved state for flag 0x445
 * (2 or 3), writes the record and its save-image entry, then rewrites the save image around
 * command 9 with the file's rounds set aside (steps 5-7). */
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F3180);

extern "C" {
extern s32 D_0049BB38;
s32 func_002B17D0(s32 arg0, s32 arg1, s32 arg2);
s32 func_002B1F30(s32 handle);
void *func_002B1EA0(s32 handle);
void func_0014F610(void *p);
void func_003D4B80(void *dst, void *src, u32 size);
}
#ifdef NON_MATCHING
/* NonMatching (docs/hard-functions.md): step 5's register choice. Battle opcode: loads the
 * card pack, runs card commands 2 and 6, formats an unformatted card file (error 6), then reads
 * the 27 card files three records at a time into the save image's 0x50-byte entries. */
extern "C" s32 func_002F3DA0(void) {
    void *pack;
    s32 i;
    s32 off;
    UnkCardRecord *rec;

    switch (D_0048FD40.step) {
    case 0:
        D_0049BB38 = func_002B17D0(0, 3, 0x1F);
        D_0048FD40.step++;
        break;
    case 1:
        if (func_002B1F30(D_0049BB38)) {
            func_003D4DD0();
            func_003D4D00(2, 0);
            func_003D4D00(6, 0);
            D_0048FD40.step++;
        }
        break;
    case 2:
        if (func_003D4DA0()) {
            switch (D_0050A250.error) {
            case 0:
            case 2:
                func_003D4AC0();
                D_0050A250.unk010 = 0;
                D_0048FD40.step += 2;
                break;
            case 6:
                func_003D4DD0();
                func_003D4AC0();
                func_003D4D00(7, D_0049BB38);
                D_0050A240->sum.sum = 0x9999;
                D_0050A240->sum.check = 0x9999;
                D_0050A240->records[0].round = 0xFF;
                D_0050A240->records[1].round = 0xFF;
                D_0050A240->records[2].round = 0xFF;
                func_003D4D00(9, 0);
                func_003D4D00(5, 0);
                D_0048FD40.step++;
                break;
            default:
                pack = func_002B1EA0(D_0049BB38);
                if (pack != NULL) {
                    func_0014F610(pack);
                }
                return 1;
            }
        }
        break;
    case 3:
        if (func_003D4DA0()) {
            pack = func_002B1EA0(D_0049BB38);
            if (pack != NULL) {
                func_0014F610(pack);
            }
            return 1;
        }
        break;
    case 4:
        if (D_0050A250.unk010 == 27) {
            func_003D4DD0();
            func_003D4B80(&D_00509930, &D_00509930, 0x908);
            func_003D4D00(5, 0);
            D_0048FD40.step = 3;
        } else {
            func_003D4DD0();
            func_003D4D00(8, D_0050A250.unk010);
            D_0048FD40.step++;
        }
        break;
    case 5:
        if (func_003D4DA0()) {
            switch (D_0050A250.error) {
            case 0:
                for (i = 0, off = 0; i < 3; i++, off += sizeof(UnkCardRecord)) {
                    u8 *round;

                    D_00509930.entries[D_0050A250.unk010].unk06 =
                        func_003D4CF0((UnkCardRecord *)((u8 *)D_0050A240 + off + 8));
                    round = &D_00509930.entries[D_0050A250.unk010].round;
                    rec = (UnkCardRecord *)((u8 *)D_0050A240 + off + 8);
                    D_00509930.entries[D_0050A250.unk010].round = rec->round;
                    D_00509930.entries[D_0050A250.unk010].unk09 = rec->unk14A;
                    D_00509930.entries[D_0050A250.unk010].unk0A = rec->unk14B;
                    D_00509930.entries[D_0050A250.unk010].unk0B[0] = rec->unk183;
                    D_00509930.entries[D_0050A250.unk010].unk0B[1] = rec->unk184;
                    D_00509930.entries[D_0050A250.unk010].unk0B[2] = rec->unk185;
                    if (*round != 0xFE && *round != 0xFD && *round > 99) {
                        *round = 0xFF;
                    }
                    D_0050A250.unk010++;
                }
                D_0048FD40.step--;
                break;
            default:
                D_0050A250.unk010 += 3;
                D_0048FD40.step--;
                break;
            }
        }
        break;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F3DA0);
#endif

/* Battle opcode: step 0 runs card commands 2 and 6; step 1 waits for them and turns error 6
 * into 8 when the card has less than 0x115 free. */
extern "C" s32 func_002F4170(void) {
    switch (D_0048FD40.step) {
    case 0:
        func_003D4DD0();
        func_003D4D00(2, 0);
        func_003D4D00(6, 0);
        D_0048FD40.step++;
        break;
    case 1:
        if (func_003D4DA0()) {
            switch (D_0050A250.error) {
            case 6:
                if (D_0050A250.free[D_0050A250.port] < 0x115) {
                    D_0050A250.error = 8;
                }
                break;
            }
            return 1;
        }
        break;
    }
    return 0x80;
}

extern "C" s32 func_002F4250(void) {
    func_003D4DD0();
    func_003D4D00(1, 0);
    func_003D3380();
    return 0x81;
}

extern "C" s32 func_002F4290(void) {
    return 0x80;
}

s32 func_002F42A0(void) {
    func_003D4AC0();
    D_0050A250.saveSlot = 0;
    return 1;
}

/* Battle opcode: runs command 0 of game_3D3290's queue with the operand byte (bit 7: the low
 * bits name a side whose base is used instead). */
extern "C" s32 func_002F42D0(void) {
    u8 code = D_0048FD40.code[D_0048FD40.pos];
    s32 value = code & 0x7F;
    s32 indirect = (code & 0x80) ? 1 : 0;

    if (indirect) {
        value = D_004FDFD0->sides[(u8)value]->base;
    }
    func_003D4DD0();
    func_003D4D00(0, value);
    D_0048FD40.pos++;
    return 0x81;
}

extern "C" {
extern u16 D_00486652;
extern u16 D_00486672;
extern u16 D_00486676;
extern u16 D_00486678;
extern u16 D_004867AA;
extern u16 D_004867CA;
extern u16 D_004867CE;
extern u16 D_004867D0;
extern s32 D_0050A25C;
void func_002FF330(u32 sound, u8 a, u8 b, f32 volume);
void func_00306210(UnkBattleObj *obj);
void func_003063C0(UnkBattleObj *obj, u16 n);
}
/* Battle opcode: pad input on the card screen. Up/down (0x10/0x40) move the cursor of side
 * op[0] by a row, wrapping when the side's object allows it; left/right (0x80/0x20) step the
 * group D_0050A25C (0-8) and branch by op[5..6]; 0x4000 and 0x2000 branch by op[1..2] and
 * op[3..4]. A card error branches by op[7..8]. */
extern "C" s32 func_002F4370(void) {
    s32 n;
    UnkBattleObj *obj;
    UnkBattleSide *side;
    u16 pad;

    obj = D_004FDFD0->objs[n = D_0048FD40.code[D_0048FD40.pos]];
    side = D_004FDFD0->sides[n];
    if ((u16)func_003189D0(0x445, 2) == 3) {
        D_004867CA = 0xF0;
        D_004867CE = 0x1E;
        D_004867D0 = 4;
        pad = D_004867AA;
    } else {
        D_00486672 = 0xF0;
        D_00486676 = 0x1E;
        D_00486678 = 4;
        pad = D_00486652;
    }
    if (D_0050A250.error != 0) {
        D_0048FD40.pos += (s16)((D_0048FD40.code[D_0048FD40.pos + 8] << 8) |
                                D_0048FD40.code[D_0048FD40.pos + 7]) + 7;
        return 0x81;
    }
    if (pad & 0x10) {
        if (side->base < side->unk06) {
            if (obj->unk1466) {
                side->base += (u16)(side->unk04 / side->unk06 - 1);
            }
        } else {
            side->base -= side->unk06;
        }
        obj = D_004FDFD0->objs[(u8)(n + 2)];
        func_00306210(obj);
        func_003063C0(obj, obj->msg);
        obj = D_004FDFD0->objs[(u8)(n + 1)];
        func_00306210(obj);
        func_003063C0(obj, obj->msg);
        obj = D_004FDFD0->objs[n];
        func_00306210(obj);
        func_003063C0(obj, obj->msg);
        func_002FF330(0, 0x40, 0, 120.0f);
    } else if (pad & 0x40) {
        if (side->unk04 - side->base <= side->unk06) {
            if (obj->unk1466) {
                side->base = side->unk04 % side->unk06;
            }
        } else {
            side->base += side->unk06;
        }
        obj = D_004FDFD0->objs[(u8)(n + 2)];
        func_00306210(obj);
        func_003063C0(obj, obj->msg);
        obj = D_004FDFD0->objs[(u8)(n + 1)];
        func_00306210(obj);
        func_003063C0(obj, obj->msg);
        obj = D_004FDFD0->objs[n];
        func_00306210(obj);
        func_003063C0(obj, obj->msg);
        func_002FF330(0, 0x40, 0, 120.0f);
    } else if (pad & 0x80) {
        if (D_0050A25C != 0) {
            D_0050A25C--;
            D_0048FD40.pos += (s16)((D_0048FD40.code[D_0048FD40.pos + 6] << 8) |
                                    D_0048FD40.code[D_0048FD40.pos + 5]) + 5;
            obj = D_004FDFD0->objs[(u8)(n - 1)];
            func_00306210(obj);
            func_003063C0(obj, obj->msg);
            obj = D_004FDFD0->objs[(u8)(n + 2)];
            func_00306210(obj);
            func_003063C0(obj, obj->msg);
            obj = D_004FDFD0->objs[(u8)(n + 1)];
            func_00306210(obj);
            func_003063C0(obj, obj->msg);
            obj = D_004FDFD0->objs[n];
            func_00306210(obj);
            func_003063C0(obj, obj->msg);
            func_002FF330(0, 0x40, 0, 120.0f);
            return 0x81;
        }
    } else if (pad & 0x20) {
        if (D_0050A25C != 8) {
            D_0050A25C++;
            D_0048FD40.pos += (s16)((D_0048FD40.code[D_0048FD40.pos + 6] << 8) |
                                    D_0048FD40.code[D_0048FD40.pos + 5]) + 5;
            obj = D_004FDFD0->objs[(u8)(n - 1)];
            func_00306210(obj);
            func_003063C0(obj, obj->msg);
            obj = D_004FDFD0->objs[(u8)(n + 2)];
            func_00306210(obj);
            func_003063C0(obj, obj->msg);
            obj = D_004FDFD0->objs[(u8)(n + 1)];
            func_00306210(obj);
            func_003063C0(obj, obj->msg);
            obj = D_004FDFD0->objs[n];
            func_00306210(obj);
            func_003063C0(obj, obj->msg);
            func_002FF330(0, 0x40, 0, 120.0f);
            return 0x81;
        }
    } else if (pad & 0x4000) {
        D_00486672 = 0xF0;
        D_00486676 = 0x1E;
        D_00486678 = 4;
        D_0048FD40.pos += (s16)((D_0048FD40.code[D_0048FD40.pos + 2] << 8) |
                                D_0048FD40.code[D_0048FD40.pos + 1]) + 1;
        return 0x81;
    } else if (pad & 0x2000) {
        D_00486672 = 0xF0;
        D_00486676 = 0x1E;
        D_00486678 = 4;
        func_002FF330(2, 0x40, 0, 120.0f);
        D_0048FD40.pos += (s16)((D_0048FD40.code[D_0048FD40.pos + 4] << 8) |
                                D_0048FD40.code[D_0048FD40.pos + 3]) + 3;
        return 0x81;
    }
    return 0x80;
}

/* A 0x50-byte record of the table at D_005099D0 (view): 0xFF in the first byte marks it empty. */
typedef struct UnkSlot2F4 {
    /* 0x00 */ u8 kind;
    /* 0x01 */ char pad01[0x4F];
} UnkSlot2F4;

extern "C" {
extern UnkSlot2F4 D_005099D0[];
extern s32 D_0050A25C;
extern s32 D_0050A260;
void func_002FF330(u32 sound, u8 a, u8 b, f32 volume);
}

/* Battle opcode: picks the record of side op[0]'s base in group D_0050A25C (three per group);
 * an empty record (0xFF) plays sound 3 and branches by the offset at op[5..6], a 0xFE record
 * keeps its index in D_0050A260 and branches by op[3..4], any other by op[1..2]. */
extern "C" s32 func_002F4A00(void) {
    s32 index = D_004FDFD0->sides[D_0048FD40.code[D_0048FD40.pos]]->base + D_0050A25C * 3;
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];

    switch (D_005099D0[index].kind) {
    case 0xFF:
        D_0048FD40.pos += (s16)((op[6] << 8) | op[5]) + 5;
        func_002FF330(3, 0x40, 0, 120.0f);
        return 0x81;
    case 0xFE:
        D_0050A260 = index;
        D_0048FD40.pos += (s16)((op[4] << 8) | op[3]) + 3;
        func_002FF330(1, 0x40, 0, 120.0f);
        return 0x81;
    default:
        D_0050A260 = index;
        D_0048FD40.pos += (s16)((op[2] << 8) | op[1]) + 1;
        func_002FF330(1, 0x40, 0, 120.0f);
        return 0x81;
    }
}

/* Battle opcode: picks the record of side op[0]'s base in group D_0050A25C (three per group)
 * into D_0050A260 and branches by the offset at op[3..4] when the record is empty (0xFF), by
 * the one at op[1..2] otherwise; plays sound 1. */
extern "C" s32 func_002F4B70(void) {
    s32 index = D_004FDFD0->sides[D_0048FD40.code[D_0048FD40.pos]]->base + D_0050A25C * 3;
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];

    switch (D_005099D0[index].kind) {
    case 0xFF:
        D_0050A260 = index;
        D_0048FD40.pos += (s16)((op[4] << 8) | op[3]) + 3;
        func_002FF330(1, 0x40, 0, 120.0f);
        return 0x81;
    default:
        D_0050A260 = index;
        D_0048FD40.pos += (s16)((op[2] << 8) | op[1]) + 1;
        func_002FF330(1, 0x40, 0, 120.0f);
        return 0x81;
    }
}

s32 func_002F4C90(void) {
    func_003D4C70();
    return 0x81;
}

extern "C" s32 func_002F4CB0(void) {
    func_003D4CA0();
    return 0x81;
}

extern "C" s32 func_002F4CD0(void) {
    func_003D4CD0();
    return 0x81;
}

#ifdef NON_MATCHING
/* game_2F9AF0's message key, passed by value. */
typedef union UnkMsgKey {
    u32 value;
} UnkMsgKey;
extern "C" s32 func_002B16C0(u16 table, u16 index);
extern "C" void func_0030BE00(UnkMsgTable *msgs, s32 page, void *data, s32 size, UnkMsgKey key);
extern "C" s32 D_0049BB40;
extern "C" s32 D_0049BB48;
extern "C" s8 D_0049BB50;
extern "C" u16 D_0048FF4E[];
extern "C" u16 D_0048FF24;

/* Multi-step opcode (D_0048FD40.step): loads message file D_0048FF24 of group 4 from the
 * script's buffer, then file D_0048FF24 + 0x10 of group 0xE as message page 0x10, then the files
 * D_0048FF4E[page] of group 0xE (0xFFFF skipped) while the page D_0049BB48 is below 10. */
extern "C" s32 func_002F4CF0(void) {
    void *data;
    s32 size;

    if (!D_0049BB50) {
        D_0049BB48 = 0;
        D_0049BB50 = 1;
    }
    switch (D_0048FD40.step) {
    case 0:
        D_0049BB40 = func_002B17D0((s32)D_0048FD40.buf0, 4, D_0048FF24);
        if (D_0049BB40 != -1) {
            D_0048FD40.step++;
        }
        break;
    case 1:
        if (func_002B1F30(D_0049BB40)) {
            D_0048FD40.step++;
        }
        break;
    case 2:
        D_0049BB48 = 0x10;
        D_0049BB40 = func_002B17D0(0, 0xE, (u16)(D_0048FF24 + 0x10));
        D_0048FD40.step++;
        break;
    case 3:
        if (func_002B1F30(D_0049BB40)) {
            data = func_002B1EA0(D_0049BB40);
            size = func_002B16C0(0xE, D_0048FF24 + 0x10);
            UnkMsgKey key;
            key.value = (0xE << 16) | (D_0048FF24 + 0x10);
            func_0030BE00(D_004FDFD0->msgs, D_0049BB48, data, size, key);
            D_0048FD40.step++;
        }
        break;
    case 4:
        if (D_0049BB48 >= 10) {
            return 0x81;
        }
        if (D_0048FF4E[D_0049BB48] != 0xFFFF) {
            D_0049BB40 = func_002B17D0(0, 0xE, D_0048FF4E[D_0049BB48]);
            D_0048FD40.step++;
            break;
        }
        D_0049BB48++;
        return 0;
    case 5:
        if (func_002B1F30(D_0049BB40)) {
            data = func_002B1EA0(D_0049BB40);
            size = func_002B16C0(0xE, D_0048FF4E[D_0049BB48]);
            UnkMsgKey key;
            key.value = (0xE << 16) | D_0048FF4E[D_0049BB48];
            func_0030BE00(D_004FDFD0->msgs, D_0049BB48, data, size, key);
            D_0049BB48++;
            D_0048FD40.step--;
        }
        break;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F4CF0);
#endif

extern "C" s32 func_002F4FD0(void) {
    extern UnkScriptSave D_00492460;

    memcpy(&D_00492460.battle, &D_0048FDE0, 0x198);
    memcpy(D_00492460.stack, D_0048FD40.stack, 0x40);
    D_00492460.depth = D_0048FD40.depth;
    D_00492460.code = D_0048FD40.code + D_0048FD40.pos;
    return 0x81;
}

#ifdef NON_MATCHING
/* Script opcode: with a nonzero operand, goes back to the script context func_002F4FD0 saved;
 * otherwise puts the saved battle state back over the live one, keeping the live flags from
 * 0xB4, the first word and bytes 0x183-0x185 (round 0), plays sound 0x403 and goes on.
 * Misses on the byte copies' order (docs/hard-functions.md). */
extern "C" s32 func_002F5050(void) {
    extern UnkScriptSave D_00492460;

    if (D_0048FD40.code[D_0048FD40.pos] != 0) {
        memcpy(D_0048FD40.stack, D_00492460.stack, 0x40);
        D_0048FD40.depth = D_00492460.depth;
        D_0048FD40.code = D_00492460.code;
        D_0048FD40.pos = 0;
    } else {
        memcpy(&D_00492460.battle.flags, &D_0048FDE0.vars.flags[0xB0], 0x90);
        D_00492460.battle.unk0 = D_0048FDE0.vars.unk0;
        D_00492460.battle.round = 0;
        D_00492460.battle.unk183 = D_0048FDE0.vars.unk183;
        D_00492460.battle.unk184 = D_0048FDE0.vars.unk184;
        D_00492460.battle.unk185 = D_0048FDE0.vars.unk185;
        memcpy(&D_0048FDE0, &D_00492460.battle, 0x198);
        if (D_00492640.bit3) {
            func_003187D0(0x403);
        } else {
            func_00318810(0x403);
        }
        D_0048FD40.pos++;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F5050);
#endif

extern "C" void func_002F5190(void) {
    D_005033A0->unk44 = D_0048FDE0.vars.unk146;
    if (D_0048FDE0.vars.round == 0xFE) {
        func_002DE550(0);
    } else {
        func_002DE550(1);
    }
}

extern "C" void func_003D4B80(void *dst, void *src, u32 size);

/* Battle opcode: step 0 runs commands 2 and 5 of game_3D3290's queue around func_003D4B80 on
 * the slot table D_00509930 (0x908 bytes); step 1 waits for them. */
extern "C" s32 func_002F51F0(void) {
    switch (D_0048FD40.step) {
    case 0:
        func_003D4DD0();
        func_003D4D00(2, 0);
        func_003D4B80(&D_00509930, &D_00509930, 0x908);
        func_003D4D00(5, 0);
        D_0048FD40.step++;
        break;
    case 1:
        if (func_003D4DA0()) {
            return 0x81;
        }
        break;
    }
    return 0x80;
}

/* Sets a side's base and cursor from the two operand bytes (side, value). */
extern "C" s32 func_002F52A0(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    UnkBattleSide *side = D_004FDFD0->sides[op[0]];

    side->base = op[1];
    side->unk0A = D_0048FD40.code[D_0048FD40.pos + 1];
    D_0048FD40.pos += 2;
    return 1;
}

/* Battle opcode: step 0 runs command 2 and command 12 (with the card manager's unk010) of
 * game_3D3290's queue; step 1 waits for them. */
extern "C" s32 func_002F5310(void) {
    switch (D_0048FD40.step) {
    case 0:
        func_003D4DD0();
        func_003D4D00(2, 0);
        func_003D4D00(12, D_0050A250.unk010);
        D_0048FD40.step++;
        break;
    case 1:
        if (func_003D4DA0()) {
            return 0x81;
        }
        break;
    }
    return 0x80;
}

extern "C" s32 func_002F53A0(void) {
    D_0048FDE0.vars.round = D_0048FD40.code[D_0048FD40.pos];
    D_0048FD40.pos++;
    return 1;
}

extern "C" s32 func_002F53E0(void) {
    func_003D3340();
    return 0x81;
}

extern "C" {
extern s32 *D_004935B0;
}

/* Script opcode: copies between script variable op[0] and the system value op[2] picks (the
 * card manager's port, slot, unk010, save slot or error, or the first byte of slot record
 * op[1] & 0x7F): into the value when op[1] bit 7 is set, else into the variable (0 when there
 * is none). */
extern "C" s32 func_002F5400(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    s32 *var = &D_004935B0[op[0]];
    s32 store = (op[1] & 0x80) ? 1 : 0;
    s32 index = op[1] & 0x7F;
    u32 size = 0;
    void *value = NULL;

    switch (op[2]) {
    case 0:
        value = &D_0050A250.port;
        size = 4;
        break;
    case 1:
        value = &D_0050A250.slot;
        size = 4;
        break;
    case 2:
        value = &D_0050A250.unk010;
        size = 4;
        break;
    case 3:
        value = &D_0050A250.saveSlot;
        size = 4;
        break;
    case 4:
        value = &D_0050A250.error;
        size = 4;
        break;
    case 5:
        value = &D_00509930.entries[index].round;
        size = 1;
        break;
    }
    if (size != 0) {
        if (store) {
            if (value != NULL) {
                memcpy(value, var, size);
            }
        } else {
            *var = 0;
            if (value != NULL) {
                memcpy(var, value, size);
            }
        }
    } else {
        *var = 0;
    }
    D_004935B0[9] = 0;
    D_0048FD40.pos += 3;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F5560);

extern "C" s32 D_0050A260;
extern "C" void func_00306210(UnkBattleObj *obj);
extern "C" void func_003063C0(UnkBattleObj *obj, u16 n);

/* Sets two fields of the side at 0x160 to a random 0-2 (or 4 when the script byte is zero),
 * then reloads the messages of battle objects 6, 5 and 4. */
extern "C" s32 func_002F5660(void) {
    UnkBattleSide *side = D_004FDFD0->side160;
    UnkBattleObj *obj;

    if (D_0048FD40.code[D_0048FD40.pos]) {
        side->base = D_0050A260 % 3;
        side->unk0A = D_0050A260 % 3;
    } else {
        side->base = 4;
        side->unk0A = 4;
    }
    obj = D_004FDFD0->objs[6];
    func_00306210(obj);
    func_003063C0(obj, obj->msg);
    obj = D_004FDFD0->objs[5];
    func_00306210(obj);
    func_003063C0(obj, obj->msg);
    obj = D_004FDFD0->objs[4];
    func_00306210(obj);
    func_003063C0(obj, obj->msg);
    D_0048FD40.pos++;
    return 1;
}

extern "C" s32 func_002F5770(void) {
    if ((u16)func_003189D0(0x445, 2) == 3 && D_00493358[0]->unk158 == D_0048FF38) {
        return func_002DE550(0);
    }
    D_0048FD40.pos += 2;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F57F0);
