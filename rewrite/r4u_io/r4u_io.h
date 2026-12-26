/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 4u io helpers. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef GT_R4U_IO_H
#define GT_R4U_IO_H
#include "../include/gt_types.h"

typedef void (*R4uCode)(void);

typedef struct R4uObj_002462ec_object3 R4uObj_002462ec_object3;
typedef struct R4uObj_002462ec_ptr R4uObj_002462ec_ptr;
typedef struct R4uObj_00246350_object3 R4uObj_00246350_object3;
typedef struct R4uObj_00246350_ptr R4uObj_00246350_ptr;
typedef struct R4uObjNest_00246960_1 R4uObjNest_00246960_1;
typedef struct R4uObj_00246aa4_object3 R4uObj_00246aa4_object3;
typedef struct R4uObj_00246aa4_ptr R4uObj_00246aa4_ptr;
typedef struct R4uObj_00246be4_object3 R4uObj_00246be4_object3;
typedef struct R4uObj_00246be4_ptr4 R4uObj_00246be4_ptr4;
typedef struct R4uObj_00246be4_ptr2 R4uObj_00246be4_ptr2;
typedef struct R4uObj_00246be4_ptr3 R4uObj_00246be4_ptr3;
typedef struct R4uObj_00246e9c_object3 R4uObj_00246e9c_object3;
typedef struct R4uObj_00246e9c_ptr3 R4uObj_00246e9c_ptr3;
typedef struct R4uObj_00246e9c_ptr R4uObj_00246e9c_ptr;
typedef struct R4uObj_00246e9c_ptr2 R4uObj_00246e9c_ptr2;
typedef struct R4uObj_00246fb4_object3 R4uObj_00246fb4_object3;
typedef struct R4uObj_00246fb4_ptr3 R4uObj_00246fb4_ptr3;
typedef struct R4uObj_00246fb4_ptr2 R4uObj_00246fb4_ptr2;
typedef struct R4uObj_00246fb4_ptr4 R4uObj_00246fb4_ptr4;
typedef struct R4uObj_00247318_object3 R4uObj_00247318_object3;
typedef struct R4uObj_00247318_ptr4 R4uObj_00247318_ptr4;
typedef struct R4uObj_00247318_ptr2 R4uObj_00247318_ptr2;
typedef struct R4uObj_00247318_ptr3 R4uObj_00247318_ptr3;
typedef struct R4uObj_002474a8_object3 R4uObj_002474a8_object3;
typedef struct R4uObj_002474a8_ptr4 R4uObj_002474a8_ptr4;
typedef struct R4uObj_002474a8_ptr2 R4uObj_002474a8_ptr2;
typedef struct R4uObj_002474a8_ptr3 R4uObj_002474a8_ptr3;
typedef struct R4uObj_00247638_object3 R4uObj_00247638_object3;
typedef struct R4uObj_00247638_ptr R4uObj_00247638_ptr;
typedef struct R4uObj_00247700_object3 R4uObj_00247700_object3;
typedef struct R4uObj_00247700_ptr R4uObj_00247700_ptr;
typedef struct R4uObj_00247830_object3 R4uObj_00247830_object3;
typedef struct R4uObj_00247830_ptr R4uObj_00247830_ptr;
typedef struct R4uObj_00247940_object3 R4uObj_00247940_object3;
typedef struct R4uObj_00247940_ptr R4uObj_00247940_ptr;
typedef struct R4uObj_00247a50_object3 R4uObj_00247a50_object3;
typedef struct R4uObj_00247a50_ptr R4uObj_00247a50_ptr;
typedef struct R4uObj_00247bc0_object3 R4uObj_00247bc0_object3;
typedef struct R4uObj_00247bc0_ptr R4uObj_00247bc0_ptr;
typedef struct R4uObj_00247bc0_ptr2 R4uObj_00247bc0_ptr2;
typedef struct R4uObj_00247cf0_object3 R4uObj_00247cf0_object3;
typedef struct R4uObj_00247cf0_ptr2 R4uObj_00247cf0_ptr2;
typedef struct R4uObj_00247cf0_tmp R4uObj_00247cf0_tmp;
typedef struct R4uObj_002481e0_object3 R4uObj_002481e0_object3;
typedef struct R4uObj_002481e0_ptr R4uObj_002481e0_ptr;
typedef struct R4uObj_0024840c_object3 R4uObj_0024840c_object3;
typedef struct R4uObj_0024840c_ptr R4uObj_0024840c_ptr;
typedef struct R4uObj_00248580_object3 R4uObj_00248580_object3;
typedef struct R4uObj_002488d8_object3 R4uObj_002488d8_object3;
typedef struct R4uObj_002488d8_ptr R4uObj_002488d8_ptr;
typedef struct R4uObj_002489a4_object3 R4uObj_002489a4_object3;
typedef struct R4uObj_002489a4_ptr2 R4uObj_002489a4_ptr2;
typedef struct R4uObjNest_002489a4_1 R4uObjNest_002489a4_1;
typedef struct R4uObj_00248d1c_value R4uObj_00248d1c_value;
typedef struct R4uObj_00248e38_value R4uObj_00248e38_value;
typedef struct R4uObj_00248e60_value R4uObj_00248e60_value;
typedef struct R4uObj_00248eb4_value R4uObj_00248eb4_value;
typedef struct R4uObj_00248edc_value2 R4uObj_00248edc_value2;
typedef struct R4uObj_00248f24_value2 R4uObj_00248f24_value2;
typedef struct R4uObj_00248f58_value R4uObj_00248f58_value;
typedef struct R4uObj_00248fec_value2 R4uObj_00248fec_value2;
typedef struct R4uObj_002490e8_value2 R4uObj_002490e8_value2;
typedef struct R4uObj_00249300_value R4uObj_00249300_value;
typedef struct R4uObjNest_00249300_1 R4uObjNest_00249300_1;
typedef struct R4uObj_00249308_value R4uObj_00249308_value;
typedef struct R4uObj_00249308_tmp R4uObj_00249308_tmp;
typedef struct R4uObj_00249420_object R4uObj_00249420_object;
typedef struct R4uObj_0024957c_value R4uObj_0024957c_value;
typedef struct R4uObj_00249738_value3 R4uObj_00249738_value3;
typedef struct R4uObj_00249764_value R4uObj_00249764_value;
typedef struct R4uObj_0024979c_value R4uObj_0024979c_value;
typedef struct R4uObj_002499ec_value R4uObj_002499ec_value;
typedef struct R4uObj_00249a48_value R4uObj_00249a48_value;
typedef struct R4uObj_00249aa0_value R4uObj_00249aa0_value;
typedef struct R4uObj_00249b18_value R4uObj_00249b18_value;
typedef struct R4uObj_00249c8c_value R4uObj_00249c8c_value;
typedef struct R4uObj_00249d0c_value R4uObj_00249d0c_value;
typedef struct R4uObjNest_00249d0c_1 R4uObjNest_00249d0c_1;
typedef struct R4uObjNest_00249d0c_2 R4uObjNest_00249d0c_2;
typedef struct R4uObj_00249d24_value R4uObj_00249d24_value;
typedef struct R4uObjNest_00249d24_1 R4uObjNest_00249d24_1;
typedef struct R4uObjNest_00249d24_2 R4uObjNest_00249d24_2;
typedef struct R4uObj_00249d4c_value R4uObj_00249d4c_value;
typedef struct R4uObj_00249d6c_value R4uObj_00249d6c_value;
typedef struct R4uObj_00249db8_value R4uObj_00249db8_value;
typedef struct R4uObj_00249db8_ptr3 R4uObj_00249db8_ptr3;
typedef struct R4uObj_00249db8_ptr2 R4uObj_00249db8_ptr2;
typedef struct R4uObj_00249e78_object R4uObj_00249e78_object;
typedef struct R4uObj_00249ec8_object R4uObj_00249ec8_object;
typedef struct R4uObj_00249fb4_object2 R4uObj_00249fb4_object2;
typedef struct R4uVt_002462ec_ptr R4uVt_002462ec_ptr;
typedef struct R4uVt_00246350_ptr R4uVt_00246350_ptr;
typedef struct R4uFrame_00246960 R4uFrame_00246960;
typedef struct R4uFrame_00246aa4 R4uFrame_00246aa4;
typedef struct R4uVt_00246aa4_ptr R4uVt_00246aa4_ptr;
typedef struct R4uFrame_00246be4 R4uFrame_00246be4;
typedef struct R4uVt_00246be4_ptr3 R4uVt_00246be4_ptr3;
typedef struct R4uFrame_00246e9c R4uFrame_00246e9c;
typedef struct R4uVt_00246e9c_ptr2 R4uVt_00246e9c_ptr2;
typedef struct R4uFrame_00246fb4 R4uFrame_00246fb4;
typedef struct R4uVt_00246fb4_ptr4 R4uVt_00246fb4_ptr4;
typedef struct R4uFrame_00247318 R4uFrame_00247318;
typedef struct R4uVt_00247318_ptr3 R4uVt_00247318_ptr3;
typedef struct R4uFrame_002474a8 R4uFrame_002474a8;
typedef struct R4uVt_002474a8_ptr3 R4uVt_002474a8_ptr3;
typedef struct R4uFrame_00247638 R4uFrame_00247638;
typedef struct R4uVt_00247638_ptr R4uVt_00247638_ptr;
typedef struct R4uFrame_00247700 R4uFrame_00247700;
typedef struct R4uVt_00247700_ptr R4uVt_00247700_ptr;
typedef struct R4uFrame_00247830 R4uFrame_00247830;
typedef struct R4uVt_00247830_ptr R4uVt_00247830_ptr;
typedef struct R4uFrame_00247940 R4uFrame_00247940;
typedef struct R4uVt_00247940_ptr R4uVt_00247940_ptr;
typedef struct R4uFrame_00247a50 R4uFrame_00247a50;
typedef struct R4uVt_00247a50_ptr R4uVt_00247a50_ptr;
typedef struct R4uFrame_00247bc0 R4uFrame_00247bc0;
typedef struct R4uVt_00247bc0_ptr R4uVt_00247bc0_ptr;
typedef struct R4uVt_00247bc0_ptr2 R4uVt_00247bc0_ptr2;
typedef struct R4uFrame_00247cf0 R4uFrame_00247cf0;
typedef struct R4uVt_00247cf0_ptr2 R4uVt_00247cf0_ptr2;
typedef struct R4uFrame_002481e0 R4uFrame_002481e0;
typedef struct R4uVt_002481e0_ptr R4uVt_002481e0_ptr;
typedef struct R4uFrame_0024840c R4uFrame_0024840c;
typedef struct R4uVt_0024840c_ptr R4uVt_0024840c_ptr;
typedef struct R4uFrame_00248580 R4uFrame_00248580;
typedef struct R4uVt_00248580_object3 R4uVt_00248580_object3;
typedef struct R4uFrame_0024876c R4uFrame_0024876c;
typedef struct R4uFrame_002487b8 R4uFrame_002487b8;
typedef struct R4uFrame_0024888c R4uFrame_0024888c;
typedef struct R4uFrame_002488d8 R4uFrame_002488d8;
typedef struct R4uVt_002488d8_ptr R4uVt_002488d8_ptr;
typedef struct R4uFrame_002489a4 R4uFrame_002489a4;
typedef struct R4uVt_002489a4_ptr2 R4uVt_002489a4_ptr2;
typedef struct R4uFrame_002490e8 R4uFrame_002490e8;
typedef struct R4uFrame_0024957c R4uFrame_0024957c;
typedef struct R4uFrame_00249aa0 R4uFrame_00249aa0;
typedef struct R4uFrame_00249db8 R4uFrame_00249db8;

typedef u32 (*R4uVfn_002462ec_1)(void *);

struct R4uVt_002462ec_ptr {
    u8 pad_0[60];
    GT_FNPTR32(R4uVfn_002462ec_1) f_3c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002462ec_ptr, f_3c) == 0x3c, "R4uVt_002462ec_ptr.f_3c");
#endif

typedef u32 (*R4uVfn_00246350_1)(void *);

struct R4uVt_00246350_ptr {
    u8 pad_0[60];
    GT_FNPTR32(R4uVfn_00246350_1) f_3c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00246350_ptr, f_3c) == 0x3c, "R4uVt_00246350_ptr.f_3c");
#endif

struct R4uFrame_00246960 {
    u8 f_50;
    u8 f_4f[3];
    GT_PTR32(u8) f_4c;
    u32 f_48;
    GT_PTR32(R4uObjNest_00246960_1) f_44;
    GT_PTR32(void) f_40;
    u8 frame_end[0xc];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00246960, f_50) == 0x0, "R4uFrame_00246960.f_50");
_Static_assert(offsetof(R4uFrame_00246960, f_4f) == 0x1, "R4uFrame_00246960.f_4f");
_Static_assert(offsetof(R4uFrame_00246960, f_4c) == 0x4, "R4uFrame_00246960.f_4c");
_Static_assert(offsetof(R4uFrame_00246960, f_48) == 0x8, "R4uFrame_00246960.f_48");
_Static_assert(offsetof(R4uFrame_00246960, f_44) == 0xc, "R4uFrame_00246960.f_44");
_Static_assert(offsetof(R4uFrame_00246960, f_40) == 0x10, "R4uFrame_00246960.f_40");
#endif

struct R4uFrame_00246aa4 {
    u8 f_30;
    u8 f_2f;
    u8 f_2e[2];
    u32 f_2c;
    GT_PTR32(u8) f_28;
    GT_PTR32(u8) f_24;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00246aa4, f_30) == 0x0, "R4uFrame_00246aa4.f_30");
