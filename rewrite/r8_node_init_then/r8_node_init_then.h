#ifndef R8_NODE_INIT_THEN_H
#define R8_NODE_INIT_THEN_H

#include "../include/gt_types.h"

typedef struct R8Pair8 { u32 first; u32 second; } R8Pair8;
typedef struct R8Node16 { u32 word0; u32 word1; u32 word2; u32 word3; } R8Node16;
_Static_assert(sizeof(R8Pair8) == 8, "R8Pair8 size");
_Static_assert(sizeof(R8Node16) == 16, "R8Node16 size");

u32 r8_nit_full_003e88cc(R8Node16 *self, u32 value, const R8Pair8 *pair);
extern u32 r8_ext_003e88a8(R8Node16 *self);
u32 r8_nit_full_003e8904(R8Node16 *self, u32 value, const R8Pair8 *pair);
extern u32 r8_ext_003e88e8(R8Node16 *self);
u32 r8_nit_full_003eaa60(R8Node16 *self, u32 value, const R8Pair8 *pair);
extern u32 r8_ext_003eaa3c(R8Node16 *self);
u32 r8_nit_full_003ebd08(R8Node16 *self, u32 value, const R8Pair8 *pair);
extern u32 r8_ext_003ebcdc(R8Node16 *self);
u32 r8_nit_full_003ec984(R8Node16 *self, u32 value, const R8Pair8 *pair);
extern u32 r8_ext_003ec960(R8Node16 *self);
u32 r8_nit_full_003eca6c(R8Node16 *self, u32 value, const R8Pair8 *pair);
extern u32 r8_ext_003eca48(R8Node16 *self);
u32 r8_nit_full_003ecbd4(R8Node16 *self, u32 value, const R8Pair8 *pair);
extern u32 r8_ext_003ecbb0(R8Node16 *self);
u32 r8_nit_full_003ef358(R8Node16 *self, u32 value, const R8Pair8 *pair);
extern u32 r8_ext_003ef334(R8Node16 *self);
u32 r8_nit_full_003ef490(R8Node16 *self, u32 value, const R8Pair8 *pair);
extern u32 r8_ext_003ef46c(R8Node16 *self);
u32 r8_nit_full_003f00c0(R8Node16 *self, u32 value, const R8Pair8 *pair);
extern u32 r8_ext_003f009c(R8Node16 *self);
u32 r8_nit_full_003f06ac(R8Node16 *self, u32 value, const R8Pair8 *pair);
extern u32 r8_ext_003f0688(R8Node16 *self);
u32 r8_nit_full_003f06e4(R8Node16 *self, u32 value, const R8Pair8 *pair);
extern u32 r8_ext_003f06c8(R8Node16 *self);
u32 r8_nit_full_003f9208(R8Node16 *self, u32 value, const R8Pair8 *pair);
extern u32 r8_ext_003f91e4(R8Node16 *self);
u32 r8_nit_full_003f9f00(R8Node16 *self, u32 value, const R8Pair8 *pair);
extern u32 r8_ext_003f9edc(R8Node16 *self);
u32 r8_nit_full_003fa5c8(R8Node16 *self, u32 value, const R8Pair8 *pair);
extern u32 r8_ext_003fa5a4(R8Node16 *self);
u32 r8_nit_full_003fa6e0(R8Node16 *self, u32 value, const R8Pair8 *pair);
extern u32 r8_ext_003fa6bc(R8Node16 *self);
u32 r8_nit_full_003fbde4(R8Node16 *self, u32 value, const R8Pair8 *pair);
extern u32 r8_ext_003fbdc0(R8Node16 *self);
u32 r8_nit_full_003fddc0(R8Node16 *self, u32 value, const R8Pair8 *pair);
extern u32 r8_ext_003fdd9c(R8Node16 *self);
u32 r8_nit_full_004004a0(R8Node16 *self, u32 value, const R8Pair8 *pair);
extern u32 r8_ext_00400484(R8Node16 *self);
u32 r8_nit_full_004005a0(R8Node16 *self, u32 value, const R8Pair8 *pair);
extern u32 r8_ext_0040057c(R8Node16 *self);
u32 r8_nit_full_00406ac4(R8Node16 *self, u32 value, const R8Pair8 *pair);
extern u32 r8_ext_00406aa0(R8Node16 *self);
u32 r8_nit_full_00407584(R8Node16 *self, u32 value, const R8Pair8 *pair);
extern u32 r8_ext_00407560(R8Node16 *self);
u32 r8_nit_full_00408330(R8Node16 *self, u32 value, const R8Pair8 *pair);
extern u32 r8_ext_0040830c(R8Node16 *self);
u32 r8_nit_full_00408368(R8Node16 *self, u32 value, const R8Pair8 *pair);
extern u32 r8_ext_0040834c(R8Node16 *self);
u32 r8_nit_full_0040acd0(R8Node16 *self, u32 value, const R8Pair8 *pair);
extern u32 r8_ext_0040acac(R8Node16 *self);
u32 r8_nit_full_0040ae7c(R8Node16 *self, u32 value, const R8Pair8 *pair);
extern u32 r8_ext_0040ae58(R8Node16 *self);
u32 r8_nit_full_0040af64(R8Node16 *self, u32 value, const R8Pair8 *pair);
extern u32 r8_ext_0040af40(R8Node16 *self);
u32 r8_nit_full_0040b5e0(R8Node16 *self, u32 value, const R8Pair8 *pair);
extern u32 r8_ext_0040b5bc(R8Node16 *self);
u32 r8_nit_full_0040c998(R8Node16 *self, u32 value, const R8Pair8 *pair);
extern u32 r8_ext_0040c974(R8Node16 *self);
u32 r8_nit_full_0040c9d0(R8Node16 *self, u32 value, const R8Pair8 *pair);
extern u32 r8_ext_0040c9b4(R8Node16 *self);
u32 r8_nit_full_00410850(R8Node16 *self, u32 value, const R8Pair8 *pair);
extern u32 r8_ext_0041082c(R8Node16 *self);

#endif
