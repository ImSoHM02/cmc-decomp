#include "common.h"
#include "game/battle.h"
#include "game/board.h"
#include "game/stage.h"

/* The board's grid, its tile table and the camera's animation entries (docs/game-engine.md,
 * "The board"). Compiled as C++, so the func_XXXXXXXX names are declared extern "C" below. */

/* The tile number of a cell id: the high byte picks a tile set, the low byte a tile in it. */
static inline s32 tileIndex(s32 id) {
    return (id & 0xFF) + D_00421610[(id >> 8) & 0xFF];
}

/* The animation one camera node plays (D_005033B0, one per node; the row is D_004877F0's current
 * node). `clips` packs a stage clip number (low word) and a frame set (high word); -1 is free. */
typedef struct UnkCamAnim {
    /* 0x000 */ u32 flags;
    /* 0x004 */ s32 index;
    /* 0x008 */ s64 clips[16];
    /* 0x088 */ s64 length;
    /* 0x090 */ s64 pos;
    /* 0x098 */ s64 start;
    /* 0x0A0 */ s64 end;
    /* 0x0A8 */ s64 speed;
    /* 0x0B0 */ f32 unkB0[3];
    /* 0x0BC */ char padBC[4];
    /* 0x0C0 */ f32 unkC0[3];
    /* 0x0CC */ char padCC[0x4C];
} UnkCamAnim;

/* A clip's animation view: clips[n]'s word 0, its list at 0x1C and that list's array at 0x10. */
typedef struct UnkClipAnimList {
    /* 0x00 */ char pad00[8];
    /* 0x08 */ s32 count;
    /* 0x0C */ char pad0C[4];
    /* 0x10 */ s32 *anims;
} UnkClipAnimList;
typedef struct UnkClipAnim {
    /* 0x00 */ char pad00[0x1C];
    /* 0x1C */ UnkClipAnimList *list;
} UnkClipAnim;