_Static_assert(offsetof(R4uFrame_00246aa4, f_2f) == 0x1, "R4uFrame_00246aa4.f_2f");
_Static_assert(offsetof(R4uFrame_00246aa4, f_2e) == 0x2, "R4uFrame_00246aa4.f_2e");
_Static_assert(offsetof(R4uFrame_00246aa4, f_2c) == 0x4, "R4uFrame_00246aa4.f_2c");
_Static_assert(offsetof(R4uFrame_00246aa4, f_28) == 0x8, "R4uFrame_00246aa4.f_28");
_Static_assert(offsetof(R4uFrame_00246aa4, f_24) == 0xc, "R4uFrame_00246aa4.f_24");
#endif

typedef void (*R4uVfn_00246aa4_1)(void *, void *);

struct R4uVt_00246aa4_ptr {
    u8 pad_0[12];
    GT_FNPTR32(R4uVfn_00246aa4_1) f_c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00246aa4_ptr, f_c) == 0xc, "R4uVt_00246aa4_ptr.f_c");
#endif

struct R4uFrame_00246be4 {
    u8 f_d0[4];
    u32 f_cc;
    u32 f_c8;
    u32 f_c4;
    u32 f_c0;
    u32 f_bc;
    u32 f_b8;
    u32 f_b4;
    GT_PTR32(u8) f_b0;
    u8 f_ac[4];
    u32 f_a8[18];
    u32 f_60[16];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00246be4, f_d0) == 0x0, "R4uFrame_00246be4.f_d0");
_Static_assert(offsetof(R4uFrame_00246be4, f_cc) == 0x4, "R4uFrame_00246be4.f_cc");
_Static_assert(offsetof(R4uFrame_00246be4, f_c8) == 0x8, "R4uFrame_00246be4.f_c8");
_Static_assert(offsetof(R4uFrame_00246be4, f_c4) == 0xc, "R4uFrame_00246be4.f_c4");
_Static_assert(offsetof(R4uFrame_00246be4, f_c0) == 0x10, "R4uFrame_00246be4.f_c0");
_Static_assert(offsetof(R4uFrame_00246be4, f_bc) == 0x14, "R4uFrame_00246be4.f_bc");
_Static_assert(offsetof(R4uFrame_00246be4, f_b8) == 0x18, "R4uFrame_00246be4.f_b8");
_Static_assert(offsetof(R4uFrame_00246be4, f_b4) == 0x1c, "R4uFrame_00246be4.f_b4");
_Static_assert(offsetof(R4uFrame_00246be4, f_b0) == 0x20, "R4uFrame_00246be4.f_b0");
_Static_assert(offsetof(R4uFrame_00246be4, f_ac) == 0x24, "R4uFrame_00246be4.f_ac");
_Static_assert(offsetof(R4uFrame_00246be4, f_a8) == 0x28, "R4uFrame_00246be4.f_a8");
_Static_assert(offsetof(R4uFrame_00246be4, f_60) == 0x70, "R4uFrame_00246be4.f_60");
#endif

typedef void (*R4uVfn_00246be4_1)(void *, void *);

struct R4uVt_00246be4_ptr3 {
    u8 pad_0[12];
    GT_FNPTR32(R4uVfn_00246be4_1) f_c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00246be4_ptr3, f_c) == 0xc, "R4uVt_00246be4_ptr3.f_c");
#endif

struct R4uFrame_00246e9c {
    u8 f_a0[4];
    u32 f_9c;
    GT_PTR32(u8) f_98[2];
    s32 f_90[16];
    s32 f_50[16];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00246e9c, f_a0) == 0x0, "R4uFrame_00246e9c.f_a0");
_Static_assert(offsetof(R4uFrame_00246e9c, f_9c) == 0x4, "R4uFrame_00246e9c.f_9c");
_Static_assert(offsetof(R4uFrame_00246e9c, f_98) == 0x8, "R4uFrame_00246e9c.f_98");
_Static_assert(offsetof(R4uFrame_00246e9c, f_90) == 0x10, "R4uFrame_00246e9c.f_90");
_Static_assert(offsetof(R4uFrame_00246e9c, f_50) == 0x50, "R4uFrame_00246e9c.f_50");
#endif

typedef void (*R4uVfn_00246e9c_1)(void *, void *);

struct R4uVt_00246e9c_ptr2 {
    u8 pad_0[12];
    GT_FNPTR32(R4uVfn_00246e9c_1) f_c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00246e9c_ptr2, f_c) == 0xc, "R4uVt_00246e9c_ptr2.f_c");
#endif

struct R4uFrame_00246fb4 {
    u8 f_110[4];
    u32 f_10c;
    u32 f_108;
    u32 f_104;
    u32 f_100;
    u32 f_fc;
    u32 f_f8;
    GT_PTR32(u8) f_f4;
    u32 f_f0;
    u8 f_ec[4];
    u32 f_e8[2];
    s32 f_e0[16];
    s32 f_a0[16];
    s32 f_60[16];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00246fb4, f_110) == 0x0, "R4uFrame_00246fb4.f_110");
_Static_assert(offsetof(R4uFrame_00246fb4, f_10c) == 0x4, "R4uFrame_00246fb4.f_10c");
_Static_assert(offsetof(R4uFrame_00246fb4, f_108) == 0x8, "R4uFrame_00246fb4.f_108");
_Static_assert(offsetof(R4uFrame_00246fb4, f_104) == 0xc, "R4uFrame_00246fb4.f_104");
_Static_assert(offsetof(R4uFrame_00246fb4, f_100) == 0x10, "R4uFrame_00246fb4.f_100");
_Static_assert(offsetof(R4uFrame_00246fb4, f_fc) == 0x14, "R4uFrame_00246fb4.f_fc");
_Static_assert(offsetof(R4uFrame_00246fb4, f_f8) == 0x18, "R4uFrame_00246fb4.f_f8");
_Static_assert(offsetof(R4uFrame_00246fb4, f_f4) == 0x1c, "R4uFrame_00246fb4.f_f4");
_Static_assert(offsetof(R4uFrame_00246fb4, f_f0) == 0x20, "R4uFrame_00246fb4.f_f0");
_Static_assert(offsetof(R4uFrame_00246fb4, f_ec) == 0x24, "R4uFrame_00246fb4.f_ec");
_Static_assert(offsetof(R4uFrame_00246fb4, f_e8) == 0x28, "R4uFrame_00246fb4.f_e8");
_Static_assert(offsetof(R4uFrame_00246fb4, f_e0) == 0x30, "R4uFrame_00246fb4.f_e0");
_Static_assert(offsetof(R4uFrame_00246fb4, f_a0) == 0x70, "R4uFrame_00246fb4.f_a0");
_Static_assert(offsetof(R4uFrame_00246fb4, f_60) == 0xb0, "R4uFrame_00246fb4.f_60");
#endif

typedef void (*R4uVfn_00246fb4_1)(void *, void *);

struct R4uVt_00246fb4_ptr4 {
    u8 pad_0[12];
    GT_FNPTR32(R4uVfn_00246fb4_1) f_c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00246fb4_ptr4, f_c) == 0xc, "R4uVt_00246fb4_ptr4.f_c");
#endif

struct R4uFrame_00247318 {
    u8 f_b0[4];
    u32 f_ac;
    GT_PTR32(u8) f_a8[2];
    u32 f_a0[16];
    u32 f_60[16];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00247318, f_b0) == 0x0, "R4uFrame_00247318.f_b0");
_Static_assert(offsetof(R4uFrame_00247318, f_ac) == 0x4, "R4uFrame_00247318.f_ac");
_Static_assert(offsetof(R4uFrame_00247318, f_a8) == 0x8, "R4uFrame_00247318.f_a8");
_Static_assert(offsetof(R4uFrame_00247318, f_a0) == 0x10, "R4uFrame_00247318.f_a0");
_Static_assert(offsetof(R4uFrame_00247318, f_60) == 0x50, "R4uFrame_00247318.f_60");
#endif

typedef void (*R4uVfn_00247318_1)(void *, void *);

typedef u32 (*R4uVfn_00247318_2)(void *, u32);

typedef u32 (*R4uVfn_00247318_3)(void *);

struct R4uVt_00247318_ptr3 {
    u8 pad_0[12];
    GT_FNPTR32(R4uVfn_00247318_1) f_c;
    u8 pad_10[200];
    GT_FNPTR32(R4uVfn_00247318_3) f_d8;
    GT_FNPTR32(R4uVfn_00247318_2) f_dc;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00247318_ptr3, f_c) == 0xc, "R4uVt_00247318_ptr3.f_c");
_Static_assert(offsetof(R4uVt_00247318_ptr3, f_d8) == 0xd8, "R4uVt_00247318_ptr3.f_d8");
_Static_assert(offsetof(R4uVt_00247318_ptr3, f_dc) == 0xdc, "R4uVt_00247318_ptr3.f_dc");
#endif

struct R4uFrame_002474a8 {
    u8 f_b0[4];
    u32 f_ac;
    GT_PTR32(u8) f_a8[2];
    u32 f_a0[16];
    u32 f_60[16];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_002474a8, f_b0) == 0x0, "R4uFrame_002474a8.f_b0");
_Static_assert(offsetof(R4uFrame_002474a8, f_ac) == 0x4, "R4uFrame_002474a8.f_ac");
_Static_assert(offsetof(R4uFrame_002474a8, f_a8) == 0x8, "R4uFrame_002474a8.f_a8");
_Static_assert(offsetof(R4uFrame_002474a8, f_a0) == 0x10, "R4uFrame_002474a8.f_a0");
_Static_assert(offsetof(R4uFrame_002474a8, f_60) == 0x50, "R4uFrame_002474a8.f_60");
#endif

typedef void (*R4uVfn_002474a8_1)(void *, void *);

typedef u32 (*R4uVfn_002474a8_2)(void *, u32);

typedef u32 (*R4uVfn_002474a8_3)(void *);

struct R4uVt_002474a8_ptr3 {
    u8 pad_0[12];
    GT_FNPTR32(R4uVfn_002474a8_1) f_c;
    u8 pad_10[200];
    GT_FNPTR32(R4uVfn_002474a8_3) f_d8;
    GT_FNPTR32(R4uVfn_002474a8_2) f_dc;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002474a8_ptr3, f_c) == 0xc, "R4uVt_002474a8_ptr3.f_c");
_Static_assert(offsetof(R4uVt_002474a8_ptr3, f_d8) == 0xd8, "R4uVt_002474a8_ptr3.f_d8");
_Static_assert(offsetof(R4uVt_002474a8_ptr3, f_dc) == 0xdc, "R4uVt_002474a8_ptr3.f_dc");
#endif

struct R4uFrame_00247638 {
    u8 f_20[4];
    u32 f_1c;
    GT_PTR32(u8) f_18[2];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00247638, f_20) == 0x0, "R4uFrame_00247638.f_20");
_Static_assert(offsetof(R4uFrame_00247638, f_1c) == 0x4, "R4uFrame_00247638.f_1c");
_Static_assert(offsetof(R4uFrame_00247638, f_18) == 0x8, "R4uFrame_00247638.f_18");
#endif

typedef void (*R4uVfn_00247638_1)(void *, void *);

struct R4uVt_00247638_ptr {
    u8 pad_0[12];
    GT_FNPTR32(R4uVfn_00247638_1) f_c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00247638_ptr, f_c) == 0xc, "R4uVt_00247638_ptr.f_c");
#endif

struct R4uFrame_00247700 {
    u8 f_20;
    u8 f_1f[3];
    u32 f_1c;
    GT_PTR32(u8) f_18;
    GT_PTR32(u8) f_14;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00247700, f_20) == 0x0, "R4uFrame_00247700.f_20");
_Static_assert(offsetof(R4uFrame_00247700, f_1f) == 0x1, "R4uFrame_00247700.f_1f");
_Static_assert(offsetof(R4uFrame_00247700, f_1c) == 0x4, "R4uFrame_00247700.f_1c");
_Static_assert(offsetof(R4uFrame_00247700, f_18) == 0x8, "R4uFrame_00247700.f_18");
_Static_assert(offsetof(R4uFrame_00247700, f_14) == 0xc, "R4uFrame_00247700.f_14");
#endif

typedef void (*R4uVfn_00247700_1)(void *, void *);

struct R4uVt_00247700_ptr {
    u8 pad_0[12];
    GT_FNPTR32(R4uVfn_00247700_1) f_c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00247700_ptr, f_c) == 0xc, "R4uVt_00247700_ptr.f_c");
#endif

struct R4uFrame_00247830 {
    u8 f_30[4];
    u32 f_2c;
    GT_PTR32(u8) f_28[2];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00247830, f_30) == 0x0, "R4uFrame_00247830.f_30");
_Static_assert(offsetof(R4uFrame_00247830, f_2c) == 0x4, "R4uFrame_00247830.f_2c");
_Static_assert(offsetof(R4uFrame_00247830, f_28) == 0x8, "R4uFrame_00247830.f_28");
#endif

typedef s32 (*R4uVfn_00247830_1)(void *);

typedef void (*R4uVfn_00247830_2)(void *, void *);

struct R4uVt_00247830_ptr {
    u8 pad_0[12];
    GT_FNPTR32(R4uVfn_00247830_2) f_c;
    u8 pad_10[44];
    GT_FNPTR32(R4uVfn_00247830_1) f_3c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00247830_ptr, f_c) == 0xc, "R4uVt_00247830_ptr.f_c");
_Static_assert(offsetof(R4uVt_00247830_ptr, f_3c) == 0x3c, "R4uVt_00247830_ptr.f_3c");
#endif

struct R4uFrame_00247940 {
    u8 f_30[4];
    u32 f_2c;
    GT_PTR32(u8) f_28[2];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00247940, f_30) == 0x0, "R4uFrame_00247940.f_30");
_Static_assert(offsetof(R4uFrame_00247940, f_2c) == 0x4, "R4uFrame_00247940.f_2c");
_Static_assert(offsetof(R4uFrame_00247940, f_28) == 0x8, "R4uFrame_00247940.f_28");
#endif

