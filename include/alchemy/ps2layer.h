/* The PS2 layer's functions that the Alchemy units call (0x23DC20-0x262280, written by hand).
   One declaration per function; the layer's own units include this. */
#ifndef ALCHEMY_PS2LAYER_H
#define ALCHEMY_PS2LAYER_H

#include "common.h"

struct igVec4f;
struct Ps2ListNode;

/* The block's GS TEX0 register (Sony's sceGsTex0 layout). */
struct Ps2Tex0 {
    u64 TBP0 : 14;
    u64 TBW : 6;
    u64 PSM : 6;
    u64 TW : 4;
    u64 TH : 4;
    u64 TCC : 1;
    u64 TFX : 2;
    u64 CBP : 14;
    u64 CPSM : 4;
    u64 CSM : 1;
    u64 CSA : 5;
    u64 CLD : 3;
};
struct Ps2VramBlock {
    s64 _00;
    s64 _08;
    Ps2Tex0 _tex0;
    Ps2VramBlock* _18;
    int _1C;
    Ps2VramBlock* _next;
    Ps2VramBlock* _24;
    int _28;
    Ps2ListNode* _2C;
    int _30;
    int _34;
    int _38;
    unsigned short _width;
    unsigned short _3E;
    unsigned short _40;
    unsigned short _psm;
    unsigned short _44;
    volatile signed char _state : 7;
    signed char _flag : 1;
    signed char _count;
    signed char _48;
    signed char _49;
};

/* The EE kernel's semaphore parameter block (CreateSema, iReferSemaStatus). */
struct Ps2SemaParam {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned int attr;
    unsigned int option;
};

/* The EE kernel's thread parameter block (CreateThread). */
struct Ps2ThreadParam {
    int status;
    void* entry;
    void* stack;
    int stackSize;
    void* gpReg;
    int initPriority;
    int currentPriority;
    unsigned int attr;
    unsigned int option;
    int waitType;
    int waitId;
    int wakeupCount;
};

/* Set while the GS is being reset (241750 saves, sets and restores it); the watchdog thread
   (261EF0) polls it, so it is volatile. */
extern volatile int D_003FCC40;
/* The draw-completion semaphore id: 25BE10's interrupt handler signals it, 251940 waits on it
   and reads it again after storing it in D_0047A550. */
extern volatile int D_0047D550;
/* The completed draw count (from p2readGSPrivRegister in the interrupt handler); 251940 waits
   until it reaches its target, an unsigned compare. */
extern unsigned int D_0047D590;
/* CLUT upload kinds by mode, and the size argument ig_psx2_visual_context_bind_clut passes with them (hand). */
extern int D_003F31A0[];
extern int D_003F31AC;

