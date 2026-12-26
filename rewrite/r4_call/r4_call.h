/*
 * GT PSP EBOOT (EU UCES01245 v2.00) - Range 4 straight-line call/constructor wrappers.
 * Thin typed wrappers that forward the original argument registers, store fields and call
 * EBOOT callees (targets decoded from the original jal/j instructions).
 */
#ifndef GT_R4_CALL_H
#define GT_R4_CALL_H
#include "../r4_core/r4_core.h"
static __inline__ __attribute__((unused)) u32 r4_ld32a(u32 addr) { return r4_ld32((const void *)(uintptr_t)addr); }
static __inline__ __attribute__((unused)) u16 r4_ld16a(u32 addr) { return r4_ld16((const void *)(uintptr_t)addr); }
static __inline__ __attribute__((unused)) u8 r4_ld8a(u32 addr) { return r4_ld8((const void *)(uintptr_t)addr); }
static __inline__ __attribute__((unused)) void r4_st32a(u32 addr, u32 v) { r4_st32((void *)(uintptr_t)addr, v); }
static __inline__ __attribute__((unused)) void r4_st16a(u32 addr, u32 v) { r4_st16((void *)(uintptr_t)addr, v); }
static __inline__ __attribute__((unused)) void r4_st8a(u32 addr, u32 v) { r4_st8((void *)(uintptr_t)addr, v); }

typedef struct {
    u8 pad0[0x80];
    u32 field_0080;
    u8 pad1[0x18];
    float field_009c;
    u32 field_00a0;
} R4CallSelf1d5e30;
_Static_assert(offsetof(R4CallSelf1d5e30, field_0080) == 0x80, "call 1d5e30 0x80");
_Static_assert(offsetof(R4CallSelf1d5e30, field_009c) == 0x9c, "call 1d5e30 0x9c");
_Static_assert(offsetof(R4CallSelf1d5e30, field_00a0) == 0xa0, "call 1d5e30 0xa0");