typedef s32 (*R4uVfn_00247940_1)(void *);

typedef void (*R4uVfn_00247940_2)(void *, void *);

struct R4uVt_00247940_ptr {
    u8 pad_0[12];
    GT_FNPTR32(R4uVfn_00247940_2) f_c;
    u8 pad_10[44];
    GT_FNPTR32(R4uVfn_00247940_1) f_3c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00247940_ptr, f_c) == 0xc, "R4uVt_00247940_ptr.f_c");
_Static_assert(offsetof(R4uVt_00247940_ptr, f_3c) == 0x3c, "R4uVt_00247940_ptr.f_3c");
#endif

struct R4uFrame_00247a50 {
    u32 f_d0;
    u8 f_cc[4];
    u32 f_c8;
    u32 f_c4;
    u8 pad_10[136];
    u32 f_38;
    u8 tail[16]; /* written or read by a callee */
    u8 frame_end[0x4];
};
_Static_assert(offsetof(R4uFrame_00247a50, f_d0) == 0x0, "R4uFrame_00247a50.f_d0");
_Static_assert(offsetof(R4uFrame_00247a50, f_cc) == 0x4, "R4uFrame_00247a50.f_cc");
_Static_assert(offsetof(R4uFrame_00247a50, f_c8) == 0x8, "R4uFrame_00247a50.f_c8");
_Static_assert(offsetof(R4uFrame_00247a50, f_c4) == 0xc, "R4uFrame_00247a50.f_c4");
_Static_assert(offsetof(R4uFrame_00247a50, f_38) == 0x98, "R4uFrame_00247a50.f_38");

typedef u32 (*R4uVfn_00247a50_1)(void *, u32);

typedef s32 (*R4uVfn_00247a50_2)(void *);

struct R4uVt_00247a50_ptr {
    u8 pad_0[216];
    GT_FNPTR32(R4uVfn_00247a50_2) f_d8;
    GT_FNPTR32(R4uVfn_00247a50_1) f_dc;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00247a50_ptr, f_d8) == 0xd8, "R4uVt_00247a50_ptr.f_d8");
_Static_assert(offsetof(R4uVt_00247a50_ptr, f_dc) == 0xdc, "R4uVt_00247a50_ptr.f_dc");
#endif

struct R4uFrame_00247bc0 {
    u32 f_1850;
    u8 f_184c[6188];
};
_Static_assert(offsetof(R4uFrame_00247bc0, f_1850) == 0x0, "R4uFrame_00247bc0.f_1850");
_Static_assert(offsetof(R4uFrame_00247bc0, f_184c) == 0x4, "R4uFrame_00247bc0.f_184c");

typedef void * (*R4uVfn_00247bc0_1)(void *, u32);

typedef void (*R4uVfn_00247bc0_2)(void *);

struct R4uVt_00247bc0_ptr {
    u8 pad_0[220];
    GT_FNPTR32(R4uVfn_00247bc0_1) f_dc;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00247bc0_ptr, f_dc) == 0xdc, "R4uVt_00247bc0_ptr.f_dc");
#endif

struct R4uVt_00247bc0_ptr2 {
    u8 pad_0[216];
    GT_FNPTR32(R4uVfn_00247bc0_2) f_d8;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00247bc0_ptr2, f_d8) == 0xd8, "R4uVt_00247bc0_ptr2.f_d8");
#endif

struct R4uFrame_00247cf0 {
    u8 f_90;
    u8 f_8f;
    u8 f_8e;
    u8 f_8d;
    u8 f_8c;
    u8 f_8b;
    u8 f_8a;
    u8 f_89;
    u8 f_88;
    u8 f_87;
    u8 f_86[2];
    u8 f_84[4];
    u32 f_80;
    u32 f_7c;
    GT_PTR32(R4uObj_00247cf0_tmp) f_78;
    u32 f_74;
    GT_PTR32(R4uObj_00247cf0_tmp) f_70;
    u32 f_6c;
    GT_PTR32(R4uObj_00247cf0_tmp) f_68;
    u32 f_64;
    GT_PTR32(R4uObj_00247cf0_tmp) f_60;
    u32 f_5c;
    GT_PTR32(R4uObj_00247cf0_tmp) f_58;
    u32 f_54;
    GT_PTR32(u8) f_50;
    s32 f_4c;
    u8 f_48[4];
    u32 f_44;
    GT_PTR32(R4uObj_00247cf0_ptr2) f_40;
    s32 f_3c;
    GT_PTR32(void) f_38;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00247cf0, f_90) == 0x0, "R4uFrame_00247cf0.f_90");
_Static_assert(offsetof(R4uFrame_00247cf0, f_8f) == 0x1, "R4uFrame_00247cf0.f_8f");
_Static_assert(offsetof(R4uFrame_00247cf0, f_8e) == 0x2, "R4uFrame_00247cf0.f_8e");
_Static_assert(offsetof(R4uFrame_00247cf0, f_8d) == 0x3, "R4uFrame_00247cf0.f_8d");
_Static_assert(offsetof(R4uFrame_00247cf0, f_8c) == 0x4, "R4uFrame_00247cf0.f_8c");
_Static_assert(offsetof(R4uFrame_00247cf0, f_8b) == 0x5, "R4uFrame_00247cf0.f_8b");
_Static_assert(offsetof(R4uFrame_00247cf0, f_8a) == 0x6, "R4uFrame_00247cf0.f_8a");
_Static_assert(offsetof(R4uFrame_00247cf0, f_89) == 0x7, "R4uFrame_00247cf0.f_89");
_Static_assert(offsetof(R4uFrame_00247cf0, f_88) == 0x8, "R4uFrame_00247cf0.f_88");
_Static_assert(offsetof(R4uFrame_00247cf0, f_87) == 0x9, "R4uFrame_00247cf0.f_87");
_Static_assert(offsetof(R4uFrame_00247cf0, f_86) == 0xa, "R4uFrame_00247cf0.f_86");
_Static_assert(offsetof(R4uFrame_00247cf0, f_84) == 0xc, "R4uFrame_00247cf0.f_84");
_Static_assert(offsetof(R4uFrame_00247cf0, f_80) == 0x10, "R4uFrame_00247cf0.f_80");
_Static_assert(offsetof(R4uFrame_00247cf0, f_7c) == 0x14, "R4uFrame_00247cf0.f_7c");
_Static_assert(offsetof(R4uFrame_00247cf0, f_78) == 0x18, "R4uFrame_00247cf0.f_78");
_Static_assert(offsetof(R4uFrame_00247cf0, f_74) == 0x1c, "R4uFrame_00247cf0.f_74");
_Static_assert(offsetof(R4uFrame_00247cf0, f_70) == 0x20, "R4uFrame_00247cf0.f_70");
_Static_assert(offsetof(R4uFrame_00247cf0, f_6c) == 0x24, "R4uFrame_00247cf0.f_6c");
_Static_assert(offsetof(R4uFrame_00247cf0, f_68) == 0x28, "R4uFrame_00247cf0.f_68");
_Static_assert(offsetof(R4uFrame_00247cf0, f_64) == 0x2c, "R4uFrame_00247cf0.f_64");
_Static_assert(offsetof(R4uFrame_00247cf0, f_60) == 0x30, "R4uFrame_00247cf0.f_60");
_Static_assert(offsetof(R4uFrame_00247cf0, f_5c) == 0x34, "R4uFrame_00247cf0.f_5c");
_Static_assert(offsetof(R4uFrame_00247cf0, f_58) == 0x38, "R4uFrame_00247cf0.f_58");
_Static_assert(offsetof(R4uFrame_00247cf0, f_54) == 0x3c, "R4uFrame_00247cf0.f_54");
_Static_assert(offsetof(R4uFrame_00247cf0, f_50) == 0x40, "R4uFrame_00247cf0.f_50");
_Static_assert(offsetof(R4uFrame_00247cf0, f_4c) == 0x44, "R4uFrame_00247cf0.f_4c");
_Static_assert(offsetof(R4uFrame_00247cf0, f_48) == 0x48, "R4uFrame_00247cf0.f_48");
_Static_assert(offsetof(R4uFrame_00247cf0, f_44) == 0x4c, "R4uFrame_00247cf0.f_44");
_Static_assert(offsetof(R4uFrame_00247cf0, f_40) == 0x50, "R4uFrame_00247cf0.f_40");
_Static_assert(offsetof(R4uFrame_00247cf0, f_3c) == 0x54, "R4uFrame_00247cf0.f_3c");
_Static_assert(offsetof(R4uFrame_00247cf0, f_38) == 0x58, "R4uFrame_00247cf0.f_38");
#endif

typedef void (*R4uVfn_00247cf0_1)(void *, void *);

struct R4uVt_00247cf0_ptr2 {
    u8 pad_0[12];
    GT_FNPTR32(R4uVfn_00247cf0_1) f_c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00247cf0_ptr2, f_c) == 0xc, "R4uVt_00247cf0_ptr2.f_c");
#endif

struct R4uFrame_002481e0 {
    u8 f_20[4];
    u32 f_1c;
    GT_PTR32(u8) f_18[2];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_002481e0, f_20) == 0x0, "R4uFrame_002481e0.f_20");
_Static_assert(offsetof(R4uFrame_002481e0, f_1c) == 0x4, "R4uFrame_002481e0.f_1c");
_Static_assert(offsetof(R4uFrame_002481e0, f_18) == 0x8, "R4uFrame_002481e0.f_18");
#endif

typedef void (*R4uVfn_002481e0_1)(void *, void *);

struct R4uVt_002481e0_ptr {
    u8 pad_0[12];
    GT_FNPTR32(R4uVfn_002481e0_1) f_c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002481e0_ptr, f_c) == 0xc, "R4uVt_002481e0_ptr.f_c");
#endif

struct R4uFrame_0024840c {
    u8 f_30;
    u8 f_2f[3];
    u32 f_2c;
    GT_PTR32(u8) f_28[2];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0024840c, f_30) == 0x0, "R4uFrame_0024840c.f_30");
_Static_assert(offsetof(R4uFrame_0024840c, f_2f) == 0x1, "R4uFrame_0024840c.f_2f");
_Static_assert(offsetof(R4uFrame_0024840c, f_2c) == 0x4, "R4uFrame_0024840c.f_2c");
_Static_assert(offsetof(R4uFrame_0024840c, f_28) == 0x8, "R4uFrame_0024840c.f_28");
#endif

typedef void (*R4uVfn_0024840c_1)(void *, void *);

struct R4uVt_0024840c_ptr {
    u8 pad_0[12];
    GT_FNPTR32(R4uVfn_0024840c_1) f_c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0024840c_ptr, f_c) == 0xc, "R4uVt_0024840c_ptr.f_c");
#endif

struct R4uFrame_00248580 {
    u32 f_40;
    u32 f_3c;
    u32 f_38;
    u32 f_34;
    u64 f_30;
};
_Static_assert(offsetof(R4uFrame_00248580, f_40) == 0x0, "R4uFrame_00248580.f_40");
_Static_assert(offsetof(R4uFrame_00248580, f_3c) == 0x4, "R4uFrame_00248580.f_3c");
_Static_assert(offsetof(R4uFrame_00248580, f_38) == 0x8, "R4uFrame_00248580.f_38");
_Static_assert(offsetof(R4uFrame_00248580, f_34) == 0xc, "R4uFrame_00248580.f_34");
_Static_assert(offsetof(R4uFrame_00248580, f_30) == 0x10, "R4uFrame_00248580.f_30");

typedef void * (*R4uVfn_00248580_1)(void *, u32);

typedef u32 (*R4uVfn_00248580_2)(void *);

struct R4uVt_00248580_object3 {
    u8 pad_0[60];
    GT_FNPTR32(R4uVfn_00248580_2) f_3c;
    GT_FNPTR32(R4uVfn_00248580_2) f_40;
    u8 pad_44[148];
    GT_FNPTR32(R4uVfn_00248580_2) f_d8;
    GT_FNPTR32(R4uVfn_00248580_1) f_dc;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00248580_object3, f_3c) == 0x3c, "R4uVt_00248580_object3.f_3c");
_Static_assert(offsetof(R4uVt_00248580_object3, f_40) == 0x40, "R4uVt_00248580_object3.f_40");
_Static_assert(offsetof(R4uVt_00248580_object3, f_d8) == 0xd8, "R4uVt_00248580_object3.f_d8");
_Static_assert(offsetof(R4uVt_00248580_object3, f_dc) == 0xdc, "R4uVt_00248580_object3.f_dc");
#endif

struct R4uFrame_0024876c {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0024876c, f_20) == 0x0, "R4uFrame_0024876c.f_20");

struct R4uFrame_002487b8 {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_002487b8, f_20) == 0x0, "R4uFrame_002487b8.f_20");

struct R4uFrame_0024888c {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0024888c, f_20) == 0x0, "R4uFrame_0024888c.f_20");

struct R4uFrame_002488d8 {
    u8 f_20[4];
    u32 f_1c;
    GT_PTR32(u8) f_18[2];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_002488d8, f_20) == 0x0, "R4uFrame_002488d8.f_20");
_Static_assert(offsetof(R4uFrame_002488d8, f_1c) == 0x4, "R4uFrame_002488d8.f_1c");
_Static_assert(offsetof(R4uFrame_002488d8, f_18) == 0x8, "R4uFrame_002488d8.f_18");
#endif

typedef void (*R4uVfn_002488d8_1)(void *, void *);

struct R4uVt_002488d8_ptr {
    u8 pad_0[12];
    GT_FNPTR32(R4uVfn_002488d8_1) f_c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002488d8_ptr, f_c) == 0xc, "R4uVt_002488d8_ptr.f_c");
#endif

