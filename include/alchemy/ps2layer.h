/* The PS2 layer's functions that the Alchemy units call (0x23DC20-0x262280, written by hand:
   sig25). One declaration per function; the layer's own units include this. */
#ifndef ALCHEMY_PS2LAYER_H
#define ALCHEMY_PS2LAYER_H

#include "common.h"

extern "C" {
/* Sets the device fog mode and range: mode 0 (linear) scales 255 down from fogNear to fogFar,
   modes 1 and 2 use density. Every caller (igPsx2VisualContext's fog setters) passes
   1.0f, 0.0f, 0.0f in a, b and c, which the body does not read (sig25). */
void func_0023F1C0(int mode, float fogNear, float fogFar, float density, float a, float b, float c);
/* Stores a 64-bit GS register value in the current context (0x120) and marks it dirty. */
void func_0023F270(s64 value);
s64 func_00246520();
void func_00246550(int a, s64 sequence);
int func_002466C0(int channel, s64 sequence);
}

#endif