extern "C" {
/* Sets the device fog mode and range: mode 0 (linear) scales 255 down from fogNear to fogFar,
   modes 1 and 2 use density. Every caller (igPsx2VisualContext's fog setters) passes
   1.0f, 0.0f, 0.0f in a, b and c, which the body does not read. */
void ig_ps2_fog_set_mode(int mode, float fogNear, float fogFar, float density, float a, float b, float c);
/* Stores a 64-bit GS register value in the current context (0x120) and marks it dirty. */
void ig_ps2_gs_set_dimx(s64 value);
/* Registers a named wait condition in a 10-slot table (D_0047A870); the callback gets the
   64-bit count it waits for and returns nonzero once it is reached. */
void ig_ps2_predicate_register(int (*condition)(s64), const char* name);
s64 func_00246520();
void ig_ps2_packet_wait_sequence(int a, s64 sequence);
/* Flushes packet buffer n (0 VIF0, 1 VIF1, 2 GIF) and moves on to the ring's next buffer (241750). */
void ig_ps2_packet_flush(int a);
/* Links a new render list node after D_0047A538 with a fresh 0x8000-byte packet buffer and ends
   the previous buffer with a DMA tag to it (241750). */
void func_00244560();
int func_002466C0(int channel, s64 sequence);
/* Sets the blend source for the VU0 matrix-blend routines (func_0023F780..0023FC10):
   positions or normals, the blend matrices, the per-vertex weights and matrix indices, and
   the weights per vertex. */
void func_0023F750(void* source, void* matrices, float* weights, unsigned char* indices, int weightCount);
/* Runs the blend routine for the weights per vertex (1-4; others take the unweighted path)
   over count vertices into dest and returns count; 4 also adds count to a 64-bit total.
   The callers pass the matrix count in a3, which the body does not read. */
int func_0023FCC0(int count, int weightCount, void* dest, int matrixCount);
/* Sets the blend matrix palette (data, count of matrices) for the next upload (hand). */
void func_0023FE00(void* data, int count);
void ig_ps2_gs_signal_wait(unsigned int target);
/* Asm (0x24D4D0). Sends count GS registers of the current context, given by their ids
   (one 32-bit word each: the value comes from the context's 64-bit table, the address
   byte from D_0047C4F0), in GIF packets of up to 16. */
void func_0024D4D0(int count, const int* regs);
/* Sets texture unit unit's coordinate pointer for the next draw (D_0047A960[unit]);
   func_001C7050 passes each pass's coordinates. */ /* hand */
void func_00246FF0(int unit, void* texCoords);
/* Sets the draw arrays for the next draw: positions, normals, colours and unit 0's
   texture coordinates (func_001B6630). */ /* hand */
void func_00247010(void* positions, void* normals, void* colors, void* texCoords);
/* Reads the EE timer 0 count with its overflow count in the high half (hand). */
void ig_ps2_timer_get_ticks(unsigned int* out);
/* Stores the EE timer 0 count (with its overflow count) in nanoseconds; `long` is 64 bits
   under this compiler (igPsx2LongTimer::getCurrentTime reads the result with ld). */
void ig_ps2_timer_get_nanoseconds(long* out);
/* Turns the colour scaler on or off; when on, queues a GIF packet with the colour (hand). */
int func_0023F310(int on, const igVec4f* color);
/* Light slot index takes the light record (flag 8 at 0x7C marks it dirty) (hand). */
void ig_ps2_light_set(int index, void* light);
/* Copies the 16-byte ambient colour (hand). */
void func_0024E740(const igVec4f* color);
/* Slot index takes the record (flag 2 at 0x44 marks it dirty) (hand). */
void func_0024E780(int index, void* record);
/* Asm (0x258E80). The callers pass a small id and the address of a state word or
   list. */
void ig_ps2_pool_grow(int id, void* arg);
void func_002614B0(int value);
/* GS memory blocks (0x48-byte records from the free list D_0047D6B8, 25BE10): the texture
   and frame-buffer areas. p2LoadTexture takes one and records the size and format;
   ig_ps2_vram_block_free frees it and merges its area back into the free list. */
Ps2VramBlock* p2LoadTexture(int mode, int w, int h, int z, int kind);
/* Stores clut as the block's CLUT block (word 0x24) (hand). */ /* hand */
void func_00260390(Ps2VramBlock* block, Ps2VramBlock* clut);
/* Ends a render list: the handle is igPsx2VertexStream's int field (the 241750 node it
   casts back); waits for it, then frees the node chain. */ /* hand */
void func_00244D00(int handle);
void ig_ps2_vram_block_free(Ps2VramBlock* block);
/* Returns the block's 64-bit word 0x00: the draw sequence that last used it, which
   igPsx2VisualContext waits for (ig_ps2_packet_wait_sequence(2, ...)) before freeing it. */
s64 func_0025EEE0(Ps2VramBlock* block);
/* Called by 1911B0 on a type-3 texture entry's blocks (hand). */
void func_00260450(Ps2VramBlock* block);
/* GS memory list nodes (23DC20): word 0xC holds the block (hand). */
Ps2VramBlock* ig_ps2_clut_get_block(Ps2ListNode* node);
void ig_ps2_clut_free(Ps2ListNode* node);
/* Resets the GS frame setup; igPsx2VisualContext::vfuncB8 calls it when leaving a kind-2
   render buffer. */
void func_0025EDC0();
/* Sets a block up as the render target; vfuncB8 passes a kind-2 buffer's words 0x28/0x2C. */
void func_0025EA10(Ps2VramBlock* block, int depthBlock);
/* Takes a GS memory list node of a kind for data (1911B0's CLUT upload). */
Ps2ListNode* ig_ps2_clut_create(int kind, int format, int mode, void* data);
/* Called on a CLUT block before ig_psx2_visual_context_bind_clut refills it (hand). */
void func_002603A0(Ps2VramBlock* block);
/* Binds the block for drawing; ig_psx2_visual_context_bind_clut tests the result for nonzero (hand). */
int func_0025F770(Ps2VramBlock** block, int unit, int texPageOff);
/* Called in this order at the end of igPsx2VisualContext::vfunc2AC's frame (hand). */ /* hand */
void ig_ps2_flip_request();
void ig_ps2_frame_end();

/* The EE kernel's semaphore and thread calls the layer and the Alchemy core make. */
int CreateSema(Ps2SemaParam* param);
int DeleteSema(int sema);
int SignalSema(int sema);
int iSignalSema(int sema);
int WaitSema(int sema);
int iReferSemaStatus(int sema, Ps2SemaParam* info);
int CreateThread(Ps2ThreadParam* param);
int StartThread(int id, void* arg);
/* The EE kernel's interrupt disable and enable. */
int DIntr(void);
int EIntr(void);
}

#endif