extern "C" {
extern UnkCamAnim D_005033B0[6];
extern void *D_00486518;

void func_0015F5D0(igObject *object);
void func_00321EC0(void *scene, s32 kind, igObject *object);
void func_00321EE0(void *scene, s32 kind, igObject *object);

void func_003654B0(void);
void func_003654C0(void);
igRef<igObject> func_003654D0(void);
s32 func_00366360(UnkBoardCell cell);
s32 func_003663B0(UnkBoardCell cell);
s32 func_00366400(UnkBoardCell *cells, s32 x, s32 y);
s32 func_00366460(UnkBoardView *board, s32 arg1);
igRef<igObject> func_00369FD0(UnkBoardView *board, s32 a, s32 b, f32 c);
s32 func_00366960(UnkBoardView *board, s32 a, s32 b, s32 bits, s32 set);
s32 func_00366A90(UnkBoardView *board, s32 amount);
s32 func_00366B80(UnkBoardView *board, s32 arg1);
void func_00366D30(UnkBoardView *board);
void func_00366E50(UnkBoardView *board);
s32 func_00366EC0(void *self, s16 id);
void func_00366F30(UnkBoardView *board, u16 *list, s32 count);
void func_00366FC0(UnkBoardColor *c);
void func_00367010(UnkBoardColor *c);
void func_00367060(UnkBoardColor *c);
void func_003670B0(UnkBoardColor *c);
void func_00367100(UnkBoardColor *c);
void func_00367150(UnkBoardColor *c);
igRef<igObject> func_003690F0(UnkBoardView *board, s32 a, s32 b, s32 c, s32 d, f32 e);
s32 func_0036A5B0(UnkBoardView *board, s32 x, s32 y);
s32 func_0036A610(UnkBoardView *board, s32 x, s32 y);
s32 func_0036A640(UnkBoardView *board, s32 x, s32 y);
s32 func_0036A670(UnkBoardView *board, s32 x, s32 y);
s32 func_0036A6A0(UnkBoardView *board, s32 index, s32 side);
void func_0036A710(UnkBoardView *board, s32 index, s32 side, s8 amount);
s32 func_0036A820(UnkBoardView *board, s32 x, s32 y, s32 side);
void func_0036A8B0(UnkBoardView *board, s32 x, s32 y, s32 side, s8 amount);
s32 func_0036AA20(void *self, s32 tile, s32 side);
s32 func_0036AA70(void *self, s32 side);
s32 func_0036BE80(void *self, s32 id);
s32 func_0036BEC0(void *self, s32 id);
s32 func_0036BF10(void *self, s32 id);
s32 func_0036BF60(void *self, s32 id);
s32 func_0036BFB0(void *self, s32 id);
s32 func_0036C000(void *self, s32 id);
s32 func_0036C050(void *self, s32 index);
s32 func_0036C0B0(void *self, s32 x, s32 y);
s32 func_0036C130(void *self, s32 id);
s32 func_0036C180(void *self, s32 id);
void func_0036C6F0(void);
s32 func_0036CED0(void);
void func_0036CF60(u32 value, s32 mode);
void func_0036D0E0(void);


s32 func_00365C60(void);
s32 func_003674E0(void); s32 func_00367E90(void); s32 func_003687C0(void); s32 func_00369D30(void);
s32 func_0036AAD0(void); s32 func_0036C1C0(void);
s32 func_0036C930(void); s32 func_0036D0F0(void);
s32 func_0036DA40(UnkCamNode *node);

extern s64 D_004933A8;
extern u8 D_00416570[];
extern u8 D_00416579[];
extern u8 D_0041658A[];
extern igObject *_Meta__11igTransform;
void func_003671A0(f32 *uv, s32 value, s32 tens);
void func_00367350(f32 *uv, s32 value, s32 which);
s32 func_0036C770(s32 index, s32 clipIndex, s32 set, s32 unused);
s32 func_0036CD80(s32 index);
void func_0036CFD0(f32 seconds);
void func_0036D560(UnkCamNode *node);
s32 func_0036D760(s32 index, s64 speed, u32 flags);
s32 func_0036D8E0(s32 index);
void func_00332E20(UnkStageClip *clip, s32 arg1);
s32 func_0036DCC0(s32 a, s32 b);
s32 func_002B4B50(UnkCamSlots *slots, UnkCamNode *node);
s32 func_00213E80(s32 anim);
s32 func_00317890(s32 object, igObject *meta);
s32 func_003132A0(s32 object, s32 depth);
void *memset(void *dst, s32 value, u32 size);

}

void func_003654B0(void) {
}

void func_003654C0(void) {
}

INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", func_003654D0);

INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", func_00365C60);

s32 func_00366360(UnkBoardCell cell) {
    return func_0036BF60(D_005033A0, cell.id) != 0;
}

s32 func_003663B0(UnkBoardCell cell) {
    return func_0036BE80(D_005033A0, cell.id) > 0;
}

