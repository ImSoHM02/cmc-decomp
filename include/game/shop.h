#ifndef GAME_SHOP_H
#define GAME_SHOP_H

#include "common.h"

/* A flag byte with a four-bit field from bit 1 (D_004934ED; script_op_list_sort_key sends it). */
typedef struct UnkBoardMode {
    /* 0x0 */ u8 bit0 : 1;
    /* 0x0 */ u8 value : 4;
} UnkBoardMode;

/* The shop and menu state at D_004934D0, one object: the list position, its count, a
 * 64-bit amount and a row of small values. It is the tail of g_actor_set (ScriptMarks below);
 * most code reaches it as g_actor_set.menu. */
typedef struct MenuState {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ u16 index;
    /* 0x04 */ u16 unk04;
    /* 0x06 */ union {
        u16 count;
        u8 countByte; /* script_op_menu_box_width's read */
    };
    /* 0x08 */ s64 amount;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u16 unk12;
    /* 0x14 */ char pad14;
    /* 0x15 */ u8 values[6];
    /* 0x1B */ char pad1B[2];
    /* 0x1D */ UnkBoardMode sortKey; /* D_004934ED: the list sort key */
    /* 0x1E */ char pad1E;
    /* 0x1F */ u8 unk1F;
    /* 0x20 */ u8 unk20;
} MenuState;

/* The shop's counts (0x22 bytes, made by game_385700 at g_part_counts): eight byte counts and eight
 * u16 counts, one per kind, then the totals. */
typedef struct PartCounts {
    /* 0x00 */ u8 slotted[8];
    /* 0x08 */ u16 free[8];
    /* 0x18 */ u8 slottedTotal;
    /* 0x19 */ char pad19;
    /* 0x1A */ u16 freeTotal;
    /* 0x1C */ u16 markedCount;
    /* 0x1E */ u16 unk1E;
    /* 0x20 */ u16 unk20;
} PartCounts;

/* The flag byte of a shop entry: script_op_shop_toggle_sell keeps its address for the tests and stores. */
typedef struct UnkShopFlags {
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
} UnkShopFlags;

/* An entry of the 0x578 at g_part_marks, one per card part. */
typedef struct PartMark {
    /* 0x0 */ char pad0[2];
    /* 0x2 */ UnkShopFlags flags;
    /* 0x3 */ char pad3[3];
} PartMark;

extern PartCounts *g_part_counts;
extern u16 *g_part_list;
extern PartMark *g_part_marks;

/* A set of actors, one bit each (the bits above 31 stay clear), followed by the menu state
 * D_004934D0 at +8: script_op_actor_set_next reaches the counter through this object, so its store may
 * alias the mask and the game reloads the mask every pass. Event scripts set
 * and test the bits (docs/game-engine.md, "Event scripts"). */
typedef struct ScriptMarks {
    /* 0x00 */ s64 mask;
    /* 0x08 */ MenuState menu;
} ScriptMarks;

extern ScriptMarks g_actor_set;

/* The list the menus and scripts walk (g_menu_list): actor slots, card list rows or battle items,
 * one byte each, followed by g_actor_set, whose menu state is the list's cursor (index) and length
 * (count). One object: code reaches the menu values from g_menu_list + 0x135, and g_actor_set sits
 * 0x118 bytes in. */
typedef struct MenuList {
    /* 0x000 */ u8 entries[0x118];
    /* 0x118 */ ScriptMarks marks;
} MenuList;

extern MenuList g_menu_list;

/* The same object as g_actor_set.menu. game_2D2310 still names it: moving that unit's users moves
 * the registers of its guarded script_op_actor_clone (98.16% -> 97.97%). */
extern MenuState D_004934D0;

extern UnkBoardMode D_004934ED;

#endif