typedef struct {
    u8 pad[0x74];
    u32 count;
} R4CallCount74;
_Static_assert(offsetof(R4CallCount74, count) == 0x74, "call count 0x74");
extern u8 r4_data_004b4688[];
extern u8 r4_data_004b4d28[];
extern u8 r4_data_004b6830[];
extern u8 r4_data_004b6a88[];
extern u8 r4_data_004b70a8[];
extern u8 r4_data_004b7300[];
extern u8 r4_data_004b7e10[];
extern u8 r4_data_004b9fd0[];
extern u8 r4_data_004ba340[];
extern u8 r4_data_004c2aa0[];
extern u8 r4_data_004c2bd0[];
extern u8 r4_data_004c3070[];
extern u8 r4_data_004c35a8[];
extern u8 r4_data_004c39c0[];
extern u8 r4_data_004c3c18[];
extern u8 r4_data_004c44e0[];
extern u8 r4_data_004c4738[];
extern u8 r4_data_004c4758[];
extern u8 r4_data_004c49b0[];
extern u8 r4_data_004c4c48[];
extern u8 r4_data_004c4ea0[];
extern u8 r4_data_004c7870[];
extern u8 r4_data_004cb440[];
extern u8 r4_data_004cb8b0[];
extern u8 r4_data_004cba50[];
extern u8 r4_data_004cbb80[];
extern u8 r4_data_004cbd98[];
extern u8 r4_data_004cc3e0[];
extern u8 r4_data_004cc5f0[];
extern u8 r4_data_004cc698[];
extern u8 r4_data_004cce60[];
extern u8 r4_data_004ce0c0[];
extern u8 r4_data_004ce318[];
extern u8 r4_data_004ce8e0[];
extern u8 r4_data_004ce908[];
extern u8 r4_data_004cea20[];
extern u8 r4_data_004ceb38[];
extern u8 r4_data_004cebb0[];
extern u8 r4_data_004cecf0[];
extern u8 r4_data_004cf638[];
extern u8 r4_data_004f15fc[];
extern u8 r4_data_004f28e8[];
extern u8 r4_data_004f2ed8[];
u32 r4_callee_001601c4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00161854(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00161a3c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00162cf0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001635a0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001670e4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00179548(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0018fdec(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0018fecc(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001b4ba0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001b66cc(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001b9168(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001d1c34(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001d3300(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001d44e8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001d4a60(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001d5b88(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001d6994(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001d7454(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001dbad4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001dc188(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001dd19c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001e0aec(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001e0c24(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001e0c98(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001e119c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001e9060(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001e9584(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001ea028(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001ecc34(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001ed850(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001f14ac(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001f1574(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001f1b00(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001f23bc(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001f5b54(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001f5ed4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001f68a0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001f7570(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001f845c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001f99e8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001f9ff0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001fa2d8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001fa3f4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001fa458(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001fa61c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001fa990(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001fae40(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001fafdc(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001fb120(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001fe110(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001fe98c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001feb98(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001ff618(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001ffb08(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00201058(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00202ed8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00202fc0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002035e4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002046b0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00207adc(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00208124(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00208580(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00208990(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00209214(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00209658(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00209d40(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0020a9e0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0020b5d4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0020bd20(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0020c5b8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0020d7b0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0020dfa4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0020e0a4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0020e56c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0021025c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002134cc(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002135b4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00213818(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00213a28(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002173d4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0024055c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002406b4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002407a0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00249300(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002493e0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0024a6f4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0024c3c8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0024c6b8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0024c758(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0024cb8c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0024ccb0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0024ccf4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0024cf70(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0024d59c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0024dccc(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0024e19c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0024e868(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0024eab0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0024f0d8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00251184(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0025124c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002518bc(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00251984(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002521e0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00254974(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002551a4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0025526c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00255674(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0025573c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00255b38(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00255c00(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00256000(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002560c8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002564e8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00257828(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002578b8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002579ec(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00257ab8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00257b5c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00257b84(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00257c54(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00257e8c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00259060(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00259b74(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00259c48(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0025b730(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0025cbfc(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0025d9fc(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002604fc(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00260554(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0026572c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0026e654(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00271a88(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00272ab4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00272acc(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002740b0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002742d8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0028c480(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002c6948(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002c6ffc(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002c70d8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002c8b50(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002cbfc4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002f2ce0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0030706c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0030736c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00307428(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00307630(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_003078cc(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0031e550(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00324dc4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_003274d8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0032a924(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_003304e0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0033057c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00330888(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00330b24(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00331254(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00331da0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00353de8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00378830(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00384f44(u32 a0, u32 a1, u32 a2, u32 a3);

/* Typed views for mechanical wrapper upgrades. */
typedef struct R4CallW14 {
    u8 pad[20];
    u32 f_14;
} __attribute__((packed)) R4CallW14;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4CallW14, f_14) == 20, "R4CallW14");
#endif

typedef struct R4CallP38 {
    u8 pad[56];
    GT_PTR32(void) f_38;
} R4CallP38;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4CallP38, f_38) == 56, "R4CallP38");
#endif

typedef struct R4CallP0 {
    GT_PTR32(void) f_0;
} R4CallP0;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4CallP0, f_0) == 0, "R4CallP0");
#endif


/* Typed views for mechanical wrapper upgrades. */
typedef struct R4CallB20b {
    u8 pad[523];
    u8 f_20b;
} R4CallB20b;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4CallB20b, f_20b) == 523, "R4CallB20b");
#endif

typedef struct R4CallB20a {
    u8 pad[522];
    u8 f_20a;
} R4CallB20a;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4CallB20a, f_20a) == 522, "R4CallB20a");
#endif

typedef struct R4CallB209 {
    u8 pad[521];
    u8 f_209;
} R4CallB209;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4CallB209, f_209) == 521, "R4CallB209");
#endif

typedef struct R4CallB208 {
    u8 pad[520];
    u8 f_208;
} R4CallB208;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4CallB208, f_208) == 520, "R4CallB208");
#endif


/* Typed views for mechanical wrapper upgrades. */
typedef struct R4CallW14c {
    u8 pad[332];
    u32 f_14c;
} R4CallW14c;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4CallW14c, f_14c) == 332, "R4CallW14c");
#endif

typedef struct R4CallW20 {
    u8 pad[32];
    u32 f_20;
} R4CallW20;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4CallW20, f_20) == 32, "R4CallW20");
#endif


/* Typed views for mechanical wrapper upgrades. */
typedef struct R4CallWb4 {
    u8 pad[180];
    u32 f_b4;
} R4CallWb4;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4CallWb4, f_b4) == 180, "R4CallWb4");
#endif


/* Typed views for mechanical wrapper upgrades. */
typedef struct R4CallW13c {
    u8 pad[316];
    u32 f_13c;
} R4CallW13c;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4CallW13c, f_13c) == 316, "R4CallW13c");
#endif


/* Typed views for mechanical wrapper upgrades. */
typedef struct R4CallW10 {
    u8 pad[16];
    u32 f_10;
} R4CallW10;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4CallW10, f_10) == 16, "R4CallW10");
#endif

typedef struct R4CallB1f6 {
    u8 pad[502];
    u8 f_1f6;
} R4CallB1f6;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4CallB1f6, f_1f6) == 502, "R4CallB1f6");
#endif


extern u32 r4_word_004f28e8;

/* Typed views for mechanical wrapper upgrades. */
typedef struct R4CallW784 {
    u8 pad[1924];
    u32 f_784;
} R4CallW784;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4CallW784, f_784) == 1924, "R4CallW784");
#endif

typedef struct R4CallW0 {
    u32 f_0;
} R4CallW0;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4CallW0, f_0) == 0, "R4CallW0");
#endif

typedef struct R4CallW64 {
    u8 pad[100];
    u32 f_64;
} R4CallW64;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4CallW64, f_64) == 100, "R4CallW64");
#endif

typedef struct R4CallW8 {
    u8 pad[8];
    u32 f_8;
} R4CallW8;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4CallW8, f_8) == 8, "R4CallW8");
#endif

typedef struct R4CallW78 {
    u8 pad[120];
    u32 f_78;
} R4CallW78;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4CallW78, f_78) == 120, "R4CallW78");
#endif


/* Typed views for mechanical wrapper upgrades. */
typedef struct R4CallW75 {
    u8 pad[117];
    u32 f_75;
} __attribute__((packed)) R4CallW75;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4CallW75, f_75) == 117, "R4CallW75");
#endif

typedef struct R4CallW74 {
    u8 pad[116];
    u32 f_74;
} R4CallW74;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4CallW74, f_74) == 116, "R4CallW74");
#endif

typedef struct R4CallP20 {
    u8 pad[32];
    GT_PTR32(void) f_20;
} R4CallP20;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4CallP20, f_20) == 32, "R4CallP20");
#endif

typedef struct R4CallWa0 {
    u8 pad[160];
    u32 f_a0;
} R4CallWa0;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4CallWa0, f_a0) == 160, "R4CallWa0");
#endif


/* Function prototypes. */
void r4_wrapper_001d1c84(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_001d2694(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_001d3524(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_001d46dc(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_001d4a54(u32 a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_001d5e30(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_001d6d84(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_001d6d90(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_001d755c(u32 a0, void * a1, void * a2, void * a3);
void r4_wrapper_001dc074(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_001dc080(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_001dc270(void * a0, u32 a1, u32 a2, void * a3);
void r4_wrapper_001dc27c(void * a0, u32 a1, u32 a2, void * a3);
u32 r4_wrapper_001dc570(u32 a0, u32 a1, void * a2, void * a3);
u32 r4_wrapper_001e0b7c(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_001e0bb8(u32 a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_001e0ca8(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_001e1554(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_001e1560(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_001e8f44(u32 a0, u32 a1, u32 a2, void * a3);
u32 r4_wrapper_001e8f70(u32 a0, u32 a1, u32 a2, void * a3);
void r4_wrapper_001e8fe0(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_001e9020(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_001e90b0(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_001e9370(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_001e9504(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_001e9544(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_001e95d4(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_001e9894(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_001ea140(u32 a0, u32 a1, void * a2, void * a3);
void r4_wrapper_001eca28(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_001ecaf4(u32 a0, void * a1, void * a2, void * a3);
void r4_wrapper_001ecafc(u32 a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_001ecb04(u32 a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_001ecb0c(u32 a0, void * a1, void * a2, void * a3);
void r4_wrapper_001ecc84(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_001edae0(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_001f11e4(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_001f131c(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_001f13f0(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_001f14fc(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_001f1748(u32 a0, u32 a1, void * a2, void * a3);
u32 r4_wrapper_001f1a80(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_001f1b50(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_001f20d4(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_001f25e4(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_001f38a4(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_001f7918(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_001f7954(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_001f84ac(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_001f8750(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_001f876c(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_001f9a38(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_001f9e10(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_001fa040(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_001fa390(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_001fa3cc(u32 a0, void * a1, void * a2, void * a3);
void r4_wrapper_001fa404(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_001fa710(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_001fa990(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_001fa9ac(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_001fae90(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_001fb088(u32 a0, u32 a1, void * a2, void * a3);
void r4_wrapper_001fb250(u32 a0, u32 a1, void * a2, void * a3);
u32 r4_wrapper_001fb54c(u32 a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_001fc4d0(u32 a0, void * a1, void * a2, void * a3);
void r4_wrapper_001fc638(u32 a0, u32 a1, void * a2, void * a3);
u32 r4_wrapper_001fe218(u32 a0, void * a1, void * a2, void * a3);
void r4_wrapper_001ff5a0(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_001ff5dc(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_001ff668(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_001ff928(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_001ffb58(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_00200524(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_00200c14(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_00201104(u32 a0, u32 a1, void * a2, void * a3);
void * r4_wrapper_00202e94(void *a0, u32 a1);
u32 r4_wrapper_00202ec8(u32 a0, void * a1, void * a2, void * a3);
void r4_wrapper_00202f7c(u32 a0, void * a1, void * a2, void * a3);
void r4_wrapper_002033d4(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_00203614(float value, void *object);
u32 r4_wrapper_002047a4(u32 a0, u32 a1, void * a2, void * a3);
u32 r4_wrapper_00206d70(u32 a0, void * a1, void * a2, void * a3);
void r4_wrapper_00207b2c(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_00207f10(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_00208174(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_002085d0(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_002089e0(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_002094a4(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_00209d40(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_00209d5c(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_0020aa30(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_0020aeec(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_0020b7e8(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_0020b7f4(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_0020d800(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_0020dcb8(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_0020dff4(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_0020e150(u32 a0, u32 a1, void * a2, void * a3);
u32 r4_wrapper_0020e834(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_0020f654(void * a0, u32 a1, void * a2, void * a3);
u32 r4_wrapper_0020fb34(u32 a0, u32 a1, u32 a2, void * a3);
u32 r4_wrapper_0020fb98(void * a0, u32 a1, void * a2, void * a3);
void r4_wrapper_002102ac(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_002102b8(u32 a0, void * a1, void * a2, void * a3);
void r4_wrapper_00212e88(float x, float y, void *unused, void *object);
void r4_wrapper_0021359c(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_002135a8(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_00213a0c(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_00214824(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_00216968(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_00216a18(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_00216a24(void * a0, u32 a1, void * a2, void * a3);
u32 r4_wrapper_0021734c(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_002173b8(void * a0, u32 a1, void * a2, void * a3);
void r4_wrapper_00217424(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_00240290(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_00240704(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_002409b8(u32 a0, u32 a1, void * a2, void * a3);
u32 r4_wrapper_002410dc(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_00248dd8(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_00248f6c(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_00248f7c(void * a0, void * a1, void * a2, void * a3);
s32 r4_wrapper_002492d4(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_002492f8(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_00249414(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_00249d3c(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_0024ae08(void * a0, u32 a1, void * a2, void * a3);
u32 r4_wrapper_0024bf18(u32 a0, u32 a1, void * a2, void * a3);
u32 r4_wrapper_0024bf20(u32 a0, u32 a1, void * a2, void * a3);
void r4_wrapper_0024cab8(u32 a0, u32 a1, void * a2, void * a3);
void r4_wrapper_0024cea8(float f12, float f13, float f14, float f15, void *object);
void r4_wrapper_0024cfb4(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_0024cfc0(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_0024d76c(u32 a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_0024dd1c(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_0024e1ec(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_0024e8b8(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_0024f128(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_002511d4(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_00251338(u32 a0, u32 a1, void * a2, void * a3);
void r4_wrapper_0025190c(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_00251a70(u32 a0, u32 a1, void * a2, void * a3);
u32 r4_wrapper_00251fa0(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_00252230(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_002549c4(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_002551f4(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_00255358(u32 a0, u32 a1, void * a2, void * a3);
void r4_wrapper_002556c4(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_00255828(u32 a0, u32 a1, void * a2, void * a3);
void r4_wrapper_00255b88(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_00255cec(u32 a0, u32 a1, void * a2, void * a3);
void r4_wrapper_00256050(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_002561b4(u32 a0, u32 a1, void * a2, void * a3);
void r4_wrapper_00256538(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_00257898(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_00257c14(u32 a0, void * a1, void * a2, void * a3);
void r4_wrapper_00258b10(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_00258b1c(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_00258fb8(void * a0, u32 a1, void * a2, void * a3);
void r4_wrapper_00258ffc(void * a0, u32 a1, void * a2, void * a3);
void r4_wrapper_002590b0(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_00259438(u32 a0, void * a1, void * a2, void * a3);
void r4_wrapper_00259bc4(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_00259cf8(u32 a0, u32 a1, void * a2, void * a3);
u32 r4_wrapper_0025a118(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_0025b3b8(void * a0, u32 a1, void * a2, void * a3);
void r4_wrapper_0025b3f8(void * a0, u32 a1, void * a2, void * a3);
void r4_wrapper_0025b438(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_0025b47c(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_0025b780(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_0025bc9c(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_0025cc4c(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_0025d9c8(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_0025da78(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_00260594(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_002605cc(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_002605ec(void * a0, u32 a1, void * a2, void * a3);
void r4_wrapper_00260668(void * a0, u32 a1, void * a2, void * a3);
u32 r4_wrapper_0026071c(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_00260754(void * a0, u32 a1, u32 a2, void * a3);
u32 r4_wrapper_002607f4(void * a0, u32 a1, u32 a2, void * a3);
u32 r4_wrapper_00260840(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_00260878(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_00260898(void * a0, u32 a1, void * a2, void * a3);
void r4_wrapper_00260914(void * a0, u32 a1, void * a2, void * a3);
u32 r4_wrapper_002609c8(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_00260a00(void * a0, u32 a1, u32 a2, void * a3);
u32 r4_wrapper_00260aa0(void * a0, u32 a1, u32 a2, void * a3);
u32 r4_wrapper_00260aec(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_00260b24(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_00260b44(void * a0, u32 a1, void * a2, void * a3);
void r4_wrapper_00260bc0(void * a0, u32 a1, void * a2, void * a3);
u32 r4_wrapper_00260d2c(void * a0, void * a1, void * a2, void * a3);
u32 r4_wrapper_00260e20(void * a0, void * a1, void * a2, void * a3);
void r4_wrapper_00260ed0(void * a0, void * a1, void * a2, void * a3);

#endif