#ifdef NON_MATCHING
s32 func_00366400(UnkBoardCell *cells, s32 x, s32 y) {
    return (s32)(1.25f * (f32)cells[x + y * D_005033A0->sizes[D_005033A0->size]->w].height);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", func_00366400);
#endif

s32 func_00366460(UnkBoardView *board, s32 arg1) {
    if (board->ref58 != NULL) {
        func_00321EE0(D_00486518, 8, board->ref58);
        board->ref58 = NULL;
    }
    if (board->refB8 != NULL) {
        func_00321EE0(D_00486518, 8, board->refB8);
        board->refB8 = NULL;
    }
    if (board->ref60 != NULL) {
        func_00321EE0(D_00486518, 8, board->ref60);
        board->ref60 = NULL;
    }
    if (board->ref68 != NULL) {
        func_00321EE0(D_00486518, 8, board->ref68);
        board->ref68 = NULL;
    }
    if (board->ref64 != NULL) {
        func_00321EE0(D_00486518, 8, D_005033A0->ref64);
        board->ref64 = NULL;
    }
    if (arg1 < 0) {
        return 0;
    }
    board->ref60 = func_003690F0(D_005033A0, 0x1000, 0, -1, 0x20000000, 0.1f);
    board->ref68 = func_003690F0(D_005033A0, 0x2000, 0, -1, 0x20000000, 0.1f);
    board->ref64 = func_00369FD0(D_005033A0, 0, 0x40000000, 0.1f);
    board->ref58 = func_003690F0(D_005033A0, 0x8000, 0, arg1, 0x40000000, 0.1f);
    func_00321EC0(D_00486518, 8, board->ref60);
    func_00321EC0(D_00486518, 8, board->ref68);
    func_00321EC0(D_00486518, 8, board->ref64);
    func_00321EC0(D_00486518, 8, board->ref58);
    return 0;
}

#ifdef NON_MATCHING
s32 func_00366960(UnkBoardView *board, s32 a, s32 b, s32 bits, s32 set) {
    s32 w = board->sizes[board->size]->w;
    s32 col0 = a % w;
    s32 col1 = b % w;
    s32 row0 = a / w;
    s32 row1 = b / w;
    s32 x0, x1, y0, y1;
    s32 x, y;

    if (col0 >= col1) {
        x0 = col1;
        x1 = col0;
    } else {
        x0 = col0;
        x1 = col1;
    }
    if (row0 < row1) {
        y0 = row0;
        y1 = row1;
    } else {
        y0 = row1;
        y1 = row0;
    }
    for (y = y0; y <= y1; y++) {
        for (x = x0; x <= x1; x++) {
            UnkBoardCell *cell = &board->cells[x + y * board->sizes[board->size]->w];

            if (set != 0) {
                cell->flags |= bits;
            } else {
                cell->flags &= bits;
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", func_00366960);
#endif

#ifdef NON_MATCHING
s32 func_00366A90(UnkBoardView *board, s32 amount) {
    UnkBoardCell *cell = board->cells;
    UnkBoardSize *size = board->sizes[board->size];
    s32 count = size->w * size->h;
    UnkBoardCell *shown = size->cells;
    s32 i;

    for (i = 0; i < count; i++) {
        if (cell->flags & 0x2000) {
            cell->height += amount;
            if (cell->height >= 100) {
                cell->height = 99;
            } else if (cell->height < -99) {
                cell->height = -99;
            }
            shown->id = cell->id;
            shown->flags = cell->flags;
            shown->unk04 = cell->unk04;
            shown->unk05 = cell->unk05;
            shown->unk06 = cell->unk06;
            shown->unk08 = cell->unk08;
            shown->unk0A = cell->unk0A;
            shown->height = cell->height;
            shown->unk0D = cell->unk0D;
            shown->unk0E = cell->unk0E;
        }
        cell++;
        shown++;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", func_00366A90);
#endif

s32 func_00366B80(UnkBoardView *board, s32 arg1) {
    if (board->ref58 != NULL) {
        func_00321EE0(D_00486518, 9, board->ref58);
        board->ref58 = NULL;
    }
    if (board->refB8 != NULL) {
        func_00321EE0(D_00486518, 9, board->refB8);
        board->refB8 = NULL;
    }
    if (arg1 == -1) {
        return 0;
    }
    board->ref58 = func_003690F0(D_005033A0, 0x4000, 0, arg1, 0x40000000, 0.2f);
    func_00321EC0(D_00486518, 9, board->ref58);
    return 0;
}

void func_00366D30(UnkBoardView *board) {
    if (board->ref5C != NULL) {
        func_00321EE0(D_00486518, 10, board->ref5C);
        board->ref5C = NULL;
    }
    board->ref5C = func_003654D0();
    func_00321EC0(D_00486518, 10, board->ref5C);
}

void func_00366E50(UnkBoardView *board) {
    if (board->ref5C != NULL) {
        func_00321EE0(D_00486518, 10, board->ref5C);
        board->ref5C = NULL;
    }
}

#ifdef NON_MATCHING
s32 func_00366EC0(void *self, s16 id) {
    UnkBoardCell *cell = D_005033A0->cells;
    UnkBoardSize *size = D_005033A0->sizes[D_005033A0->size];
    s32 count = size->w * size->h;
    UnkBoardCell *shown = size->cells;
    s32 i;

    for (i = 0; i < count; i++) {
        if (cell->flags & 0x2000) {
            cell->id = id;
            shown->id = id;
        }
        cell++;
        shown++;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", func_00366EC0);
#endif

#ifdef NON_MATCHING
/* Bubble sort of a cell list by height. */
void func_00366F30(UnkBoardView *board, u16 *list, s32 count) {
    s32 pass, i, last;

    last = count - 1;
    for (pass = count - 1; pass > 0; pass--) {
        s32 swapped = 0;

        for (i = 0; i < last; i++) {
            u16 *pair = &list[i];
            u16 a = pair[0];
            u16 b = pair[1];

            if (board->cells[b].height < board->cells[a].height) {
                pair[0] = b;
                pair[1] = a;
                swapped = i + 1;
            }
        }
        last = swapped;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", func_00366F30);
#endif

void func_00366FC0(UnkBoardColor *c) {
    c[0].r = 0;
    c[0].g = 0;
    c[0].b = 0;
    c[0].a = 0;
    c[1].r = 0;
    c[1].g = 0;
    c[1].b = 0;
    c[1].a = 0;
    c[2].r = 0;
    c[2].g = 0;
    c[2].b = 0;
    c[2].a = 0;
    c[3].r = 0;
    c[3].g = 0;
    c[3].b = 0;
    c[3].a = 0;
}

void func_00367010(UnkBoardColor *c) {
    c[0].r = 0;
    c[0].g = 0xF0;
    c[0].b = 0x40;
    c[0].a = 0x80;
    c[1].r = 0;
    c[1].g = 0xF0;
    c[1].b = 0x40;
    c[1].a = 0x80;
    c[2].r = 0;
    c[2].g = 0xF0;
    c[2].b = 0x40;
    c[2].a = 0x80;
    c[3].r = 0;
    c[3].g = 0xF0;
    c[3].b = 0x40;
    c[3].a = 0x80;
}

void func_00367060(UnkBoardColor *c) {
    c[0].r = 0;
    c[0].g = 0xF0;
    c[0].b = 0x40;
    c[0].a = 0x80;
    c[1].r = 0;
    c[1].g = 0xF0;
    c[1].b = 0x40;
    c[1].a = 0x80;
    c[2].r = 0;
    c[2].g = 0xF0;
    c[2].b = 0x40;
    c[2].a = 0x80;
    c[3].r = 0;
    c[3].g = 0xF0;
    c[3].b = 0x40;
    c[3].a = 0x80;
}

void func_003670B0(UnkBoardColor *c) {
    c[0].r = 0;
    c[0].g = 0x40;
    c[0].b = 0xF0;
    c[0].a = 0x40;
    c[1].r = 0;
    c[1].g = 0x40;
    c[1].b = 0xF0;
    c[1].a = 0x40;
    c[2].r = 0;
    c[2].g = 0x40;
    c[2].b = 0xF0;
    c[2].a = 0x40;
    c[3].r = 0;
    c[3].g = 0x40;
    c[3].b = 0xF0;
    c[3].a = 0x40;
}

void func_00367100(UnkBoardColor *c) {
    c[0].r = 0;
    c[0].g = 0x60;
    c[0].b = 0;
    c[0].a = 0x40;
    c[1].r = 0;
    c[1].g = 0x60;
    c[1].b = 0;
    c[1].a = 0x40;
    c[2].r = 0;
    c[2].g = 0x60;
    c[2].b = 0;
    c[2].a = 0x40;
    c[3].r = 0;
    c[3].g = 0x60;
    c[3].b = 0;
    c[3].a = 0x40;
}

void func_00367150(UnkBoardColor *c) {
    c[0].r = 0x60;
    c[0].g = 0x60;
    c[0].b = 0x60;
    c[0].a = 0x20;
    c[1].r = 0x60;
    c[1].g = 0x60;
    c[1].b = 0x60;
    c[1].a = 0x20;
    c[2].r = 0x60;
    c[2].g = 0x60;
    c[2].b = 0x60;
    c[2].a = 0x20;
    c[3].r = 0x60;
    c[3].g = 0x60;
    c[3].b = 0x60;
    c[3].a = 0x20;
}

#ifdef NON_MATCHING
void func_003671A0(f32 *uv, s32 value, s32 tens) {
    f32 digit;

    if (value < 0) {
        value = -value;
    }
    if (tens != 0) {
        digit = value / 10;
    } else {
        digit = value % 10;
    }
    if (digit < 9.0f) {
        u32 width = D_00416570[(s32)digit];
        f32 left = 13.0f * digit;
        f32 right = (left + width) / 128.0f;

        left = left / 128.0f;
        uv[0] = left;
        uv[1] = 0.0f;
        uv[2] = right;
        uv[3] = 0.0f;
        uv[4] = left;
        uv[5] = 0.21875f;
        uv[6] = right;
        uv[7] = 0.21875f;
    } else {
        f32 index = digit - 9.0f;
        u32 width = D_00416579[(s32)index];
        f32 left = 13.0f * index;
        f32 right = (left + width) / 128.0f;

        left = left / 128.0f;
        uv[0] = left;
        uv[1] = 0.21875f;
        uv[2] = right;
        uv[3] = 0.21875f;
        uv[4] = left;
        uv[5] = 0.4375f;
        uv[6] = right;
        uv[7] = 0.4375f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", func_003671A0);
#endif

#ifdef NON_MATCHING
void func_00367350(f32 *uv, s32 value, s32 which) {
    which &= 0xFF;
    if (which == 0) {
        value = (value >> 12) & 0xF;
    } else if (which == 1) {
        value = (value >> 8) & 0xF;
    } else if (which == 2) {
        value = (value >> 4) & 0xF;
    } else if (which == 3) {
        value &= 0xF;
    }
    if (value >= 9) {
        s32 index = value - 9;
        s32 x = index * 13;
        f32 left = (f32)x / 128.0f;
        f32 right;

        if (index > 0) {
            right = (f32)(D_0041658A[index] + x) / 128.0f;
        } else {
            right = (f32)(D_00416579[index] + x) / 128.0f;
        }
        uv[0] = left;
        uv[1] = 0.21875f;
        uv[2] = right;
        uv[3] = 0.21875f;
        uv[4] = left;
        uv[5] = 0.4375f;
        uv[6] = right;
        uv[7] = 0.4375f;
    } else {
        s32 x = value * 13;
        f32 left = (f32)x / 128.0f;
        f32 right = (f32)(D_00416570[value] + x) / 128.0f;

        uv[0] = left;
        uv[1] = 0.0f;
        uv[2] = right;
        uv[3] = 0.0f;
        uv[4] = left;
        uv[5] = 0.21875f;
        uv[6] = right;
        uv[7] = 0.21875f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", func_00367350);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", func_003674E0);

INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", func_00367E90);

INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", func_003687C0);

INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", func_003690F0);

INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", func_00369D30);

INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", func_00369FD0);

s32 func_0036A5B0(UnkBoardView *board, s32 x, s32 y) {
    return tileIndex(board->cells[x + y * board->sizes[board->size]->w].id);
}

s32 func_0036A610(UnkBoardView *board, s32 x, s32 y) {
    return func_0036BE80(board, board->cells[x + y * board->sizes[board->size]->w].id);
}

s32 func_0036A640(UnkBoardView *board, s32 x, s32 y) {
    return func_0036BFB0(board, board->cells[x + y * board->sizes[board->size]->w].id);
}

s32 func_0036A670(UnkBoardView *board, s32 x, s32 y) {
    return func_0036BF60(board, board->cells[x + y * board->sizes[board->size]->w].id);
}

#ifdef NON_MATCHING
s32 func_0036A6A0(UnkBoardView *board, s32 index, s32 side) {
    s32 id = board->cells[index].id;
    s32 bonus = D_004917D8[index][side];

    return bonus + D_0041BE60[tileIndex(id)][side];
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", func_0036A6A0);
#endif

#ifdef NON_MATCHING
void func_0036A710(UnkBoardView *board, s32 index, s32 side, s8 amount) {
    s8 *bonus = &D_004917D8[index][side];
    s32 id = board->cells[index].id;
    s32 sum = *bonus + D_0041BE60[tileIndex(id)][side] + amount;

    if (sum > 100) {
        *bonus = 100 - D_0041BE60[tileIndex(id)][side];
    } else if (sum >= 0) {
        *bonus += amount;
    } else {
        *bonus = -D_0041BE60[tileIndex(id)][side];
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", func_0036A710);
#endif

#ifdef NON_MATCHING
s32 func_0036A820(UnkBoardView *board, s32 x, s32 y, s32 side) {
    s32 index = x + y * board->sizes[board->size]->w;

    return D_004917D8[index][side] + D_0041BE60[tileIndex(board->cells[index].id)][side];
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", func_0036A820);
#endif

#ifdef NON_MATCHING
void func_0036A8B0(UnkBoardView *board, s32 x, s32 y, s32 side, s8 amount) {
    s32 index = x + y * board->sizes[board->size]->w;
    s8 *bonus = &D_004917D8[index][side];
    s32 sum = *bonus + D_0041BE60[tileIndex(board->cells[index].id)][side] + amount;

    if (sum > 100) {
        *bonus = 100 - D_0041BE60[tileIndex(board->cells[index].id)][side];
    } else if (sum >= 0) {
        *bonus += amount;
    } else {
        *bonus = -D_0041BE60[tileIndex(board->cells[index].id)][side];
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", func_0036A8B0);
#endif

s32 func_0036AA20(void *self, s32 tile, s32 side) {
    s32 base = D_004206D0[tile][side];
    s32 value;

    if (base == 0) {
        return 0;
    }
    value = D_00492458[side] + base;
    if (value < 0) {
        return 0;
    }
    return value;
}

s32 func_0036AA70(void *self, s32 side) {
    s32 base = D_004206D0[D_0048FDE0.vars.unk14E][side];
    s32 value;

    if (base == 0) {
        return 0;
    }
    value = D_00492458[side] + base;
    if (value < 0) {
        value = 0;
    }
    return value;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", func_0036AAD0);

s32 func_0036BE80(void *self, s32 id) {
    return D_00421630[tileIndex(id)].solid;
}

s32 func_0036BEC0(void *self, s32 id) {
    return D_00421630[tileIndex(id)].bit1;
}

s32 func_0036BF10(void *self, s32 id) {
    return D_00421630[tileIndex(id)].bit2;
}

s32 func_0036BF60(void *self, s32 id) {
    return D_00421630[tileIndex(id)].bit3;
}

s32 func_0036BFB0(void *self, s32 id) {
    return D_00421630[tileIndex(id)].bit4;
}

s32 func_0036C000(void *self, s32 id) {
    return D_00421630[tileIndex(id)].kind;
}

s32 func_0036C050(void *self, s32 index) {
    return D_00421630[tileIndex(D_005033A0->cells[index].id)].kind;
}

s32 func_0036C0B0(void *self, s32 x, s32 y) {
    return D_00421630[tileIndex(D_005033A0->cells[x + y * D_005033A0->sizes[D_005033A0->size]->w].id)].kind;
}

s32 func_0036C130(void *self, s32 id) {
    return D_00421630[tileIndex(id)].sub;
}

s32 func_0036C180(void *self, s32 id) {
    return D_00421630[tileIndex(id)].unk02;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", func_0036C1C0);

#ifdef NON_MATCHING
void func_0036C6F0(void) {
    s32 i;

    for (i = 0; i < 6; i++) {
        UnkCamAnim *anim = &D_005033B0[i];

        memset(anim, 0, sizeof(UnkCamAnim));
        memset(anim->clips, 0xFF, sizeof(anim->clips));
        anim->index = -1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", func_0036C6F0);
#endif

#ifdef NON_MATCHING
s32 func_0036C770(s32 index, s32 clipIndex, s32 set, s32 unused) {
    UnkStageClip *clip = &D_004869B0->clips[clipIndex];
    u32 flags;
    s32 ready;

    if (index < 0 || index >= 16) {
        return 0;
    }
    flags = clip->flags;
    if (!(flags & 1)) {
        return 0;
    }
    ready = (flags & 2) != 0;
    if (ready) {
        ready = (flags & 0x20) == 0;
    }
    if (!(u8)ready) {
        return 0;
    }
    if (set < 0 || set >= ((UnkClipAnim *)clip->unk00)->list->count) {
        return 0;
    }
    {
        s64 *slot = &D_005033B0[D_004877F0->current].clips[index];
        s64 old = *slot;

        if (old != -1LL) {
            func_00332E20(&D_004869B0->clips[(s32)(old & 0xFFFFFFFFLL)], 0);
            *slot = -1LL;
        }
        *slot = (u32)clipIndex | (((s64)set & 0xFFFFFFFFLL) << 32);
    }
    clip->wait++;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", func_0036C770);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", func_0036C930);

#ifdef NON_MATCHING
s32 func_0036CD80(s32 index) {
    UnkCamAnim *anim = &D_005033B0[D_004877F0->current];
    s32 i;
    s32 last;

    if (index >= 0) {
        i = index;
    } else {
        i = 0;
    }
    last = 15;
    if (index >= 0) {
        last = index;
    }
    if (index >= 16) {
        return 0;
    }
    for (; i <= last; i++) {
        s32 clip = (s32)(anim->clips[i] & 0xFFFFFFFFLL);

        if (clip != -1) {
            func_00332E20(&D_004869B0->clips[clip], 0);
            anim->clips[i] = -1LL;
            if (i == anim->index) {
                func_0036DCC0(0, 0);
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", func_0036CD80);
#endif

#ifdef NON_MATCHING
s32 func_0036CED0(void) {
    UnkCamAnim *anim = &D_005033B0[D_004877F0->current];

    if (anim->flags & 8) {
        return 0;
    }
    if (anim->speed >= 0) {
        if (anim->pos >= anim->end) {
            return 1;
        }
    } else {
        if (anim->pos <= anim->start) {
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", func_0036CED0);
#endif

void func_0036CF60(u32 value, s32 mode) {
    UnkCamAnim *anim = &D_005033B0[D_004877F0->current];

    if (mode < 0) {
        anim->flags = value;
    } else if (mode > 0) {
        anim->flags |= value;
    } else {
        anim->flags &= ~value;
    }
}

#ifdef NON_MATCHING
void func_0036CFD0(f32 seconds) {
    s64 frames = (s32)seconds;
    UnkCamAnim *anim = &D_005033B0[D_004877F0->current];
    s64 end = frames * 1000000000LL / 60;

    if (anim->index < 0 || anim->index >= 16) {
        return;
    }
    if ((s32)(anim->clips[anim->index] & 0xFFFFFFFFLL) == -1) {
        return;
    }
    if (end < 0 || anim->length < end) {
        anim->end = anim->length;
    } else {
        anim->end = end;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", func_0036CFD0);
#endif

void func_0036D0E0(void) {
}

INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", func_0036D0F0);

#ifdef NON_MATCHING
void func_0036D560(UnkCamNode *node) {
    UnkCamAnim *anim;
    s64 limit;
    u32 flags;

    if (func_002B4B50(D_004877F0, node) < 0 || func_002B4B50(D_004877F0, node) >= 6) {
        anim = NULL;
    } else {
        anim = &D_005033B0[func_002B4B50(D_004877F0, node)];
    }
    if (!(anim->flags & 4)) {
        anim->pos += D_004933A8 * anim->speed / 1000;
    }
    if (anim->speed > 0) {
        limit = anim->end >= anim->length ? anim->length : anim->end;
        if (anim->pos >= limit) {
            if (anim->flags & 1) {
                anim->pos = anim->start + (anim->pos - limit);
            } else {
                anim->pos = limit;
            }
        }
    } else if (anim->speed < 0) {
        limit = anim->start;
        if (limit >= anim->pos) {
            if (anim->flags & 1) {
                anim->pos = anim->end + (anim->pos - limit);
            } else {
                anim->pos = limit;
            }
        }
    }
    flags = anim->flags;
    if ((flags & 8) && !(flags & 1) && anim->pos == limit) {
        if (anim->index < 15 && (s32)(anim->clips[anim->index + 1] & 0xFFFFFFFFLL) != -1) {
            func_0036D8E0(anim->index + 1);
            anim->flags |= 8;
        } else {
            anim->flags &= 8;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", func_0036D560);
#endif

#ifdef NON_MATCHING
s32 func_0036D760(s32 index, s64 speed, u32 flags) {
    UnkCamAnim *anim = &D_005033B0[D_004877F0->current];
    u64 packed = anim->clips[index];
    s32 clip = (s32)(packed & 0xFFFFFFFFLL);
    igObject *meta;
    s32 object;

    if (clip == -1) {
        return 0;
    }
    meta = _Meta__11igTransform;
    object = func_00317890(func_00213E80(((UnkClipAnim *)D_004869B0->clips[clip].unk00)->list->anims[(s32)((packed >> 32) & 0xFFFFFFFFLL)]), meta);
    anim->flags = flags;
    anim->index = index;
    anim->length = func_003132A0(object, 0);
    if (speed < 0) {
        anim->pos = anim->length;
    } else {
        anim->pos = 0;
    }
    anim->start = 0;
    anim->end = anim->length;
    anim->speed = speed;
    memset(anim->unkB0, 0, sizeof(anim->unkB0));
    memset(anim->unkC0, 0, sizeof(anim->unkC0));
    D_004877F8->handler = func_0036DA40;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", func_0036D760);
#endif

#ifdef NON_MATCHING
s32 func_0036D8E0(s32 index) {
    UnkCamAnim *anim = &D_005033B0[D_004877F0->current];
    u64 packed = anim->clips[index];
    s32 clip = (s32)(packed & 0xFFFFFFFFLL);
    igObject *meta;
    s32 object;

    if (clip == -1) {
        return 0;
    }
    meta = _Meta__11igTransform;
    object = func_00317890(func_00213E80(((UnkClipAnim *)D_004869B0->clips[clip].unk00)->list->anims[(s32)((packed >> 32) & 0xFFFFFFFFLL)]), meta);
    anim->flags = 0;
    anim->index = index;
    anim->length = func_003132A0(object, 0);
    anim->pos = 0;
    anim->start = 0;
    anim->end = anim->length;
    anim->speed = 1000;
    memset(anim->unkB0, 0, sizeof(anim->unkB0));
    memset(anim->unkC0, 0, sizeof(anim->unkC0));
    D_004877F8->handler = func_0036DA40;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", func_0036D8E0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", func_0036DA40);