struct R4uFrame_002489a4 {
    u8 f_40;
    u8 f_3f;
    u8 f_3e;
    u8 f_3d;
    GT_PTR32(u8) f_3c;
    u32 f_38;
    GT_PTR32(R4uObjNest_002489a4_1) f_34;
    GT_PTR32(u8) f_30;
    u8 f_2c[12];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_002489a4, f_40) == 0x0, "R4uFrame_002489a4.f_40");
_Static_assert(offsetof(R4uFrame_002489a4, f_3f) == 0x1, "R4uFrame_002489a4.f_3f");
_Static_assert(offsetof(R4uFrame_002489a4, f_3e) == 0x2, "R4uFrame_002489a4.f_3e");
_Static_assert(offsetof(R4uFrame_002489a4, f_3d) == 0x3, "R4uFrame_002489a4.f_3d");
_Static_assert(offsetof(R4uFrame_002489a4, f_3c) == 0x4, "R4uFrame_002489a4.f_3c");
_Static_assert(offsetof(R4uFrame_002489a4, f_38) == 0x8, "R4uFrame_002489a4.f_38");
_Static_assert(offsetof(R4uFrame_002489a4, f_34) == 0xc, "R4uFrame_002489a4.f_34");
_Static_assert(offsetof(R4uFrame_002489a4, f_30) == 0x10, "R4uFrame_002489a4.f_30");
_Static_assert(offsetof(R4uFrame_002489a4, f_2c) == 0x14, "R4uFrame_002489a4.f_2c");
#endif

typedef u32 (*R4uVfn_002489a4_1)(void *);

typedef void (*R4uVfn_002489a4_2)(void *, void *);

struct R4uVt_002489a4_ptr2 {
    u8 pad_0[12];
    GT_FNPTR32(R4uVfn_002489a4_2) f_c;
    u8 pad_10[44];
    GT_FNPTR32(R4uVfn_002489a4_1) f_3c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002489a4_ptr2, f_c) == 0xc, "R4uVt_002489a4_ptr2.f_c");
_Static_assert(offsetof(R4uVt_002489a4_ptr2, f_3c) == 0x3c, "R4uVt_002489a4_ptr2.f_3c");
#endif

struct R4uFrame_002490e8 {
    s32 f_60;
    u32 f_5c;
};
_Static_assert(offsetof(R4uFrame_002490e8, f_60) == 0x0, "R4uFrame_002490e8.f_60");
_Static_assert(offsetof(R4uFrame_002490e8, f_5c) == 0x4, "R4uFrame_002490e8.f_5c");

struct R4uFrame_0024957c {
    s32 f_80;
    s32 f_7c;
    u8 f_78[72];
};
_Static_assert(offsetof(R4uFrame_0024957c, f_80) == 0x0, "R4uFrame_0024957c.f_80");
_Static_assert(offsetof(R4uFrame_0024957c, f_7c) == 0x4, "R4uFrame_0024957c.f_7c");
_Static_assert(offsetof(R4uFrame_0024957c, f_78) == 0x8, "R4uFrame_0024957c.f_78");

struct R4uFrame_00249aa0 {
    u32 f_18;
    u32 f_14;
    u32 f_10;
    u32 f_c;
    u32 f_8;
    u32 f_4;
};
_Static_assert(offsetof(R4uFrame_00249aa0, f_18) == 0x0, "R4uFrame_00249aa0.f_18");
_Static_assert(offsetof(R4uFrame_00249aa0, f_14) == 0x4, "R4uFrame_00249aa0.f_14");
_Static_assert(offsetof(R4uFrame_00249aa0, f_10) == 0x8, "R4uFrame_00249aa0.f_10");
_Static_assert(offsetof(R4uFrame_00249aa0, f_c) == 0xc, "R4uFrame_00249aa0.f_c");
_Static_assert(offsetof(R4uFrame_00249aa0, f_8) == 0x10, "R4uFrame_00249aa0.f_8");
_Static_assert(offsetof(R4uFrame_00249aa0, f_4) == 0x14, "R4uFrame_00249aa0.f_4");

struct R4uFrame_00249db8 {
    s32 f_90[16];
    u32 f_50[16];
};
_Static_assert(offsetof(R4uFrame_00249db8, f_90) == 0x0, "R4uFrame_00249db8.f_90");
_Static_assert(offsetof(R4uFrame_00249db8, f_50) == 0x40, "R4uFrame_00249db8.f_50");

struct R4uObj_002462ec_object3 {
    GT_PTR32(R4uObj_002462ec_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002462ec_object3, f_0) == 0x0, "R4uObj_002462ec_object3.f_0");
#endif

struct R4uObj_002462ec_ptr {
    GT_PTR32(R4uVt_002462ec_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002462ec_ptr, f_0) == 0x0, "R4uObj_002462ec_ptr.f_0");
#endif

struct R4uObj_00246350_object3 {
    GT_PTR32(R4uObj_00246350_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00246350_object3, f_0) == 0x0, "R4uObj_00246350_object3.f_0");
#endif

struct R4uObj_00246350_ptr {
    GT_PTR32(R4uVt_00246350_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00246350_ptr, f_0) == 0x0, "R4uObj_00246350_ptr.f_0");
#endif

struct R4uObjNest_00246960_1 {
    u8 pad_0[20];
    GT_PTR32(u8) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObjNest_00246960_1, f_14) == 0x14, "R4uObjNest_00246960_1.f_14");
#endif

struct R4uObj_00246aa4_object3 {
    GT_PTR32(R4uObj_00246aa4_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00246aa4_object3, f_0) == 0x0, "R4uObj_00246aa4_object3.f_0");
#endif

struct R4uObj_00246aa4_ptr {
    GT_PTR32(R4uVt_00246aa4_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00246aa4_ptr, f_0) == 0x0, "R4uObj_00246aa4_ptr.f_0");
#endif

struct R4uObj_00246be4_object3 {
    GT_PTR32(R4uObj_00246be4_ptr3) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00246be4_object3, f_0) == 0x0, "R4uObj_00246be4_object3.f_0");
#endif

struct R4uObj_00246be4_ptr4 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u8 pad_10[4];
    u32 f_14;
    u32 f_18;
};

_Static_assert(offsetof(R4uObj_00246be4_ptr4, f_0) == 0x0, "R4uObj_00246be4_ptr4.f_0");
_Static_assert(offsetof(R4uObj_00246be4_ptr4, f_4) == 0x4, "R4uObj_00246be4_ptr4.f_4");
_Static_assert(offsetof(R4uObj_00246be4_ptr4, f_8) == 0x8, "R4uObj_00246be4_ptr4.f_8");
_Static_assert(offsetof(R4uObj_00246be4_ptr4, f_c) == 0xc, "R4uObj_00246be4_ptr4.f_c");
_Static_assert(offsetof(R4uObj_00246be4_ptr4, f_14) == 0x14, "R4uObj_00246be4_ptr4.f_14");
_Static_assert(offsetof(R4uObj_00246be4_ptr4, f_18) == 0x18, "R4uObj_00246be4_ptr4.f_18");

struct R4uObj_00246be4_ptr2 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
};

_Static_assert(offsetof(R4uObj_00246be4_ptr2, f_0) == 0x0, "R4uObj_00246be4_ptr2.f_0");
_Static_assert(offsetof(R4uObj_00246be4_ptr2, f_4) == 0x4, "R4uObj_00246be4_ptr2.f_4");
_Static_assert(offsetof(R4uObj_00246be4_ptr2, f_8) == 0x8, "R4uObj_00246be4_ptr2.f_8");
_Static_assert(offsetof(R4uObj_00246be4_ptr2, f_c) == 0xc, "R4uObj_00246be4_ptr2.f_c");
_Static_assert(offsetof(R4uObj_00246be4_ptr2, f_10) == 0x10, "R4uObj_00246be4_ptr2.f_10");
_Static_assert(offsetof(R4uObj_00246be4_ptr2, f_14) == 0x14, "R4uObj_00246be4_ptr2.f_14");
_Static_assert(offsetof(R4uObj_00246be4_ptr2, f_18) == 0x18, "R4uObj_00246be4_ptr2.f_18");

struct R4uObj_00246be4_ptr3 {
    GT_PTR32(R4uVt_00246be4_ptr3) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00246be4_ptr3, f_0) == 0x0, "R4uObj_00246be4_ptr3.f_0");
#endif

struct R4uObj_00246e9c_object3 {
    GT_PTR32(R4uObj_00246e9c_ptr2) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00246e9c_object3, f_0) == 0x0, "R4uObj_00246e9c_object3.f_0");
#endif

struct R4uObj_00246e9c_ptr3 {
    s32 f_0;
    s32 f_4;
    s32 f_8;
    s32 f_c;
    u8 pad_10[4];
    s32 f_14;
    s32 f_18;
};

_Static_assert(offsetof(R4uObj_00246e9c_ptr3, f_0) == 0x0, "R4uObj_00246e9c_ptr3.f_0");
_Static_assert(offsetof(R4uObj_00246e9c_ptr3, f_4) == 0x4, "R4uObj_00246e9c_ptr3.f_4");
_Static_assert(offsetof(R4uObj_00246e9c_ptr3, f_8) == 0x8, "R4uObj_00246e9c_ptr3.f_8");
_Static_assert(offsetof(R4uObj_00246e9c_ptr3, f_c) == 0xc, "R4uObj_00246e9c_ptr3.f_c");
_Static_assert(offsetof(R4uObj_00246e9c_ptr3, f_14) == 0x14, "R4uObj_00246e9c_ptr3.f_14");
_Static_assert(offsetof(R4uObj_00246e9c_ptr3, f_18) == 0x18, "R4uObj_00246e9c_ptr3.f_18");

struct R4uObj_00246e9c_ptr {
    s32 f_0;
    s32 f_4;
    s32 f_8;
    s32 f_c;
    s32 f_10;
    s32 f_14;
    s32 f_18;
};

_Static_assert(offsetof(R4uObj_00246e9c_ptr, f_0) == 0x0, "R4uObj_00246e9c_ptr.f_0");
_Static_assert(offsetof(R4uObj_00246e9c_ptr, f_4) == 0x4, "R4uObj_00246e9c_ptr.f_4");
_Static_assert(offsetof(R4uObj_00246e9c_ptr, f_8) == 0x8, "R4uObj_00246e9c_ptr.f_8");
_Static_assert(offsetof(R4uObj_00246e9c_ptr, f_c) == 0xc, "R4uObj_00246e9c_ptr.f_c");
_Static_assert(offsetof(R4uObj_00246e9c_ptr, f_10) == 0x10, "R4uObj_00246e9c_ptr.f_10");
_Static_assert(offsetof(R4uObj_00246e9c_ptr, f_14) == 0x14, "R4uObj_00246e9c_ptr.f_14");
_Static_assert(offsetof(R4uObj_00246e9c_ptr, f_18) == 0x18, "R4uObj_00246e9c_ptr.f_18");

struct R4uObj_00246e9c_ptr2 {
    GT_PTR32(R4uVt_00246e9c_ptr2) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00246e9c_ptr2, f_0) == 0x0, "R4uObj_00246e9c_ptr2.f_0");
#endif

struct R4uObj_00246fb4_object3 {
    GT_PTR32(R4uObj_00246fb4_ptr4) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00246fb4_object3, f_0) == 0x0, "R4uObj_00246fb4_object3.f_0");
#endif

struct R4uObj_00246fb4_ptr3 {
    s32 f_0;
    GT_PTR32(void) f_4;
    s32 f_8;
    s32 f_c;
    GT_PTR32(void) f_10;
    s32 f_14;
    s32 f_18;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00246fb4_ptr3, f_0) == 0x0, "R4uObj_00246fb4_ptr3.f_0");
_Static_assert(offsetof(R4uObj_00246fb4_ptr3, f_4) == 0x4, "R4uObj_00246fb4_ptr3.f_4");
_Static_assert(offsetof(R4uObj_00246fb4_ptr3, f_8) == 0x8, "R4uObj_00246fb4_ptr3.f_8");
_Static_assert(offsetof(R4uObj_00246fb4_ptr3, f_c) == 0xc, "R4uObj_00246fb4_ptr3.f_c");
_Static_assert(offsetof(R4uObj_00246fb4_ptr3, f_10) == 0x10, "R4uObj_00246fb4_ptr3.f_10");
_Static_assert(offsetof(R4uObj_00246fb4_ptr3, f_14) == 0x14, "R4uObj_00246fb4_ptr3.f_14");
_Static_assert(offsetof(R4uObj_00246fb4_ptr3, f_18) == 0x18, "R4uObj_00246fb4_ptr3.f_18");
#endif

struct R4uObj_00246fb4_ptr2 {
    s32 f_0;
    GT_PTR32(void) f_4;
    s32 f_8;
    s32 f_c;
    GT_PTR32(R4uObj_00246fb4_ptr4) f_10;
    s32 f_14;
    s32 f_18;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00246fb4_ptr2, f_0) == 0x0, "R4uObj_00246fb4_ptr2.f_0");
_Static_assert(offsetof(R4uObj_00246fb4_ptr2, f_4) == 0x4, "R4uObj_00246fb4_ptr2.f_4");
_Static_assert(offsetof(R4uObj_00246fb4_ptr2, f_8) == 0x8, "R4uObj_00246fb4_ptr2.f_8");
_Static_assert(offsetof(R4uObj_00246fb4_ptr2, f_c) == 0xc, "R4uObj_00246fb4_ptr2.f_c");
_Static_assert(offsetof(R4uObj_00246fb4_ptr2, f_10) == 0x10, "R4uObj_00246fb4_ptr2.f_10");
_Static_assert(offsetof(R4uObj_00246fb4_ptr2, f_14) == 0x14, "R4uObj_00246fb4_ptr2.f_14");
_Static_assert(offsetof(R4uObj_00246fb4_ptr2, f_18) == 0x18, "R4uObj_00246fb4_ptr2.f_18");
#endif

