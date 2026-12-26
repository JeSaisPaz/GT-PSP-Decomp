/*
 * GT PSP EBOOT (EU UCES01245 v2.00) - Range 4 one-line glue wrappers.
 * Constructors/destructors/factories/forwarders and small member helpers emitted as
 * thin typed wrappers over the original callee addresses.  See r4_core.h for the
 * guest-memory helpers (bounded byte loads/stores; no alignment or alias casts).
 */
#ifndef GT_R4_GLUE_H
#define GT_R4_GLUE_H

#include "../r4_core/r4_core.h"

static __inline__ __attribute__((unused)) u32 r4_ld32a(u32 addr)
{
    return r4_ld32((const void *)(uintptr_t)addr);
}

static __inline__ __attribute__((unused)) void r4_st32a(u32 addr, u32 v)
{
    r4_st32((void *)(uintptr_t)addr, v);
}

extern u8 r4_data_004b3440[];
extern u8 r4_data_004c4028[];
extern u8 r4_data_004c4158[];
extern u8 r4_data_004cba50[];
extern u8 r4_data_004cc618[];
extern u8 r4_data_004cc678[];
extern u8 r4_data_004ce0c0[];
extern u8 r4_data_004ce868[];
extern u8 r4_data_004ce908[];
extern u8 r4_data_004cea20[];
extern u8 r4_data_004cebb0[];
extern u8 r4_data_004cf638[];
extern u8 r4_data_004f11c4[];
extern u8 r4_data_004f164c[];
extern u8 r4_data_004f175c[];
extern u8 r4_data_004f18c0[];
extern u8 r4_data_004f18ec[];
extern u8 r4_data_004f19ac[];
extern u8 r4_data_004f19c8[];
extern u8 r4_data_004f1ab0[];
extern u8 r4_data_004f1bbc[];
extern u8 r4_data_004f1bd8[];
extern u8 r4_data_004f1c44[];
extern u8 r4_data_004f1e44[];
extern u8 r4_data_004f1fd8[];
extern u8 r4_data_004f1ff4[];
extern u8 r4_data_004f2010[];
extern u8 r4_data_004f202c[];
extern u8 r4_data_004f21b0[];
extern u8 r4_data_004f21ec[];
extern u8 r4_data_004f2230[];
extern u8 r4_data_004f2428[];
extern u8 r4_data_004f28b0[];
extern u8 r4_data_004f2ed8[];
extern u8 r4_data_004fb1d4[];
u32 r4_callee_001601c4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00161854(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00161984(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00165178(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00165190(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0018fbf4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001d15e4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001d1b6c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001d1d48(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001d1e8c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001d3be0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001d4380(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001d4a60(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001d4a8c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001d4f3c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001d7308(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001d7fc8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001dd058(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001dd19c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001dedb0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001e0d54(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001e2624(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001e8fa8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001e9128(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001e964c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001ea028(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001ebd70(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001ecc2c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001ecd34(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001ed724(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001f050c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001f1478(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001f1918(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001f1bc8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001f1f6c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001f20f0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001f2ae8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001f2f74(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001f389c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001f3db0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001f477c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001f48a0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001f8524(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001f92c0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001f9ab0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001f9ad0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001fa18c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001fa2d8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001fa788(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001fa8d8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001faae4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001fafdc(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001fb120(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001fb134(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001fb4a0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001fbe38(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001fc3c0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001fd28c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001fd3d0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001fec2c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001ff6e0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001ffa84(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001ffdac(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00201058(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0020198c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00201ab0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00202e50(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002035e4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0020361c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0020415c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0020417c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002053ec(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002079f4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00207b58(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002081ec(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00208648(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00208a58(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00208b9c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00208f8c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00209724(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00209868(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00209f1c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0020b048(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0020bd20(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0020e0a4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0020e534(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002101e8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00210564(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00214eb8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002174c4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00226218(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0024041c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0024dd94(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0024e164(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0024e264(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0024e628(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0024e96c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0024eab0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0024f2a0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00251984(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00251d70(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002521a0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00254a8c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0025526c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0025563c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0025573c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00255b00(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00255c00(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00255fc8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002560c8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00256490(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00256638(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002579ec(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00257ad8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00257b5c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00257b84(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00257c14(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00257c20(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00257c54(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00259228(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0025940c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00259638(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00259718(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00259c48(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0025b380(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0025b800(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0025cce4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0025d5dc(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00260554(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002605ec(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00260898(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00260b44(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00260ca4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00260e60(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00265d68(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0026e5a0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0026e63c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00271a88(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00272aa0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00272ab4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00272abc(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00272f20(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002780d8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0027a88c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0028e12c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002c6da0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002c6fcc(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002c6fd4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002c6fdc(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002c6fe4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002c6fec(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002c6ff4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_003070fc(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0030787c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_003304e0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0033057c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_003815e0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_003e5b60(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_004004bc(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00400f64(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00403064(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0040519c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_004058cc(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_004072d8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00407478(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00408010(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_004087a0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00408820(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0040acfc(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0040aea8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0040b084(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0040baf0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0040cde0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0040ce60(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0040eff8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00410764(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_004109ac(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00414ecc(u32 a0, u32 a1, u32 a2, u32 a3);

/* Typed views for mechanical wrapper upgrades. */
typedef struct R4GlueP10 {
    u8 pad[16];
    GT_PTR32(void) f_10;
} __attribute__((packed)) R4GlueP10;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4GlueP10, f_10) == 16, "R4GlueP10");
#endif

typedef struct R4GlueW14 {
    u8 pad[20];
    u32 f_14;
} __attribute__((packed)) R4GlueW14;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4GlueW14, f_14) == 20, "R4GlueW14");
#endif

typedef struct R4GluePc {
    u8 pad[12];
    GT_PTR32(void) f_c;
} __attribute__((packed)) R4GluePc;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4GluePc, f_c) == 12, "R4GluePc");
#endif

typedef struct R4GlueW8 {
    u8 pad[8];
    u32 f_8;
} __attribute__((packed)) R4GlueW8;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4GlueW8, f_8) == 8, "R4GlueW8");
#endif

typedef struct R4GlueW10 {
    u8 pad[16];
    u32 f_10;
} __attribute__((packed)) R4GlueW10;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4GlueW10, f_10) == 16, "R4GlueW10");
#endif

typedef struct R4GlueP0 {
    GT_PTR32(void) f_0;
} __attribute__((packed)) R4GlueP0;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4GlueP0, f_0) == 0, "R4GlueP0");
#endif

typedef struct R4GlueW0 {
    u32 f_0;
} __attribute__((packed)) R4GlueW0;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4GlueW0, f_0) == 0, "R4GlueW0");
#endif


extern u32 r4_word_004f11c4;
extern u32 r4_word_004f164c;
extern u32 r4_word_004f18c0;
extern u32 r4_word_004f18ec;
extern u32 r4_word_004f19ac;
extern u32 r4_word_004f19c8;
extern u32 r4_word_004f1ab0;
extern u32 r4_word_004f1bbc;
extern u32 r4_word_004f1bd8;
extern u32 r4_word_004f1c44;
extern u32 r4_word_004f1e44;
extern u32 r4_word_004f1fd8;
extern u32 r4_word_004f1ff4;
extern u32 r4_word_004f2010;
extern u32 r4_word_004f202c;
extern u32 r4_word_004f21ec;
extern u32 r4_word_004f2230;
extern u32 r4_word_004f2428;
extern u32 r4_word_004f28b0;
extern u32 r4_word_004fb1d4;

/* Function prototypes. */
u32 r4_base_ctor_then_tail_001d1870(void * self, void * name, u32 a2, u32 a3);
u32 r4_slot_init_001d1b3c(void * a0, u32 a1, u32 a2, u32 a3);
u32 r4_find_check_apply_001d1cdc(void * self, void * slot, u32 a2, u32 a3);
u32 r4_base_ctor_then_tail_001d1e34(void * self, void * name, u32 a2, u32 a3);
void * r4_reset_list_001d3d54(void * a0, void * a1, u32 a2, u32 a3);
void r4_singleton_forward_001d3d98(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_finder_check_apply_001d49e8(void * a0, void * a1, void * a2, void * a3);
u32 r4_call_then_tail_001d4b38(void * self, void * other, u32 a2, u32 a3);
u32 r4_call_then_tail_001d4b78(void * self, void * other, u32 a2, u32 a3);
void * r4_reset_list_001d4ef8(void * a0, void * a1, u32 a2, u32 a3);
void r4_singleton_forward_001d5060(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_base_ctor_then_tail_001d73f4(void * self, void * name, u32 a2, u32 a3);
void * r4_reset_list_001d778c(void * a0, void * a1, u32 a2, u32 a3);
void r4_singleton_forward_001d80ec(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_base_ctor_then_tail_001dd144(void * self, void * name, u32 a2, u32 a3);
void * r4_reset_list_001def24(void * a0, void * a1, u32 a2, u32 a3);
void r4_singleton_forward_001def68(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_wrap_new_001e0c2c(void * self, void * a1p, u32 a2, u32 a3);
u32 r4_slot_init_001e0d24(void * a0, u32 a1, u32 a2, u32 a3);
void * r4_offset_call_001e0d5c(void * self, u32 a1, u32 a2, u32 a3);
void * r4_offset_call_001e0d88(void * self, u32 a1, u32 a2, u32 a3);
void * r4_offset_call_001e0db4(void * self, u32 a1, u32 a2, u32 a3);
u32 r4_finder_check_apply_001e1a44(void * a0, void * a1, void * a2, void * a3);
void * r4_locked_call_returning_self_001e1d98(void * self, u32 a1, u32 a2, u32 a3);
void * r4_reset_list_001e2798(void * a0, void * a1, u32 a2, u32 a3);
void r4_singleton_forward_001e27dc(void * a0, void * a1, u32 a2, u32 a3);
void * r4_member_assign_001e7b00(void * self, void * source, u32 a2, u32 a3);
void * r4_member_assign_001e7c08(void * self, void * source, u32 a2, u32 a3);
void * r4_member_assign_001e7d10(void * self, void * source, u32 a2, u32 a3);
u32 r4_assign_from_holder_001e9128(void * dest, void * source, u32 a2, u32 a3);
u32 r4_call_then_tail_001e9234(void * self, void * other, u32 a2, u32 a3);
u32 r4_construct_then_forward_001e9758(void * self, void * arg, u32 a2, u32 a3);
u32 r4_construct_then_forward_001ea180(void * self, void * arg, u32 a2, u32 a3);
void * r4_reset_list_001eb234(void * a0, void * a1, u32 a2, u32 a3);
void r4_singleton_forward_001ebe94(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_forward_add_001ecb28(void * self, u32 a1, u32 a2, u32 a3);
void r4_store_then_destroy_member_001ecb80(void * self, u32 a1, u32 a2, u32 a3);
u32 r4_slot_init_001ecbfc(void * a0, u32 a1, u32 a2, u32 a3);
u32 r4_call_then_tail_001ece20(void * self, void * arg, u32 a2, u32 a3);
u32 r4_test_then_act_001ece60(void * a0, void * a1, u32 a2, u32 a3);
void * r4_member_assign_001ed060(void * self, void * source, u32 a2, u32 a3);
u32 r4_slot_init_001ed6f4(void * a0, u32 a1, u32 a2, u32 a3);
u32 r4_find_check_apply_001ee3a0(void * self, void * slot, u32 a2, u32 a3);
void * r4_reset_list_001f0680(void * a0, void * a1, u32 a2, u32 a3);
void r4_singleton_forward_001f06c4(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_slot_init_001f1448(void * a0, u32 a1, u32 a2, u32 a3);
u32 r4_assign_from_holder_001f1574(void * dest, void * source, u32 a2, u32 a3);
void * r4_store_vtable_after_call_001f18e8(void * self, u32 a1, u32 a2, u32 a3);
u32 r4_wrap_new2_001f1948(void * self, void * a1p, u32 a2, u32 a3);
u32 r4_slot_init_001f1a9c(void * a0, u32 a1, u32 a2, u32 a3);
u32 r4_call_then_tail_001f1d9c(void * self, void * arg, u32 a2, u32 a3);
void * r4_store_vtable_after_call_001f1f3c(void * self, u32 a1, u32 a2, u32 a3);
u32 r4_wrap_new2_001f1f9c(void * self, void * a1p, u32 a2, u32 a3);
u32 r4_finder_check_apply_001f2a7c(void * a0, void * a1, void * a2, void * a3);
u32 r4_construct_then_forward_001f2bd4(void * self, void * arg, u32 a2, u32 a3);
void * r4_reset_list_001f2f30(void * a0, void * a1, u32 a2, u32 a3);
void r4_singleton_forward_001f3098(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_slot_init_001f386c(void * a0, u32 a1, u32 a2, u32 a3);
u32 r4_test_then_act_001f3d44(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_assign_from_holder_001f3db0(void * dest, void * source, u32 a2, u32 a3);
u32 r4_call_then_tail_001f3e9c(void * self, void * arg, u32 a2, u32 a3);
void * r4_reset_list_001f4a24(void * a0, void * a1, u32 a2, u32 a3);
void r4_singleton_forward_001f4a68(void * a0, void * a1, u32 a2, u32 a3);
void * r4_reset_list_001f4ac8(void * a0, void * a1, u32 a2, u32 a3);
void r4_singleton_forward_001f4b0c(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_construct_then_forward_001f8630(void * self, void * arg, u32 a2, u32 a3);
u32 r4_forward_add_001f8a70(void * self, u32 a1, u32 a2, u32 a3);
void * r4_reset_list_001f9434(void * a0, void * a1, u32 a2, u32 a3);
void r4_singleton_forward_001f9478(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_slot_init_001f9940(void * a0, u32 a1, u32 a2, u32 a3);
u32 r4_call_then_tail_001f9c4c(void * self, void * other, u32 a2, u32 a3);
u32 r4_slot_init_001f9f8c(void * a0, u32 a1, u32 a2, u32 a3);
u32 r4_construct_then_forward_001fa238(void * self, void * arg, u32 a2, u32 a3);
u32 r4_call_then_tail_pair_001fa938(void * self, void * arg, u32 a2, u32 a3);
void * r4_reset_list_001fac58(void * a0, void * a1, u32 a2, u32 a3);
void r4_singleton_forward_001fac9c(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_slot_init_001fae08(void * a0, u32 a1, u32 a2, u32 a3);
u32 r4_construct_then_forward_001fb0c8(void * self, void * arg, u32 a2, u32 a3);
u32 r4_find_check_apply_001fb434(void * self, void * slot, u32 a2, u32 a3);
u32 r4_call_then_tail_001fbc3c(void * self, void * other, u32 a2, u32 a3);
void * r4_reset_list_001fbfac(void * a0, void * a1, u32 a2, u32 a3);
void r4_singleton_forward_001fbff0(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_test_then_act_001fd220(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_construct_then_forward_001fd378(void * self, void * arg, u32 a2, u32 a3);
void * r4_reset_list_001fe808(void * a0, void * a1, u32 a2, u32 a3);
void r4_singleton_forward_001fed50(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_construct_then_forward_001ff7ec(void * self, void * arg, u32 a2, u32 a3);
u32 r4_test_then_act_001ffc14(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_construct_then_forward_001ffe98(void * self, void * arg, u32 a2, u32 a3);
u32 r4_construct_then_forward_00201144(void * self, void * arg, u32 a2, u32 a3);
void * r4_reset_list_00201c34(void * a0, void * a1, u32 a2, u32 a3);
void r4_singleton_forward_00201c78(void * a0, void * a1, u32 a2, u32 a3);
void * r4_reset_list_00201cd8(void * a0, void * a1, u32 a2, u32 a3);
void r4_singleton_forward_00201d1c(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_slot_init_00202e20(void * a0, u32 a1, u32 a2, u32 a3);
void r4_copy_then_tail_00203660(void * self, void * source, u32 a2, u32 a3);
u32 r4_assign_from_holder_0020417c(void * dest, void * source, u32 a2, u32 a3);
u32 r4_call_then_tail_00204268(void * self, void * other, u32 a2, u32 a3);
void r4_copy_then_tail_0020488c(void * self, void * source, u32 a2, u32 a3);
void r4_copy_then_tail_002048e0(void * self, void * source, u32 a2, u32 a3);
void * r4_reset_list_00204f38(void * a0, void * a1, u32 a2, u32 a3);
void r4_singleton_forward_00205510(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_slot_init_002079c4(void * a0, u32 a1, u32 a2, u32 a3);
u32 r4_call_then_tail_00207d2c(void * self, void * other, u32 a2, u32 a3);
u32 r4_test_then_act_00207d6c(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_slot_init_0020806c(void * a0, u32 a1, u32 a2, u32 a3);
u32 r4_construct_then_forward_002082f8(void * self, void * arg, u32 a2, u32 a3);
u32 r4_slot_init_002084c8(void * a0, u32 a1, u32 a2, u32 a3);
u32 r4_construct_then_forward_00208754(void * self, void * arg, u32 a2, u32 a3);
u32 r4_slot_init_00208924(void * a0, u32 a1, u32 a2, u32 a3);
u32 r4_construct_then_forward_00208b44(void * self, void * arg, u32 a2, u32 a3);
u32 r4_find_check_apply_002096b8(void * self, void * slot, u32 a2, u32 a3);
u32 r4_construct_then_forward_00209810(void * self, void * arg, u32 a2, u32 a3);
void * r4_reset_list_0020a090(void * a0, void * a1, u32 a2, u32 a3);
void r4_singleton_forward_0020a0d4(void * a0, void * a1, u32 a2, u32 a3);
void * r4_locked_call_returning_self_0020baa8(void * self, u32 a1, u32 a2, u32 a3);
void * r4_locked_call_returning_self_0020bb00(void * self, u32 a1, u32 a2, u32 a3);
void * r4_locked_call_returning_self_0020bb58(void * self, u32 a1, u32 a2, u32 a3);
void * r4_locked_call_returning_self_0020bbb0(void * self, u32 a1, u32 a2, u32 a3);
u32 r4_find_check_apply_0020bc08(void * self, void * slot, u32 a2, u32 a3);
void * r4_reset_list_0020c194(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_slot_init_0020d718(void * a0, u32 a1, u32 a2, u32 a3);
u32 r4_construct_then_forward_0020e2a0(void * self, void * arg, u32 a2, u32 a3);
u32 r4_slot_init_002101b8(void * a0, u32 a1, u32 a2, u32 a3);
u32 r4_test_then_act_002104f8(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_construct_then_forward_00210738(void * self, void * arg, u32 a2, u32 a3);
u32 r4_wrap_new_00214f14(void * self, void * a1p, u32 a2, u32 a3);
u32 r4_store_then_destroy_member_002150c4(void * self, u32 a1, u32 a2, u32 a3);
u32 r4_delete_object_00215134(void * self, u32 a1, u32 a2, u32 a3);
void * r4_reset_list_00215f24(void * a0, void * a1, u32 a2, u32 a3);
void r4_store_then_destroy_member_00216808(void * self, u32 a1, u32 a2, u32 a3);
u32 r4_slot_init_002172e8(void * a0, u32 a1, u32 a2, u32 a3);
u32 r4_forward_field_00217388(void * self, u32 a1, u32 a2, u32 a3);
u32 r4_forward_field_00217390(void * self, u32 a1, u32 a2, u32 a3);
u32 r4_forward_field_00217398(void * self, u32 a1, u32 a2, u32 a3);
u32 r4_forward_field_002173a0(void * self, u32 a1, u32 a2, u32 a3);
u32 r4_forward_field_002173a8(void * self, u32 a1, u32 a2, u32 a3);
u32 r4_forward_field_002173b0(void * self, u32 a1, u32 a2, u32 a3);
u32 r4_forward_field_002173c4(void * self, u32 a1, u32 a2, u32 a3);
u32 r4_call_then_tail_002175b0(void * self, void * arg, u32 a2, u32 a3);
u32 r4_slot_init_002403ec(void * a0, u32 a1, u32 a2, u32 a3);
u32 r4_probe_then_act_00240734(void * self, void * arg, u32 a2, u32 a3);
u32 r4_reset_global_then_tail_0024de40(void * slot, void * object, u32 a2, u32 a3);
u32 r4_reset_global_then_tail_0024de80(void * slot, void * object, u32 a2, u32 a3);
u32 r4_holder_cast_0024e264(void * out, void * source, u32 a2, u32 a3);
u32 r4_reset_global_then_tail_0024e310(void * slot, void * object, u32 a2, u32 a3);
u32 r4_call_then_tail_0024e350(void * self, void * other, u32 a2, u32 a3);
void * r4_store_vtable_after_call_0024e690(void * self, u32 a1, u32 a2, u32 a3);
u32 r4_probe_then_act_0024e900(void * self, void * arg, u32 a2, u32 a3);
u32 r4_reset_global_then_tail_0024ea58(void * slot, void * object, u32 a2, u32 a3);
u32 r4_reset_global_then_tail_0024f38c(void * slot, void * object, u32 a2, u32 a3);
u32 r4_call_then_tail_pair_00251a30(void * self, void * arg, u32 a2, u32 a3);
void * r4_store_vtable_after_call_00251d40(void * self, u32 a1, u32 a2, u32 a3);
u32 r4_wrap_new_00251e14(void * self, void * a1p, u32 a2, u32 a3);
u32 r4_finder_check_apply_00252abc(void * a0, void * a1, void * a2, void * a3);
u32 r4_call_then_tail_00254b78(void * self, void * other, u32 a2, u32 a3);
u32 r4_call_then_tail_00255318(void * self, void * other, u32 a2, u32 a3);
u32 r4_holder_cast_0025573c(void * out, void * source, u32 a2, u32 a3);
u32 r4_const_call_then_tail_002557e8(void * self, void * arg, u32 a2, u32 a3);
u32 r4_holder_cast_00255c00(void * out, void * source, u32 a2, u32 a3);
u32 r4_const_call_then_tail_00255cac(void * self, void * arg, u32 a2, u32 a3);
u32 r4_holder_cast_002560c8(void * out, void * source, u32 a2, u32 a3);
u32 r4_call_then_tail_pair_00256174(void * self, void * arg, u32 a2, u32 a3);
u32 r4_probe_then_act_002565ac(void * self, void * arg, u32 a2, u32 a3);
u32 r4_call_then_tail_00256724(void * self, void * arg, u32 a2, u32 a3);
u32 r4_const_call_then_tail_00259314(void * self, void * arg, u32 a2, u32 a3);
u32 r4_const_call_then_tail_00259dcc(void * self, void * arg, u32 a2, u32 a3);
u32 r4_find_check_apply_00259e0c(void * self, void * slot, u32 a2, u32 a3);
u32 r4_call_then_tail_pair_0025b980(void * self, void * arg, u32 a2, u32 a3);
u32 r4_finder_check_apply_0025b9c0(void * a0, void * a1, void * a2, void * a3);
u32 r4_slot_init_0025cbbc(void * a0, u32 a1, u32 a2, u32 a3);
u32 r4_const_call_then_tail_0025cdd0(void * self, void * arg, u32 a2, u32 a3);
u32 r4_probe_then_act_0025daa0(void * self, void * arg, u32 a2, u32 a3);
void * r4_reset_member_00260554(void * self, u32 a1, u32 a2, u32 a3);
u32 r4_make_object_00260624(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_delete_object_002606a0(void * self, u32 a1, u32 a2, u32 a3);
u32 r4_make_object_002608d0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_delete_object_0026094c(void * self, u32 a1, u32 a2, u32 a3);
u32 r4_make_object_00260b7c(u32 a0, u32 a1, u32 a2, u32 a3);
void * r4_reset_member_00260bf8(void * self, u32 a1, u32 a2, u32 a3);
u32 r4_make_object_00260cc8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_make_object_00260e8c(u32 a0, u32 a1, u32 a2, u32 a3);
void * r4_reset_member_00260f10(void * self, u32 a1, u32 a2, u32 a3);

#endif
