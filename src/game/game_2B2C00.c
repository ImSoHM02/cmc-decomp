#include "common.h"
#include <string.h>

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

extern "C" {

/* Byte size of each value type read by func_002B4DA0. */
extern u8 D_00440CD8[];

void func_002B4DA0(s32 *dst, void *src, s32 type);

}

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B2C00);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B2C70);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B2C90);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B2CB0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B2D90);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B2DC0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B2DF0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B2F40);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B3000);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B3030);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B3060);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B30C0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B3100);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B31D0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B3540);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B3650);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B3760);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B3840);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B38F0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B3AD0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B3B80);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B3E70);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B3F50);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B41A0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B4710);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B4890);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B4920);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B4960);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B49A0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B4A40);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B4AB0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B4AE0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B4B50);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B4B90);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B4C10);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B4C20);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B4C50);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B4CC0);

/* Matches, but its jump table is in the data the image keeps as assembly
 * (jtbl_00440CF0); it links from C once this unit's .rodata is split. */
#ifdef NON_MATCHING
/* Reads a value of type `type` into a 32-bit slot; types without a case are copied whole,
 * with their size from D_00440CD8. */
void func_002B4DA0(s32 *dst, void *src, s32 type) {
    switch (type) {
    case 0:
        *dst = *(s8 *)src;
        break;
    case 1:
        *dst = *(u8 *)src;
        break;
    case 3:
        *dst = *(s16 *)src;
        break;
    case 4:
        *dst = *(u16 *)src;
        break;
    case 2:
    case 5:
    case 6:
    case 7:
    case 8:
        *dst = *(s32 *)src;
        break;
    default:
        memcpy(dst, src, D_00440CD8[type]);
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B4DA0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B4E30);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B52D0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B5E80);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B5EE0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B5F50);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B6000);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B6100);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B61D0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B62B0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B6340);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B6360);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B63C0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B6480);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B6520);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B6590);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B6B30);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B6C80);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B70F0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B7480);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B74C0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B7580);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B75F0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B76A0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B76D0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B7700);