struct R4uObj_00246fb4_ptr4 {
    GT_PTR32(R4uVt_00246fb4_ptr4) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00246fb4_ptr4, f_0) == 0x0, "R4uObj_00246fb4_ptr4.f_0");
#endif

struct R4uObj_00247318_object3 {
    GT_PTR32(R4uObj_00247318_ptr3) f_0;
    GT_PTR32(R4uObj_00247318_ptr3) f_4;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00247318_object3, f_0) == 0x0, "R4uObj_00247318_object3.f_0");
_Static_assert(offsetof(R4uObj_00247318_object3, f_4) == 0x4, "R4uObj_00247318_object3.f_4");
#endif

struct R4uObj_00247318_ptr4 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u8 pad_10[4];
    u32 f_14;
    u32 f_18;
};

_Static_assert(offsetof(R4uObj_00247318_ptr4, f_0) == 0x0, "R4uObj_00247318_ptr4.f_0");
_Static_assert(offsetof(R4uObj_00247318_ptr4, f_4) == 0x4, "R4uObj_00247318_ptr4.f_4");
_Static_assert(offsetof(R4uObj_00247318_ptr4, f_8) == 0x8, "R4uObj_00247318_ptr4.f_8");
_Static_assert(offsetof(R4uObj_00247318_ptr4, f_c) == 0xc, "R4uObj_00247318_ptr4.f_c");
_Static_assert(offsetof(R4uObj_00247318_ptr4, f_14) == 0x14, "R4uObj_00247318_ptr4.f_14");
_Static_assert(offsetof(R4uObj_00247318_ptr4, f_18) == 0x18, "R4uObj_00247318_ptr4.f_18");

struct R4uObj_00247318_ptr2 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
};

_Static_assert(offsetof(R4uObj_00247318_ptr2, f_0) == 0x0, "R4uObj_00247318_ptr2.f_0");
_Static_assert(offsetof(R4uObj_00247318_ptr2, f_4) == 0x4, "R4uObj_00247318_ptr2.f_4");
_Static_assert(offsetof(R4uObj_00247318_ptr2, f_8) == 0x8, "R4uObj_00247318_ptr2.f_8");
_Static_assert(offsetof(R4uObj_00247318_ptr2, f_c) == 0xc, "R4uObj_00247318_ptr2.f_c");
_Static_assert(offsetof(R4uObj_00247318_ptr2, f_10) == 0x10, "R4uObj_00247318_ptr2.f_10");
_Static_assert(offsetof(R4uObj_00247318_ptr2, f_14) == 0x14, "R4uObj_00247318_ptr2.f_14");
_Static_assert(offsetof(R4uObj_00247318_ptr2, f_18) == 0x18, "R4uObj_00247318_ptr2.f_18");

struct R4uObj_00247318_ptr3 {
    GT_PTR32(R4uVt_00247318_ptr3) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00247318_ptr3, f_0) == 0x0, "R4uObj_00247318_ptr3.f_0");
#endif

struct R4uObj_002474a8_object3 {
    GT_PTR32(R4uObj_002474a8_ptr3) f_0;
    GT_PTR32(R4uObj_002474a8_ptr3) f_4;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002474a8_object3, f_0) == 0x0, "R4uObj_002474a8_object3.f_0");
_Static_assert(offsetof(R4uObj_002474a8_object3, f_4) == 0x4, "R4uObj_002474a8_object3.f_4");
#endif

struct R4uObj_002474a8_ptr4 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u8 pad_10[4];
    u32 f_14;
    u32 f_18;
};

_Static_assert(offsetof(R4uObj_002474a8_ptr4, f_0) == 0x0, "R4uObj_002474a8_ptr4.f_0");
_Static_assert(offsetof(R4uObj_002474a8_ptr4, f_4) == 0x4, "R4uObj_002474a8_ptr4.f_4");
_Static_assert(offsetof(R4uObj_002474a8_ptr4, f_8) == 0x8, "R4uObj_002474a8_ptr4.f_8");
_Static_assert(offsetof(R4uObj_002474a8_ptr4, f_c) == 0xc, "R4uObj_002474a8_ptr4.f_c");
_Static_assert(offsetof(R4uObj_002474a8_ptr4, f_14) == 0x14, "R4uObj_002474a8_ptr4.f_14");
_Static_assert(offsetof(R4uObj_002474a8_ptr4, f_18) == 0x18, "R4uObj_002474a8_ptr4.f_18");

struct R4uObj_002474a8_ptr2 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
};

_Static_assert(offsetof(R4uObj_002474a8_ptr2, f_0) == 0x0, "R4uObj_002474a8_ptr2.f_0");
_Static_assert(offsetof(R4uObj_002474a8_ptr2, f_4) == 0x4, "R4uObj_002474a8_ptr2.f_4");
_Static_assert(offsetof(R4uObj_002474a8_ptr2, f_8) == 0x8, "R4uObj_002474a8_ptr2.f_8");
_Static_assert(offsetof(R4uObj_002474a8_ptr2, f_c) == 0xc, "R4uObj_002474a8_ptr2.f_c");
_Static_assert(offsetof(R4uObj_002474a8_ptr2, f_10) == 0x10, "R4uObj_002474a8_ptr2.f_10");
_Static_assert(offsetof(R4uObj_002474a8_ptr2, f_14) == 0x14, "R4uObj_002474a8_ptr2.f_14");
_Static_assert(offsetof(R4uObj_002474a8_ptr2, f_18) == 0x18, "R4uObj_002474a8_ptr2.f_18");

struct R4uObj_002474a8_ptr3 {
    GT_PTR32(R4uVt_002474a8_ptr3) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002474a8_ptr3, f_0) == 0x0, "R4uObj_002474a8_ptr3.f_0");
#endif

struct R4uObj_00247638_object3 {
    GT_PTR32(R4uObj_00247638_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00247638_object3, f_0) == 0x0, "R4uObj_00247638_object3.f_0");
#endif

struct R4uObj_00247638_ptr {
    GT_PTR32(R4uVt_00247638_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00247638_ptr, f_0) == 0x0, "R4uObj_00247638_ptr.f_0");
#endif

struct R4uObj_00247700_object3 {
    GT_PTR32(R4uObj_00247700_ptr) f_0;
    GT_PTR32(R4uObj_00247700_ptr) f_4;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00247700_object3, f_0) == 0x0, "R4uObj_00247700_object3.f_0");
_Static_assert(offsetof(R4uObj_00247700_object3, f_4) == 0x4, "R4uObj_00247700_object3.f_4");
#endif

struct R4uObj_00247700_ptr {
    GT_PTR32(R4uVt_00247700_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00247700_ptr, f_0) == 0x0, "R4uObj_00247700_ptr.f_0");
#endif

struct R4uObj_00247830_object3 {
    GT_PTR32(R4uObj_00247830_ptr) f_0;
    GT_PTR32(R4uObj_00247830_ptr) f_4;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00247830_object3, f_0) == 0x0, "R4uObj_00247830_object3.f_0");
_Static_assert(offsetof(R4uObj_00247830_object3, f_4) == 0x4, "R4uObj_00247830_object3.f_4");
#endif

struct R4uObj_00247830_ptr {
    GT_PTR32(R4uVt_00247830_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00247830_ptr, f_0) == 0x0, "R4uObj_00247830_ptr.f_0");
#endif

struct R4uObj_00247940_object3 {
    GT_PTR32(R4uObj_00247940_ptr) f_0;
    GT_PTR32(R4uObj_00247940_ptr) f_4;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00247940_object3, f_0) == 0x0, "R4uObj_00247940_object3.f_0");
_Static_assert(offsetof(R4uObj_00247940_object3, f_4) == 0x4, "R4uObj_00247940_object3.f_4");
#endif

struct R4uObj_00247940_ptr {
    GT_PTR32(R4uVt_00247940_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00247940_ptr, f_0) == 0x0, "R4uObj_00247940_ptr.f_0");
#endif

struct R4uObj_00247a50_object3 {
    union {
        u32 f_0;
        GT_PTR32(void) f_0_ptr;
    };
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00247a50_object3, f_0) == 0x0, "R4uObj_00247a50_object3.f_0");
#endif

struct R4uObj_00247a50_ptr {
    GT_PTR32(R4uVt_00247a50_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00247a50_ptr, f_0) == 0x0, "R4uObj_00247a50_ptr.f_0");
#endif

struct R4uObj_00247bc0_object3 {
    union {
        u32 f_0;
        GT_PTR32(void) f_0_ptr;
    };
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00247bc0_object3, f_0) == 0x0, "R4uObj_00247bc0_object3.f_0");
#endif

struct R4uObj_00247bc0_ptr {
    GT_PTR32(R4uVt_00247bc0_ptr) f_0;
    s32 f_4;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00247bc0_ptr, f_0) == 0x0, "R4uObj_00247bc0_ptr.f_0");
_Static_assert(offsetof(R4uObj_00247bc0_ptr, f_4) == 0x4, "R4uObj_00247bc0_ptr.f_4");
#endif

struct R4uObj_00247bc0_ptr2 {
    GT_PTR32(R4uVt_00247bc0_ptr2) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00247bc0_ptr2, f_0) == 0x0, "R4uObj_00247bc0_ptr2.f_0");
#endif

struct R4uObj_00247cf0_object3 {
    GT_PTR32(R4uObj_00247cf0_ptr2) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00247cf0_object3, f_0) == 0x0, "R4uObj_00247cf0_object3.f_0");
#endif

struct R4uObj_00247cf0_ptr2 {
    GT_PTR32(R4uVt_00247cf0_ptr2) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00247cf0_ptr2, f_0) == 0x0, "R4uObj_00247cf0_ptr2.f_0");
#endif

struct R4uObj_00247cf0_tmp {
    u8 pad_0[24];
    GT_PTR32(void) f_18;
    GT_PTR32(void) f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00247cf0_tmp, f_18) == 0x18, "R4uObj_00247cf0_tmp.f_18");
_Static_assert(offsetof(R4uObj_00247cf0_tmp, f_1c) == 0x1c, "R4uObj_00247cf0_tmp.f_1c");
#endif

struct R4uObj_002481e0_object3 {
    GT_PTR32(R4uObj_002481e0_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002481e0_object3, f_0) == 0x0, "R4uObj_002481e0_object3.f_0");
#endif

struct R4uObj_002481e0_ptr {
    GT_PTR32(R4uVt_002481e0_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002481e0_ptr, f_0) == 0x0, "R4uObj_002481e0_ptr.f_0");
#endif

struct R4uObj_0024840c_object3 {
    GT_PTR32(R4uObj_0024840c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024840c_object3, f_0) == 0x0, "R4uObj_0024840c_object3.f_0");
#endif

struct R4uObj_0024840c_ptr {
    GT_PTR32(R4uVt_0024840c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024840c_ptr, f_0) == 0x0, "R4uObj_0024840c_ptr.f_0");
#endif

struct R4uObj_00248580_object3 {
    GT_PTR32(R4uVt_00248580_object3) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00248580_object3, f_0) == 0x0, "R4uObj_00248580_object3.f_0");
#endif

struct R4uObj_002488d8_object3 {
    GT_PTR32(R4uObj_002488d8_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002488d8_object3, f_0) == 0x0, "R4uObj_002488d8_object3.f_0");
#endif

struct R4uObj_002488d8_ptr {
    GT_PTR32(R4uVt_002488d8_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002488d8_ptr, f_0) == 0x0, "R4uObj_002488d8_ptr.f_0");
#endif

struct R4uObj_002489a4_object3 {
    GT_PTR32(R4uObj_002489a4_ptr2) f_0;
    GT_PTR32(R4uObj_002489a4_ptr2) f_4;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002489a4_object3, f_0) == 0x0, "R4uObj_002489a4_object3.f_0");
_Static_assert(offsetof(R4uObj_002489a4_object3, f_4) == 0x4, "R4uObj_002489a4_object3.f_4");
#endif

struct R4uObj_002489a4_ptr2 {
    GT_PTR32(R4uVt_002489a4_ptr2) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002489a4_ptr2, f_0) == 0x0, "R4uObj_002489a4_ptr2.f_0");
#endif

struct R4uObjNest_002489a4_1 {
    u32 f_0;
};

_Static_assert(offsetof(R4uObjNest_002489a4_1, f_0) == 0x0, "R4uObjNest_002489a4_1.f_0");

struct R4uObj_00248d1c_value {
    u8 pad_0[120];
    GT_PTR32(void) f_78;
    u8 pad_7c[28];
    GT_PTR32(void) f_98;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00248d1c_value, f_78) == 0x78, "R4uObj_00248d1c_value.f_78");
_Static_assert(offsetof(R4uObj_00248d1c_value, f_98) == 0x98, "R4uObj_00248d1c_value.f_98");
#endif

struct R4uObj_00248e38_value {
    u8 pad_0[60];
    u32 f_3c;
};

_Static_assert(offsetof(R4uObj_00248e38_value, f_3c) == 0x3c, "R4uObj_00248e38_value.f_3c");

struct R4uObj_00248e60_value {
    u8 pad_0[64];
    u32 f_40;
};

_Static_assert(offsetof(R4uObj_00248e60_value, f_40) == 0x40, "R4uObj_00248e60_value.f_40");

struct R4uObj_00248eb4_value {
    u8 pad_0[68];
    u32 f_44;
};

_Static_assert(offsetof(R4uObj_00248eb4_value, f_44) == 0x44, "R4uObj_00248eb4_value.f_44");

struct R4uObj_00248edc_value2 {
    u8 pad_0[32];
    float f_20;
    u8 pad_24[4];
    float f_28;
    u8 pad_2c[28];
    float f_48;
    u8 pad_4c[4];
    float f_50;
};

