#include "common.h"

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

/* The object at D_00470B30 and the chain to a drawable with a virtual setter at 0x5C. */
typedef struct UnkColorResult {
    s32 value;
} UnkColorResult;

class UnkDrawable {
public:
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual UnkColorResult unk5C(u32 color);
};

typedef struct UnkDrawableList {
    /* 0x00 */ char pad00[0x10];
    /* 0x10 */ UnkDrawable **data;
} UnkDrawableList;

typedef struct UnkScene {
    /* 0x00 */ char pad00[8];
    /* 0x08 */ UnkDrawableList *list;
} UnkScene;

typedef struct UnkObj2AF8A0 {
    /* 0x0000 */ char pad0000[0x7618];
    /* 0x7618 */ u8 unk7618;
} UnkObj2AF8A0;

typedef struct UnkIdEntry {
    /* 0x00 */ char pad00[0xF4];
    /* 0xF4 */ u16 id;
} UnkIdEntry;

typedef struct UnkIdTable {
    /* 0x0000 */ char pad0000[0x6E00];
    /* 0x6E00 */ UnkIdEntry *entries[256];
} UnkIdTable;

extern "C" {

extern UnkScene *D_00470B30;
extern UnkIdTable *D_004869B0;

u16 func_002AF930(void);
s32 func_00318890(u16 flag);
s32 func_002AF8A0(UnkObj2AF8A0 *obj);
u8 *func_002AFC00(u8 *obj);

}

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002AF500);

/* Sets the color of the scene's first drawable from game flag 0x454. */
s32 func_002AF8A0(UnkObj2AF8A0 *obj) {
    if (obj->unk7618) {
        if (func_00318890(0x454)) {
            D_00470B30->list->data[0]->unk5C(0xCB7355);
        } else {
            D_00470B30->list->data[0]->unk5C(0x3F940A);
        }
    }
    return 0;
}

/* Misses on the loop induction variable and short-loop padding (docs/hard-functions.md). */
#ifdef NON_MATCHING
/* Returns the first id in 0xE000..0xEFFF that no entry uses, or 0xFFFF. */
u16 func_002AF930(void) {
    s32 id;
    s32 i;

    for (id = 0xE000; id < 0xF000; id++) {
        for (i = 0; i < 256; i++) {
            UnkIdEntry *entry = D_004869B0->entries[i];

            if (entry != NULL && entry->id == id) {
                break;
            }
        }
        if (i == 256) {
            return id;
        }
    }
    return 0xFFFF;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002AF930);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002AF9B0);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002AFAA0);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002AFB60);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002AFB80);

u8 *func_002AFC00(u8 *obj) {
    *obj = 0;
    return obj;
}