_Static_assert(offsetof(R4uObj_00248edc_value2, f_20) == 0x20, "R4uObj_00248edc_value2.f_20");
_Static_assert(offsetof(R4uObj_00248edc_value2, f_28) == 0x28, "R4uObj_00248edc_value2.f_28");
_Static_assert(offsetof(R4uObj_00248edc_value2, f_48) == 0x48, "R4uObj_00248edc_value2.f_48");
_Static_assert(offsetof(R4uObj_00248edc_value2, f_50) == 0x50, "R4uObj_00248edc_value2.f_50");

struct R4uObj_00248f24_value2 {
    u8 pad_0[44];
    float f_2c;
    u8 pad_30[28];
    float f_4c;
    u8 pad_50[4];
    float f_54;
};

_Static_assert(offsetof(R4uObj_00248f24_value2, f_2c) == 0x2c, "R4uObj_00248f24_value2.f_2c");
_Static_assert(offsetof(R4uObj_00248f24_value2, f_4c) == 0x4c, "R4uObj_00248f24_value2.f_4c");
_Static_assert(offsetof(R4uObj_00248f24_value2, f_54) == 0x54, "R4uObj_00248f24_value2.f_54");

struct R4uObj_00248f58_value {
    u8 pad_0[88];
    u32 f_58;
};

_Static_assert(offsetof(R4uObj_00248f58_value, f_58) == 0x58, "R4uObj_00248f58_value.f_58");

struct R4uObj_00248fec_value2 {
    u8 pad_0[40];
    union {
        float f_28;
        u32 f_28_u32;
    };
    u8 pad_2c[4];
    union {
        float f_30;
        u32 f_30_u32;
    };
    float f_34;
    u8 pad_38[16];
    float f_48;
    u8 pad_4c[4];
    float f_50;
    u8 pad_54[4];
    u8 f_58;
};

_Static_assert(offsetof(R4uObj_00248fec_value2, f_28) == 0x28, "R4uObj_00248fec_value2.f_28");
_Static_assert(offsetof(R4uObj_00248fec_value2, f_30) == 0x30, "R4uObj_00248fec_value2.f_30");
_Static_assert(offsetof(R4uObj_00248fec_value2, f_34) == 0x34, "R4uObj_00248fec_value2.f_34");
_Static_assert(offsetof(R4uObj_00248fec_value2, f_48) == 0x48, "R4uObj_00248fec_value2.f_48");
_Static_assert(offsetof(R4uObj_00248fec_value2, f_50) == 0x50, "R4uObj_00248fec_value2.f_50");
_Static_assert(offsetof(R4uObj_00248fec_value2, f_58) == 0x58, "R4uObj_00248fec_value2.f_58");

struct R4uObj_002490e8_value2 {
    u8 pad_0[40];
    union {
        float f_28;
        u32 f_28_u32;
    };
    u8 pad_2c[8];
    float f_34;
    u8 pad_38[16];
    float f_48;
    u8 pad_4c[4];
    float f_50;
    u8 pad_54[4];
    u8 f_58;
};

_Static_assert(offsetof(R4uObj_002490e8_value2, f_28) == 0x28, "R4uObj_002490e8_value2.f_28");
_Static_assert(offsetof(R4uObj_002490e8_value2, f_34) == 0x34, "R4uObj_002490e8_value2.f_34");
_Static_assert(offsetof(R4uObj_002490e8_value2, f_48) == 0x48, "R4uObj_002490e8_value2.f_48");
_Static_assert(offsetof(R4uObj_002490e8_value2, f_50) == 0x50, "R4uObj_002490e8_value2.f_50");
_Static_assert(offsetof(R4uObj_002490e8_value2, f_58) == 0x58, "R4uObj_002490e8_value2.f_58");

struct R4uObj_00249300_value {
    u8 pad_0[120];
    GT_PTR32(R4uObjNest_00249300_1) f_78;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00249300_value, f_78) == 0x78, "R4uObj_00249300_value.f_78");
#endif

struct R4uObjNest_00249300_1 {
    u8 pad_0[12];
    s32 f_c;
};

_Static_assert(offsetof(R4uObjNest_00249300_1, f_c) == 0xc, "R4uObjNest_00249300_1.f_c");

struct R4uObj_00249308_value {
    u8 pad_0[120];
    GT_PTR32(R4uObj_00249308_tmp) f_78;
    u8 pad_7c[28];
    s32 f_98;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00249308_value, f_78) == 0x78, "R4uObj_00249308_value.f_78");
_Static_assert(offsetof(R4uObj_00249308_value, f_98) == 0x98, "R4uObj_00249308_value.f_98");
#endif

struct R4uObj_00249308_tmp {
    u8 pad_0[28];
    u32 f_1c;
};

_Static_assert(offsetof(R4uObj_00249308_tmp, f_1c) == 0x1c, "R4uObj_00249308_tmp.f_1c");

struct R4uObj_00249420_object {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
    u32 f_1c;
    u32 f_20;
    u32 f_24;
    u32 f_28;
    u32 f_2c;
    u32 f_30;
    u32 f_34;
    u32 f_38;
    u32 f_3c;
    u32 f_40;
    u32 f_44;
    u32 f_48;
    u32 f_4c;
    u32 f_50;
    u32 f_54;
    union {
        u32 f_58;
        u8 f_58_u8;
    };
    u32 f_5c;
    u32 f_60;
    u32 f_64;
    u32 f_68;
    u32 f_6c;
    u32 f_70;
    u32 f_74;
    u32 f_78;
    u32 f_7c;
    u32 f_80;
    u32 f_84;
    u32 f_88;
    u32 f_8c;
    u32 f_90;
    u16 f_94;
    u8 pad_96[2];
    u32 f_98;
    u32 f_9c;
    u32 f_a0;
    u32 f_a4;
};

_Static_assert(offsetof(R4uObj_00249420_object, f_0) == 0x0, "R4uObj_00249420_object.f_0");
_Static_assert(offsetof(R4uObj_00249420_object, f_4) == 0x4, "R4uObj_00249420_object.f_4");
_Static_assert(offsetof(R4uObj_00249420_object, f_8) == 0x8, "R4uObj_00249420_object.f_8");
_Static_assert(offsetof(R4uObj_00249420_object, f_c) == 0xc, "R4uObj_00249420_object.f_c");
_Static_assert(offsetof(R4uObj_00249420_object, f_10) == 0x10, "R4uObj_00249420_object.f_10");
_Static_assert(offsetof(R4uObj_00249420_object, f_14) == 0x14, "R4uObj_00249420_object.f_14");
_Static_assert(offsetof(R4uObj_00249420_object, f_18) == 0x18, "R4uObj_00249420_object.f_18");
_Static_assert(offsetof(R4uObj_00249420_object, f_1c) == 0x1c, "R4uObj_00249420_object.f_1c");
_Static_assert(offsetof(R4uObj_00249420_object, f_20) == 0x20, "R4uObj_00249420_object.f_20");
_Static_assert(offsetof(R4uObj_00249420_object, f_24) == 0x24, "R4uObj_00249420_object.f_24");
_Static_assert(offsetof(R4uObj_00249420_object, f_28) == 0x28, "R4uObj_00249420_object.f_28");
_Static_assert(offsetof(R4uObj_00249420_object, f_2c) == 0x2c, "R4uObj_00249420_object.f_2c");
_Static_assert(offsetof(R4uObj_00249420_object, f_30) == 0x30, "R4uObj_00249420_object.f_30");
_Static_assert(offsetof(R4uObj_00249420_object, f_34) == 0x34, "R4uObj_00249420_object.f_34");
_Static_assert(offsetof(R4uObj_00249420_object, f_38) == 0x38, "R4uObj_00249420_object.f_38");
_Static_assert(offsetof(R4uObj_00249420_object, f_3c) == 0x3c, "R4uObj_00249420_object.f_3c");
_Static_assert(offsetof(R4uObj_00249420_object, f_40) == 0x40, "R4uObj_00249420_object.f_40");
_Static_assert(offsetof(R4uObj_00249420_object, f_44) == 0x44, "R4uObj_00249420_object.f_44");
_Static_assert(offsetof(R4uObj_00249420_object, f_48) == 0x48, "R4uObj_00249420_object.f_48");
_Static_assert(offsetof(R4uObj_00249420_object, f_4c) == 0x4c, "R4uObj_00249420_object.f_4c");
_Static_assert(offsetof(R4uObj_00249420_object, f_50) == 0x50, "R4uObj_00249420_object.f_50");
_Static_assert(offsetof(R4uObj_00249420_object, f_54) == 0x54, "R4uObj_00249420_object.f_54");
_Static_assert(offsetof(R4uObj_00249420_object, f_58) == 0x58, "R4uObj_00249420_object.f_58");
_Static_assert(offsetof(R4uObj_00249420_object, f_5c) == 0x5c, "R4uObj_00249420_object.f_5c");
_Static_assert(offsetof(R4uObj_00249420_object, f_60) == 0x60, "R4uObj_00249420_object.f_60");
_Static_assert(offsetof(R4uObj_00249420_object, f_64) == 0x64, "R4uObj_00249420_object.f_64");
_Static_assert(offsetof(R4uObj_00249420_object, f_68) == 0x68, "R4uObj_00249420_object.f_68");
_Static_assert(offsetof(R4uObj_00249420_object, f_6c) == 0x6c, "R4uObj_00249420_object.f_6c");
_Static_assert(offsetof(R4uObj_00249420_object, f_70) == 0x70, "R4uObj_00249420_object.f_70");
_Static_assert(offsetof(R4uObj_00249420_object, f_74) == 0x74, "R4uObj_00249420_object.f_74");
_Static_assert(offsetof(R4uObj_00249420_object, f_78) == 0x78, "R4uObj_00249420_object.f_78");
_Static_assert(offsetof(R4uObj_00249420_object, f_7c) == 0x7c, "R4uObj_00249420_object.f_7c");
_Static_assert(offsetof(R4uObj_00249420_object, f_80) == 0x80, "R4uObj_00249420_object.f_80");
_Static_assert(offsetof(R4uObj_00249420_object, f_84) == 0x84, "R4uObj_00249420_object.f_84");
_Static_assert(offsetof(R4uObj_00249420_object, f_88) == 0x88, "R4uObj_00249420_object.f_88");
_Static_assert(offsetof(R4uObj_00249420_object, f_8c) == 0x8c, "R4uObj_00249420_object.f_8c");
_Static_assert(offsetof(R4uObj_00249420_object, f_90) == 0x90, "R4uObj_00249420_object.f_90");
_Static_assert(offsetof(R4uObj_00249420_object, f_94) == 0x94, "R4uObj_00249420_object.f_94");
_Static_assert(offsetof(R4uObj_00249420_object, f_98) == 0x98, "R4uObj_00249420_object.f_98");
_Static_assert(offsetof(R4uObj_00249420_object, f_9c) == 0x9c, "R4uObj_00249420_object.f_9c");
_Static_assert(offsetof(R4uObj_00249420_object, f_a0) == 0xa0, "R4uObj_00249420_object.f_a0");
_Static_assert(offsetof(R4uObj_00249420_object, f_a4) == 0xa4, "R4uObj_00249420_object.f_a4");

struct R4uObj_0024957c_value {
    u8 pad_0[32];
    union {
        float f_20;
        u32 f_20_u32;
    };
    union {
        float f_24;
        u32 f_24_u32;
    };
};

_Static_assert(offsetof(R4uObj_0024957c_value, f_20) == 0x20, "R4uObj_0024957c_value.f_20");
_Static_assert(offsetof(R4uObj_0024957c_value, f_24) == 0x24, "R4uObj_0024957c_value.f_24");

struct R4uObj_00249738_value3 {
    u8 pad_0[36];
    float f_24;
    float f_28;
    float f_2c;
    u8 pad_30[40];
    u32 f_58;
};

_Static_assert(offsetof(R4uObj_00249738_value3, f_24) == 0x24, "R4uObj_00249738_value3.f_24");
_Static_assert(offsetof(R4uObj_00249738_value3, f_28) == 0x28, "R4uObj_00249738_value3.f_28");
_Static_assert(offsetof(R4uObj_00249738_value3, f_2c) == 0x2c, "R4uObj_00249738_value3.f_2c");
_Static_assert(offsetof(R4uObj_00249738_value3, f_58) == 0x58, "R4uObj_00249738_value3.f_58");

struct R4uObj_00249764_value {
    u8 pad_0[36];
    float f_24;
    u32 f_28;
    u8 pad_2c[44];
    u32 f_58;
    u8 pad_5c[12];
    float f_68;
};

_Static_assert(offsetof(R4uObj_00249764_value, f_24) == 0x24, "R4uObj_00249764_value.f_24");
_Static_assert(offsetof(R4uObj_00249764_value, f_28) == 0x28, "R4uObj_00249764_value.f_28");
_Static_assert(offsetof(R4uObj_00249764_value, f_58) == 0x58, "R4uObj_00249764_value.f_58");
_Static_assert(offsetof(R4uObj_00249764_value, f_68) == 0x68, "R4uObj_00249764_value.f_68");

struct R4uObj_0024979c_value {
    u8 pad_0[36];
    float f_24;
    union {
        float f_28;
        u32 f_28_u32;
    };
    float f_2c;
    u8 pad_30[4];
    union {
        float f_34;
        u32 f_34_u32;
    };
    union {
        float f_38;
        u32 f_38_u32;
    };
    u32 f_3c;
    u8 pad_40[8];
    float f_48;
    float f_4c;
    float f_50;
    float f_54;
    union {
        u32 f_58;
        u8 f_58_u8;
    };
    u8 pad_5c[12];
    float f_68;
};

_Static_assert(offsetof(R4uObj_0024979c_value, f_24) == 0x24, "R4uObj_0024979c_value.f_24");
_Static_assert(offsetof(R4uObj_0024979c_value, f_28) == 0x28, "R4uObj_0024979c_value.f_28");
_Static_assert(offsetof(R4uObj_0024979c_value, f_2c) == 0x2c, "R4uObj_0024979c_value.f_2c");
_Static_assert(offsetof(R4uObj_0024979c_value, f_34) == 0x34, "R4uObj_0024979c_value.f_34");
_Static_assert(offsetof(R4uObj_0024979c_value, f_38) == 0x38, "R4uObj_0024979c_value.f_38");
_Static_assert(offsetof(R4uObj_0024979c_value, f_3c) == 0x3c, "R4uObj_0024979c_value.f_3c");
_Static_assert(offsetof(R4uObj_0024979c_value, f_48) == 0x48, "R4uObj_0024979c_value.f_48");
_Static_assert(offsetof(R4uObj_0024979c_value, f_4c) == 0x4c, "R4uObj_0024979c_value.f_4c");
_Static_assert(offsetof(R4uObj_0024979c_value, f_50) == 0x50, "R4uObj_0024979c_value.f_50");
_Static_assert(offsetof(R4uObj_0024979c_value, f_54) == 0x54, "R4uObj_0024979c_value.f_54");
_Static_assert(offsetof(R4uObj_0024979c_value, f_58) == 0x58, "R4uObj_0024979c_value.f_58");
_Static_assert(offsetof(R4uObj_0024979c_value, f_68) == 0x68, "R4uObj_0024979c_value.f_68");

struct R4uObj_002499ec_value {
    u8 pad_0[52];
    u32 f_34;
    u32 f_38;
};

_Static_assert(offsetof(R4uObj_002499ec_value, f_34) == 0x34, "R4uObj_002499ec_value.f_34");
_Static_assert(offsetof(R4uObj_002499ec_value, f_38) == 0x38, "R4uObj_002499ec_value.f_38");

struct R4uObj_00249a48_value {
    u8 pad_0[40];
    float f_28;
    u8 pad_2c[16];
    u32 f_3c;
    u8 pad_40[24];
    u32 f_58;
};

_Static_assert(offsetof(R4uObj_00249a48_value, f_28) == 0x28, "R4uObj_00249a48_value.f_28");
_Static_assert(offsetof(R4uObj_00249a48_value, f_3c) == 0x3c, "R4uObj_00249a48_value.f_3c");
_Static_assert(offsetof(R4uObj_00249a48_value, f_58) == 0x58, "R4uObj_00249a48_value.f_58");

struct R4uObj_00249aa0_value {
    u8 pad_0[40];
    u32 f_28;
    u8 pad_2c[16];
    u32 f_3c;
    u8 pad_40[24];
    u32 f_58;
};

_Static_assert(offsetof(R4uObj_00249aa0_value, f_28) == 0x28, "R4uObj_00249aa0_value.f_28");
_Static_assert(offsetof(R4uObj_00249aa0_value, f_3c) == 0x3c, "R4uObj_00249aa0_value.f_3c");
_Static_assert(offsetof(R4uObj_00249aa0_value, f_58) == 0x58, "R4uObj_00249aa0_value.f_58");

struct R4uObj_00249b18_value {
    u8 pad_0[108];
    u32 f_6c;
};

_Static_assert(offsetof(R4uObj_00249b18_value, f_6c) == 0x6c, "R4uObj_00249b18_value.f_6c");

struct R4uObj_00249c8c_value {
    u8 pad_0[7];
    s8 f_7;
    u8 pad_8[4];
    GT_PTR32(void) f_c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00249c8c_value, f_7) == 0x7, "R4uObj_00249c8c_value.f_7");
_Static_assert(offsetof(R4uObj_00249c8c_value, f_c) == 0xc, "R4uObj_00249c8c_value.f_c");
#endif

struct R4uObj_00249d0c_value {
    u8 pad_0[8];
    GT_PTR32(R4uObjNest_00249d0c_1) f_8;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00249d0c_value, f_8) == 0x8, "R4uObj_00249d0c_value.f_8");
#endif

struct R4uObjNest_00249d0c_1 {
    u8 pad_0[28];
    GT_PTR32(R4uObjNest_00249d0c_2) f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObjNest_00249d0c_1, f_1c) == 0x1c, "R4uObjNest_00249d0c_1.f_1c");
#endif

struct R4uObjNest_00249d0c_2 {
    u8 pad_0[12];
    u16 f_c;
};

_Static_assert(offsetof(R4uObjNest_00249d0c_2, f_c) == 0xc, "R4uObjNest_00249d0c_2.f_c");

struct R4uObj_00249d24_value {
    u8 pad_0[8];
    GT_PTR32(R4uObjNest_00249d24_1) f_8;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00249d24_value, f_8) == 0x8, "R4uObj_00249d24_value.f_8");
#endif

struct R4uObjNest_00249d24_1 {
    u8 pad_0[28];
    GT_PTR32(R4uObjNest_00249d24_2) f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObjNest_00249d24_1, f_1c) == 0x1c, "R4uObjNest_00249d24_1.f_1c");
#endif

struct R4uObjNest_00249d24_2 {
    u8 pad_0[14];
    u16 f_e;
};

_Static_assert(offsetof(R4uObjNest_00249d24_2, f_e) == 0xe, "R4uObjNest_00249d24_2.f_e");

struct R4uObj_00249d4c_value {
    u8 pad_0[164];
    union {
        s32 f_a4;
        u32 f_a4_u32;
    };
};

_Static_assert(offsetof(R4uObj_00249d4c_value, f_a4) == 0xa4, "R4uObj_00249d4c_value.f_a4");

struct R4uObj_00249d6c_value {
    u8 pad_0[8];
    union {
        u32 f_8;
        GT_PTR32(void) f_8_ptr;
    };
    union {
        s32 f_c;
        GT_PTR32(void) f_c_ptr;
    };
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00249d6c_value, f_8) == 0x8, "R4uObj_00249d6c_value.f_8");
_Static_assert(offsetof(R4uObj_00249d6c_value, f_c) == 0xc, "R4uObj_00249d6c_value.f_c");
#endif

struct R4uObj_00249db8_value {
    u8 pad_0[164];
    s32 f_a4;
};

_Static_assert(offsetof(R4uObj_00249db8_value, f_a4) == 0xa4, "R4uObj_00249db8_value.f_a4");

struct R4uObj_00249db8_ptr3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u8 pad_10[4];
    u32 f_14;
    u32 f_18;
};

_Static_assert(offsetof(R4uObj_00249db8_ptr3, f_0) == 0x0, "R4uObj_00249db8_ptr3.f_0");
_Static_assert(offsetof(R4uObj_00249db8_ptr3, f_4) == 0x4, "R4uObj_00249db8_ptr3.f_4");
_Static_assert(offsetof(R4uObj_00249db8_ptr3, f_8) == 0x8, "R4uObj_00249db8_ptr3.f_8");
_Static_assert(offsetof(R4uObj_00249db8_ptr3, f_c) == 0xc, "R4uObj_00249db8_ptr3.f_c");
_Static_assert(offsetof(R4uObj_00249db8_ptr3, f_14) == 0x14, "R4uObj_00249db8_ptr3.f_14");
_Static_assert(offsetof(R4uObj_00249db8_ptr3, f_18) == 0x18, "R4uObj_00249db8_ptr3.f_18");

struct R4uObj_00249db8_ptr2 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
};

_Static_assert(offsetof(R4uObj_00249db8_ptr2, f_0) == 0x0, "R4uObj_00249db8_ptr2.f_0");
_Static_assert(offsetof(R4uObj_00249db8_ptr2, f_4) == 0x4, "R4uObj_00249db8_ptr2.f_4");
_Static_assert(offsetof(R4uObj_00249db8_ptr2, f_8) == 0x8, "R4uObj_00249db8_ptr2.f_8");
_Static_assert(offsetof(R4uObj_00249db8_ptr2, f_c) == 0xc, "R4uObj_00249db8_ptr2.f_c");
_Static_assert(offsetof(R4uObj_00249db8_ptr2, f_10) == 0x10, "R4uObj_00249db8_ptr2.f_10");
_Static_assert(offsetof(R4uObj_00249db8_ptr2, f_14) == 0x14, "R4uObj_00249db8_ptr2.f_14");
_Static_assert(offsetof(R4uObj_00249db8_ptr2, f_18) == 0x18, "R4uObj_00249db8_ptr2.f_18");

struct R4uObj_00249e78_object {
    GT_PTR32(void) f_0;
    u8 pad_4[28];
    u32 f_20;
    u8 f_24;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00249e78_object, f_0) == 0x0, "R4uObj_00249e78_object.f_0");
_Static_assert(offsetof(R4uObj_00249e78_object, f_20) == 0x20, "R4uObj_00249e78_object.f_20");
_Static_assert(offsetof(R4uObj_00249e78_object, f_24) == 0x24, "R4uObj_00249e78_object.f_24");
#endif

struct R4uObj_00249ec8_object {
    GT_PTR32(void) f_0;
    u8 pad_4[28];
    u32 f_20;
    u8 f_24;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00249ec8_object, f_0) == 0x0, "R4uObj_00249ec8_object.f_0");
_Static_assert(offsetof(R4uObj_00249ec8_object, f_20) == 0x20, "R4uObj_00249ec8_object.f_20");
_Static_assert(offsetof(R4uObj_00249ec8_object, f_24) == 0x24, "R4uObj_00249ec8_object.f_24");
#endif

struct R4uObj_00249fb4_object2 {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00249fb4_object2, f_0) == 0x0, "R4uObj_00249fb4_object2.f_0");
#endif

extern s32 r4u_arrs32_004f28f0[];
extern s32 r4u_arrs32_004f2ed8[];
extern s32 r4u_callee_0030b838(void *object, void *object2, u32 value3);
extern s32 r4u_callee_0035c804(void *object, s32 value2);
extern s64 r4u_callee_0030d080(void *object);
extern s8 r4u_arrs8_004ab0f8[];
extern s8 r4u_arrs8_00570fd0[];
extern u32 r4u_arru32_0048a8a4[];
extern u32 r4u_arru32_004f28f0[];
extern u32 r4u_arru32_00565524[];
extern u32 r4u_arru32_00570fd0[];
extern u32 r4u_callee3_00381eb8(void *object, void *object2, void *object3);
extern u32 r4u_callee_00248df4(float r, float g, float b, float a);
extern u32 r4u_callee_00249db8(void *object, void *object2);
extern u32 r4u_callee_0024a58c(void *object, const s8 *object2, u32 value3);
extern u32 r4u_callee_0024a634(void *object, const s8 *object2, u32 value3, u32 value4);
extern u32 r4u_callee_002c893c(void *object);
extern u32 r4u_callee_0030afac(void *object, void *object2);
extern u32 r4u_callee_0030b06c(void *object, s8 value2);
extern u32 r4u_callee_0030b0e8(void *object, s8 value2);
extern u32 r4u_callee_0030b1f4(void *object);
extern u32 r4u_callee_0030b82c(void *object);
extern u32 r4u_callee_00316844(void);
extern u32 r4u_callee_00316c1c(void *object);
extern u32 r4u_callee_00324aa4(void *object, u32 value2, u32 value3, u32 value4, u32 value5);
extern u32 r4u_callee_0033012c(void);
extern u32 r4u_callee_00331da0(u32 value);
extern u32 r4u_callee_00332278(void);
extern u32 r4u_data_00246be4[];
extern u32 r4u_data_00246fb4[];
extern u32 r4u_data_00247cf0[];
extern u32 r4u_data_00248580[];
extern u32 r4u_data_0038603c;
extern u32 r4u_data_004f28e8;
extern u32 r4u_func_002462d4[];
extern u32 r4u_func_002462dc[];
extern u32 r4u_func_002462e4[];
extern u32 r4u_func_002462ec[];
extern u32 r4u_func_00246350[];
extern u32 r4u_func_00246960[];
extern u32 r4u_func_00246aa4[];
extern u32 r4u_func_00246e9c[];
extern u32 r4u_func_00247318[];
extern u32 r4u_func_002474a8[];
extern u32 r4u_func_00247638[];
extern u32 r4u_func_00247700[];
extern u32 r4u_func_00247830[];
extern u32 r4u_func_00247940[];
extern u32 r4u_func_00247a50[];
extern u32 r4u_func_00247bc0[];
extern u32 r4u_func_002481e0[];
extern u32 r4u_func_002482ac[];
extern u32 r4u_func_0024840c[];
extern u32 r4u_func_00248538[];
extern u32 r4u_func_0024876c[];
extern u32 r4u_func_002487b8[];
extern u32 r4u_func_00248800[];
extern u32 r4u_func_00248848[];
extern u32 r4u_func_0024888c[];
extern u32 r4u_func_002488d8[];
extern u32 sceKernelTotalFreeMemSize(void);
extern u64 r4u_callee_0030aa60(void *object);
extern u64 r4u_callee_00318e38(u8 *object);
extern GT_PTR32(u8) r4u_tbl_004ab0f4[];
extern GT_PTR32(u8) r4u_tbl_004cdef8[];
extern u8 r4u_arru8_004aafd4[];
extern u8 r4u_arru8_004aafe0[];
extern u8 r4u_arru8_004ab004[];
extern u8 r4u_arru8_004ab034[];
extern u8 r4u_arru8_004fb348[];
extern u8 r4u_arru8_00570fd0[];
extern u8 r4u_callee2_00248f24(float fvalue, void *);
extern u8 r4u_callee_00248f24(float fvalue, void *object2);
extern u8 r4u_callee_00345858(u32 *object, u32 value2);
extern u8 r4u_str_004aad38[];
extern u8 r4u_str_004aada8[];
extern u8 r4u_str_004aadb0[];
extern u8 r4u_str_004aadbc[];
extern u8 r4u_str_004aadc4[];
extern u8 r4u_str_004aaddc[];
extern u8 r4u_str_004aadec[];
extern u8 r4u_str_004aadf4[];
extern u8 r4u_str_004aae00[];
extern u8 r4u_str_004aae0c[];
extern u8 r4u_str_004aae18[];
extern u8 r4u_str_004aae24[];
extern u8 r4u_str_004aae30[];
extern u8 r4u_str_004aae40[];
extern u8 r4u_str_004aae50[];
extern u8 r4u_str_004aae58[];
extern u8 r4u_str_004aae60[];
extern u8 r4u_str_004aae70[];
extern u8 r4u_str_004aae80[];
extern u8 r4u_str_004aae90[];
extern u8 r4u_str_004aaea0[];
extern u8 r4u_str_004aaeac[];
extern u8 r4u_str_004aaeb4[];
extern u8 r4u_str_004aaebc[];
extern u8 r4u_str_004aaed8[];
extern u8 r4u_str_004aaeec[];
extern u8 r4u_str_004aaefc[];
extern u8 r4u_str_004aaf10[];
extern u8 r4u_str_004aaf20[];
extern u8 r4u_str_004aaf30[];
extern u8 r4u_str_004aaf48[];
extern u8 r4u_str_004aaf54[];
extern u8 r4u_str_004aafd8[];
extern u8 r4u_str_004aafe8[];
extern u8 r4u_str_004aaff4[];
extern u8 r4u_str_004ab00c[];
extern u8 r4u_str_004ab014[];
extern u8 r4u_str_004ab03c[];
extern u8 r4u_str_004ab044[];
extern u8 r4u_str_004ab050[];
extern u8 r4u_str_004ab05c[];
extern u8 r4u_str_004ab064[];
extern u8 r4u_str_004ab090[];
extern u8 r4u_str_004ab0dc[];
extern u8 r4u_str_004ab0e4[];
extern u8 r4u_str_004ab0ec[];
extern u8 r4u_str_004ab140[];
extern u8 r4u_str_004ab14c[];
extern void * r4u_callee2_00325e88(u32 value, void *object2, s32 value3);
extern void * r4u_callee2_0035c804(void *object, s32 value2);
extern void * r4u_callee_00248d7c(s8 *object, s32 *object2);
extern void * r4u_callee_00267be8(void *object, void *object2);
extern void * r4u_callee_00272f20(s32 *object, void *object2);
extern void * r4u_callee_0027ea5c(void);
extern void * r4u_callee_00281448(void);
extern void * r4u_callee_00325e88(u32 value, u8 *object2, s32 value3);
extern void * r4u_callee_003275e0(void *object);
extern void * r4u_callee_00332284(void);
extern void * r4u_callee_0035e344(s32 value);
extern void * r4u_callee_0036061c(u32 value);
extern void * r4u_callee_00418a2c(void *object, u8 *object2, s8 *object3, void *object4);
extern GT_PTR32(void) r4u_ptr_004f28e8;
extern void r4u_callee2_00240d9c(void *object, void *object2, void *object3, u32 value4_word);
extern void r4u_callee2_0024979c(void *object, s8 *object2, void *object3, u32 value4_word, u32 value5_word);
extern void r4u_callee2_00249d4c(void *);
extern void r4u_callee2_002579ec(s32 *object);
extern void r4u_callee2_00257a78(s32 *object, void *object2);
extern void r4u_callee2_00257ad8(s32 *object, void *object2);
extern void r4u_callee2_00281b1c(void *object, void *object2);
extern void r4u_callee2_0030ac60(void *object, void *object2);
extern void r4u_callee2_0030c204(u32 *object, u32 value2, u8 value3);
extern void r4u_callee2_00331254(void *object);
extern void r4u_callee2_00360654(s32 value);
extern void r4u_callee2_00375a88(void *object, void *object2, u32 value3);
extern void r4u_callee2_00381eb8(void *object, void *object2, void *object3);
extern void r4u_callee3_0024979c(s32 value, s8 *object2, u32 value3, u32 value4_word, u32 value5_word);
extern void r4u_callee3_00257ad8(s32 *object, s32 value2);
extern void r4u_callee_00248fcc(void *object, void *object2, u32 value3, s8 value4, u8 value5);
extern void r4u_callee_00240d9c(void *object, u32 value2, u32 value3, u32 value4_word);
extern void r4u_callee_00248d1c(void *object);
extern void r4u_callee_00248dd8(void *object, void *object2);
extern void r4u_callee_00248f6c(void *value);
extern void r4u_callee_00248f7c(void *object);
extern void r4u_callee_00248fec(float line_height, void *object, void *object2, u32 value3, u32 value4, u32 value5);
extern void r4u_callee_002490e8(float line_height, void *object, void *object2, u32 value3, u32 value4, u32 value5, u32 value6);
extern void r4u_callee_00249308(s32 value);
extern void r4u_callee_00249420(u32 *object);
extern void r4u_callee_00249764(void *object);
extern void r4u_callee_0024979c(void *object, s8 *object2, u32 value3, u32 value4_word, u32 value5_word);
extern void r4u_callee_00249d4c(s32 value);
extern void r4u_callee_00249d6c(s32 value);
extern void r4u_callee_0024c400(u32 *object);
extern void r4u_callee_0024c58c(void *object);
extern void r4u_callee_0024ca7c(u32 *object);
extern void r4u_callee_0024cab8(void *object, u32 value2);
extern void r4u_callee_0024cf50(s32 value);
extern u32 r4u_callee_002579ec(void *object);
extern void r4u_callee_00257a78(void *object, void *object2);
extern void r4u_callee_00257ab8(void *object, s32 *object2);
extern void r4u_callee_00257ad8(void *object, s32 value2);
extern void r4u_callee_00257b7c(void *object);
extern void r4u_callee_00259ee8(void *object, void *object2, u32 value3, u32 value4);
extern void r4u_callee_0025ba8c(void *object, u32 value2);
extern void r4u_callee_002692d4(void *object, void *object2);
extern void r4u_callee_0027d3f4(void *object);
extern void r4u_callee_0027f160(void *object, u64 value2);
extern void r4u_callee_00281b1c(void *object, u32 value2);
extern void r4u_callee_00294a70(void *object);
extern void r4u_callee_00294c1c(void *object, u32 value2);
extern void r4u_callee_002c8624(void *object);
extern void r4u_callee_002c86bc(void *object);
extern void r4u_callee_002c88c0(void *object, u32 value2, u32 value3);
extern void r4u_callee_002c88d8(void *object, u32 value2, void *object3);
extern void r4u_callee_002c8ab4(void *object);
extern void r4u_callee_002f371c(void *object, s32 value2);
extern void r4u_callee_002f3b0c(u32 *object, u32 value2);
extern void r4u_callee_00308e58(void *object);
extern void r4u_callee_0030ac60(u32 *object, void *object2);
extern void r4u_callee_0030af1c(u32 *object, void *object2, u32 value3, u32 value4);
extern void r4u_callee_0030b6f0(u32 *object, void *object2, u32 value3, u32 value4);
extern void r4u_callee_0030c204(void *object, void *object2, u8 value3);
extern void r4u_callee_00320db4(void *object);
extern void r4u_callee_00322b74(void *object, s32 value2, void *object3, u8 value4);
extern void r4u_callee_00323fa8(void *object);
extern void r4u_callee_00323fec(void *object);
extern void r4u_callee_0032add4(u32 *object, void *object2);
extern void r4u_callee_0032ae2c(s32 *object);
extern void r4u_callee_0032aeb8(s32 *object);
extern void r4u_callee_00331254(s32 value);
extern void r4u_callee_00332290(void *object);
extern void r4u_callee_00360654(void *object);
extern void r4u_callee_00375a88(u32 *object, u32 *object2, void *object3);
extern void r4u_callee_00378830(u32 value, void *object2);
extern void r4u_callee_0038142c(void *object, void *object2);
extern void r4u_callee_003815e0(void *object, void *object2);
extern void r4u_callee_00381eb8(void *object, s32 value2, void *object3);
extern void r4u_callee_00382fb0(u32 value, void *object2, u32 value3);
extern void r4u_callee_00384ff8(void *object);
extern void r4u_callee_0038603c(void *object, u32 *object2, void *object3);
extern void r4u_callee_00418c2c(void *object, s32 value2);
extern u32 sceKernelDelayThread(u32 value);
extern s64 sceKernelGetSystemTimeWide(void);

float r4u_io_00249d0c(R4uObj_00249d0c_value *value);
float r4u_io_00249d24(R4uObj_00249d24_value *value);
s16 *r4u_io_00249c8c(R4uObj_00249c8c_value *value, s32 value2);
s8 *r4u_io_00248d7c(s8 *object, s32 *object2);
u32 r4u_io_00248ce8(u32 value, u32 value2);
float r4u_io_00249a48(R4uObj_00249a48_value *value, void *value2);
float r4u_io_00249aa0(R4uObj_00249aa0_value *value, void *value2, u32 value3, u32 value4, u32 value5, u32 value6, u32 value7, u32 value8);
u32 r4u_io_00249db8(R4uObj_00249db8_value *value, u32 value2);
u32 r4u_io_00249fb4(u32 value, R4uObj_00249fb4_object2 *object2);
u32 r4u_io_00248edc(float fvalue, R4uObj_00248edc_value2 *value2);
u32 r4u_io_00248f24(float fvalue, R4uObj_00248f24_value2 *value2);
void fn_str_compressed_00246be4(u32 *object, s32 value2, R4uObj_00246be4_object3 *object3);
void fn_str_compressed_00246fb4(u32 *object, s32 value2, R4uObj_00246fb4_object3 *object3);
void fn_str_directory_00247cf0(s32 *object, s32 value2, R4uObj_00247cf0_object3 *object3);
void fn_str_font_logoimage_psp_bin_00249508(void);
void fn_str_hbinaryreader_00248580(u32 *object, s32 value2, R4uObj_00248580_object3 *object3);
void fn_str_libfont_prx_002493e0(s32 value, s32 value2);
void fn_str_readfile_002463a0(s32 *object);
void r4u_io_002462ec(u32 value, s32 value2, R4uObj_002462ec_object3 *object3);
u32 r4u_io_00246350(u32 value, s32 value2, R4uObj_00246350_object3 *object3);
u32 r4u_io_00246960(s32 *object);
void r4u_io_00246aa4(u32 *object, s32 value2, R4uObj_00246aa4_object3 *object3);
void r4u_io_00246e9c(u32 *object, s32 value2, R4uObj_00246e9c_object3 *object3);
void r4u_io_00247318(u32 *object, s32 value2, R4uObj_00247318_object3 *object3);
void r4u_io_002474a8(u32 *object, s32 value2, R4uObj_002474a8_object3 *object3);
void r4u_io_00247638(u32 *object, s32 value2, R4uObj_00247638_object3 *object3);
void r4u_io_00247700(u32 *object, s32 value2, R4uObj_00247700_object3 *object3);
void r4u_io_00247830(u32 *object, s32 value2, R4uObj_00247830_object3 *object3);
void r4u_io_00247940(u32 *object, s32 value2, R4uObj_00247940_object3 *object3);
void r4u_io_00247a50(u32 *object, s32 value2, R4uObj_00247a50_object3 *object3);
void r4u_io_00247bc0(u32 *object, s32 value2, R4uObj_00247bc0_object3 *object3);
void r4u_io_002481e0(u32 *object, s32 value2, R4uObj_002481e0_object3 *object3);
void r4u_io_0024840c(u32 *object, s32 value2, R4uObj_0024840c_object3 *object3);
u32 r4u_io_0024876c(u8 *object);
u32 r4u_io_002487b8(u8 *object);
u32 r4u_io_0024888c(u8 *object);
void r4u_io_002488d8(u32 *object, s32 value2, R4uObj_002488d8_object3 *object3);
void r4u_io_002489a4(u32 *object, s32 value2, R4uObj_002489a4_object3 *object3);
void r4u_io_00248d1c(R4uObj_00248d1c_value *value);
void r4u_io_00248e38(R4uObj_00248e38_value *value, float r, float g, float b, float a);
void r4u_io_00248e60(R4uObj_00248e60_value *value, float r, float g, float b, float a);
void r4u_io_00248eb4(R4uObj_00248eb4_value *value, float r, float g, float b, float a);
void r4u_io_00248f58(R4uObj_00248f58_value *value, u32 value2);
u32 r4u_io_00248fcc(void *object, const s8 *object2, u32 value3, s8 value4, u8 value5);
u32 r4u_io_00248fec(float line_height, R4uObj_00248fec_value2 *object, void *object2, u32 value3, u8 value4, u8 value5);
void r4u_io_00249300(R4uObj_00249300_value *value);
void r4u_io_00249308(R4uObj_00249308_value *value);
void r4u_io_0024937c(void);
void r4u_io_00249420(R4uObj_00249420_object *object);
void r4u_io_0024957c(R4uObj_0024957c_value *value, s8 *object2);
void r4u_io_00249738(R4uObj_00249738_value3 *value3, float fvalue, float fvalue2);
void r4u_io_00249764(R4uObj_00249764_value *value);
void r4u_io_0024979c(R4uObj_0024979c_value *value, s8 *object2, u32 value3, u32 value4_word, u32 value5_word);
void r4u_io_002499ec(R4uObj_002499ec_value *value, u32 *object2, u32 *object3, void *value4);
void r4u_io_00249b18(R4uObj_00249b18_value *value, void *value2, u32 value3);
void r4u_io_00249b50(u32 value, void *value2);
void r4u_io_00249d4c(R4uObj_00249d4c_value *value);
void r4u_io_00249d6c(R4uObj_00249d6c_value *value);
void r4u_io_00249e78(R4uObj_00249e78_object *object, u32 value2, u8 value3);
void r4u_io_00249ec8(R4uObj_00249ec8_object *object, u32 value2, u8 value3);
u32 r4u_io_00249f6c(s32 *object, s32 *object2);

#endif
