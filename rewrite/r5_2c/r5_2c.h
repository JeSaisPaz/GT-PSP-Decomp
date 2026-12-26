#ifndef R5_2C_H
#define R5_2C_H

#include "../include/gt_types.h"

static inline u8 r5_load_u8(const void *p) { u8 v; __builtin_memcpy(&v, p, 1); return v; }
static inline u16 r5_load_u16(const void *p) { u16 v; __builtin_memcpy(&v, p, 2); return v; }
static inline u32 r5_load_u32(const void *p) { u32 v; __builtin_memcpy(&v, p, 4); return v; }
static inline u64 r5_load_u64(const void *p) { u64 v; __builtin_memcpy(&v, p, 8); return v; }
static inline s8 r5_load_s8(const void *p) { s8 v; __builtin_memcpy(&v, p, 1); return v; }
static inline s16 r5_load_s16(const void *p) { s16 v; __builtin_memcpy(&v, p, 2); return v; }
static inline s32 r5_load_s32(const void *p) { s32 v; __builtin_memcpy(&v, p, 4); return v; }
static inline s64 r5_load_s64(const void *p) { s64 v; __builtin_memcpy(&v, p, 8); return v; }
static inline float r5_load_f32(const void *p) { float v; __builtin_memcpy(&v, p, 4); return v; }
static inline double r5_load_f64(const void *p) { double v; __builtin_memcpy(&v, p, 8); return v; }
static inline void *r5_load_ptr(const void *p) { GT_PTR32(void) v; __builtin_memcpy(&v, p, sizeof(v)); return GT_LOAD_P(void, v); }
static inline void r5_store_u8(void *p, u8 v) { __builtin_memcpy(p, &v, 1); }
static inline void r5_store_u16(void *p, u16 v) { __builtin_memcpy(p, &v, 2); }
static inline void r5_store_u32(void *p, u32 v) { __builtin_memcpy(p, &v, 4); }
static inline void r5_store_u64(void *p, u64 v) { __builtin_memcpy(p, &v, 8); }
static inline void r5_store_s8(void *p, s8 v) { __builtin_memcpy(p, &v, 1); }
static inline void r5_store_s16(void *p, s16 v) { __builtin_memcpy(p, &v, 2); }
static inline void r5_store_s32(void *p, s32 v) { __builtin_memcpy(p, &v, 4); }
static inline void r5_store_s64(void *p, s64 v) { __builtin_memcpy(p, &v, 8); }
static inline void r5_store_f32(void *p, float v) { __builtin_memcpy(p, &v, 4); }
static inline void r5_store_f64(void *p, double v) { __builtin_memcpy(p, &v, 8); }
static inline void r5_store_ptr(void *p, const void *v) { GT_PTR32(const void) slot; GT_STORE_P(slot, v); __builtin_memcpy(p, &slot, sizeof(slot)); }

typedef struct R5Obj_002c0050_self {
    u32 field_00;
} R5Obj_002c0050_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0050_self, field_00) == 0x0, "R5Obj_002c0050_self field_00");
#endif

typedef struct R5Obj_002c006c_other {
    s32 field_00;
} R5Obj_002c006c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c006c_other, field_00) == 0x0, "R5Obj_002c006c_other field_00");
#endif

typedef struct R5Obj_002c006c_value {
    u8 pad_d2b[0xd2b];
    u8 field_d2b;
} R5Obj_002c006c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c006c_value, field_d2b) == 0xd2b, "R5Obj_002c006c_value field_d2b");
#endif

typedef struct R5Obj_002c016c_self {
    u32 field_00;
} R5Obj_002c016c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c016c_self, field_00) == 0x0, "R5Obj_002c016c_self field_00");
#endif

typedef struct R5Obj_002c0188_self {
    u32 field_00;
    u8 field_04;
    u8 pad_08[0x3];
    u32 field_08;
    u32 field_0c;
    u32 field_10;
} R5Obj_002c0188_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0188_self, field_00) == 0x0, "R5Obj_002c0188_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0188_self, field_04) == 0x4, "R5Obj_002c0188_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0188_self, field_08) == 0x8, "R5Obj_002c0188_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0188_self, field_0c) == 0xc, "R5Obj_002c0188_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0188_self, field_10) == 0x10, "R5Obj_002c0188_self field_10");
#endif

typedef struct R5Obj_002c01f4_self {
    u32 field_00;
    u8 field_04;
    u8 pad_08[0x3];
    u32 field_08;
    u32 field_0c;
    u32 field_10;
} R5Obj_002c01f4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c01f4_self, field_00) == 0x0, "R5Obj_002c01f4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c01f4_self, field_04) == 0x4, "R5Obj_002c01f4_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c01f4_self, field_08) == 0x8, "R5Obj_002c01f4_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c01f4_self, field_0c) == 0xc, "R5Obj_002c01f4_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c01f4_self, field_10) == 0x10, "R5Obj_002c01f4_self field_10");
#endif

typedef struct R5Obj_002c0260_self {
    u32 field_00;
    u32 field_04;
} R5Obj_002c0260_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0260_self, field_00) == 0x0, "R5Obj_002c0260_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0260_self, field_04) == 0x4, "R5Obj_002c0260_self field_04");
#endif

typedef struct R5Obj_002c02fc_self {
    u32 field_00;
    u32 field_04;
} R5Obj_002c02fc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c02fc_self, field_00) == 0x0, "R5Obj_002c02fc_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c02fc_self, field_04) == 0x4, "R5Obj_002c02fc_self field_04");
#endif

typedef struct R5Obj_002c03fc_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002c03fc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c03fc_self, field_00) == 0x0, "R5Obj_002c03fc_self field_00");
#endif

typedef struct R5Obj_002c0440_value {
    u8 pad_120[0x120];
    u32 field_120;
    u32 field_124;
    u32 field_128;
    u32 field_12c;
    u32 field_130;
} R5Obj_002c0440_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0440_value, field_120) == 0x120, "R5Obj_002c0440_value field_120");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0440_value, field_124) == 0x124, "R5Obj_002c0440_value field_124");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0440_value, field_128) == 0x128, "R5Obj_002c0440_value field_128");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0440_value, field_12c) == 0x12c, "R5Obj_002c0440_value field_12c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0440_value, field_130) == 0x130, "R5Obj_002c0440_value field_130");
#endif

typedef struct R5Obj_002c0464_value {
    u8 pad_120[0x120];
    u32 field_120;
    u32 field_124;
} R5Obj_002c0464_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0464_value, field_120) == 0x120, "R5Obj_002c0464_value field_120");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0464_value, field_124) == 0x124, "R5Obj_002c0464_value field_124");
#endif

typedef struct R5Obj_002c04a0_self {
    s8 field_00;
} R5Obj_002c04a0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c04a0_self, field_00) == 0x0, "R5Obj_002c04a0_self field_00");
#endif

typedef struct R5Obj_002c04e0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002c04e0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c04e0_self, field_00) == 0x0, "R5Obj_002c04e0_self field_00");
#endif

typedef struct R5Obj_002c0540_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002c0540_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0540_self, field_00) == 0x0, "R5Obj_002c0540_self field_00");
#endif

typedef struct R5Obj_002c0570_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002c0570_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0570_self, field_00) == 0x0, "R5Obj_002c0570_self field_00");
#endif

typedef struct R5Obj_002c05b0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002c05b0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c05b0_self, field_00) == 0x0, "R5Obj_002c05b0_self field_00");
#endif

typedef struct R5Obj_002c0784_count {
    u8 pad_2598[0x2598];
    u32 field_2598;
} R5Obj_002c0784_count;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0784_count, field_2598) == 0x2598, "R5Obj_002c0784_count field_2598");
#endif

typedef struct R5Obj_002c0794_extra {
    u8 pad_25b4[0x25b4];
    u8 field_25b4;
    u8 pad_25e4[0x2f];
    s32 field_25e4;
} R5Obj_002c0794_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0794_extra, field_25b4) == 0x25b4, "R5Obj_002c0794_extra field_25b4");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0794_extra, field_25e4) == 0x25e4, "R5Obj_002c0794_extra field_25e4");
#endif

typedef struct R5Obj_002c0794_fifth {
    u32 field_00;
} R5Obj_002c0794_fifth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0794_fifth, field_00) == 0x0, "R5Obj_002c0794_fifth field_00");
#endif

typedef struct R5Obj_002c0794_fourth {
    u32 field_00;
} R5Obj_002c0794_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0794_fourth, field_00) == 0x0, "R5Obj_002c0794_fourth field_00");
#endif

typedef struct R5Obj_002c0794_third {
    u8 field_00;
} R5Obj_002c0794_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0794_third, field_00) == 0x0, "R5Obj_002c0794_third field_00");
#endif

typedef struct R5Obj_002c0850_value {
    u8 pad_25b2[0x25b2];
    s8 field_25b2;
    u8 pad_25cc[0x19];
    s32 field_25cc;
    u8 pad_25dc[0xc];
    u8 field_25dc;
} R5Obj_002c0850_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0850_value, field_25b2) == 0x25b2, "R5Obj_002c0850_value field_25b2");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0850_value, field_25cc) == 0x25cc, "R5Obj_002c0850_value field_25cc");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0850_value, field_25dc) == 0x25dc, "R5Obj_002c0850_value field_25dc");
#endif

typedef struct R5Obj_002c08d0_value {
    u8 pad_120[0x120];
    u32 field_120;
    s32 field_124;
    u32 field_128;
    union {
        u32 m_u32;
        s32 m_s32;
    } field_12c;
    union {
        u32 m_u32;
        s32 m_s32;
    } field_130;
} R5Obj_002c08d0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c08d0_value, field_120) == 0x120, "R5Obj_002c08d0_value field_120");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c08d0_value, field_124) == 0x124, "R5Obj_002c08d0_value field_124");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c08d0_value, field_128) == 0x128, "R5Obj_002c08d0_value field_128");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c08d0_value, field_12c) == 0x12c, "R5Obj_002c08d0_value field_12c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c08d0_value, field_130) == 0x130, "R5Obj_002c08d0_value field_130");
#endif

typedef struct R5Obj_002c0b78_extra {
    u8 pad_2598[0x2598];
    u32 field_2598;
    u32 field_259c;
    u32 field_25a0;
    u32 field_25a4;
    u32 field_25a8;
    u32 field_25ac;
    u8 pad_25b2[0x2];
    u8 field_25b2;
} R5Obj_002c0b78_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0b78_extra, field_2598) == 0x2598, "R5Obj_002c0b78_extra field_2598");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0b78_extra, field_259c) == 0x259c, "R5Obj_002c0b78_extra field_259c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0b78_extra, field_25a0) == 0x25a0, "R5Obj_002c0b78_extra field_25a0");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0b78_extra, field_25a4) == 0x25a4, "R5Obj_002c0b78_extra field_25a4");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0b78_extra, field_25a8) == 0x25a8, "R5Obj_002c0b78_extra field_25a8");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0b78_extra, field_25ac) == 0x25ac, "R5Obj_002c0b78_extra field_25ac");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0b78_extra, field_25b2) == 0x25b2, "R5Obj_002c0b78_extra field_25b2");
#endif

typedef struct R5Obj_002c0c24_value {
    u8 pad_10[0x10];
    s32 field_10;
    u8 pad_120[0x10c];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_120;
    s32 field_124;
} R5Obj_002c0c24_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0c24_value, field_10) == 0x10, "R5Obj_002c0c24_value field_10");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0c24_value, field_120) == 0x120, "R5Obj_002c0c24_value field_120");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0c24_value, field_124) == 0x124, "R5Obj_002c0c24_value field_124");
#endif

typedef struct R5Obj_002c0e60_extra {
    u8 pad_25a0[0x25a0];
    u32 field_25a0;
    u8 pad_25a8[0x4];
    u32 field_25a8;
    u32 field_25ac;
} R5Obj_002c0e60_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0e60_extra, field_25a0) == 0x25a0, "R5Obj_002c0e60_extra field_25a0");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0e60_extra, field_25a8) == 0x25a8, "R5Obj_002c0e60_extra field_25a8");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0e60_extra, field_25ac) == 0x25ac, "R5Obj_002c0e60_extra field_25ac");
#endif

typedef struct R5Obj_002c0ed4_extra {
    u8 pad_25a0[0x25a0];
    u32 field_25a0;
    u8 pad_25a8[0x4];
    u32 field_25a8;
    u32 field_25ac;
    u8 pad_25b1[0x1];
    union {
        u8 m_u8;
        s8 m_s8;
    } field_25b1;
    u8 field_25b2;
} R5Obj_002c0ed4_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0ed4_extra, field_25a0) == 0x25a0, "R5Obj_002c0ed4_extra field_25a0");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0ed4_extra, field_25a8) == 0x25a8, "R5Obj_002c0ed4_extra field_25a8");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0ed4_extra, field_25ac) == 0x25ac, "R5Obj_002c0ed4_extra field_25ac");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0ed4_extra, field_25b1) == 0x25b1, "R5Obj_002c0ed4_extra field_25b1");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0ed4_extra, field_25b2) == 0x25b2, "R5Obj_002c0ed4_extra field_25b2");
#endif

typedef struct R5Obj_002c0f98_value {
    u8 pad_25ac[0x25ac];
    u32 field_25ac;
    u8 pad_25b1[0x1];
    u8 field_25b1;
} R5Obj_002c0f98_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0f98_value, field_25ac) == 0x25ac, "R5Obj_002c0f98_value field_25ac");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c0f98_value, field_25b1) == 0x25b1, "R5Obj_002c0f98_value field_25b1");
#endif

typedef struct R5Obj_002c1014_value {
    u8 pad_25ac[0x25ac];
    u32 field_25ac;
    u8 pad_25b2[0x2];
    u8 field_25b2;
    u8 pad_25b8[0x5];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_25b8;
} R5Obj_002c1014_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c1014_value, field_25ac) == 0x25ac, "R5Obj_002c1014_value field_25ac");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c1014_value, field_25b2) == 0x25b2, "R5Obj_002c1014_value field_25b2");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c1014_value, field_25b8) == 0x25b8, "R5Obj_002c1014_value field_25b8");
#endif

typedef struct R5Obj_002c108c_value {
    u8 pad_25e4[0x25e4];
    s32 field_25e4;
} R5Obj_002c108c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c108c_value, field_25e4) == 0x25e4, "R5Obj_002c108c_value field_25e4");
#endif

typedef struct R5Obj_002c10dc_value {
    u8 pad_2598[0x2598];
    u32 field_2598;
    u32 field_259c;
    u32 field_25a0;
    u32 field_25a4;
    u8 pad_25b1[0x9];
    s8 field_25b1;
    u8 pad_25b3[0x1];
    s8 field_25b3;
    u8 pad_25c8[0x14];
    s32 field_25c8;
    s32 field_25cc;
    s32 field_25d0;
    s32 field_25d4;
    u8 pad_25dc[0x4];
    union {
        u8 m_u8;
        s8 m_s8;
    } field_25dc;
    u8 pad_25e0[0x3];
    u32 field_25e0;
} R5Obj_002c10dc_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c10dc_value, field_2598) == 0x2598, "R5Obj_002c10dc_value field_2598");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c10dc_value, field_259c) == 0x259c, "R5Obj_002c10dc_value field_259c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c10dc_value, field_25a0) == 0x25a0, "R5Obj_002c10dc_value field_25a0");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c10dc_value, field_25a4) == 0x25a4, "R5Obj_002c10dc_value field_25a4");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c10dc_value, field_25b1) == 0x25b1, "R5Obj_002c10dc_value field_25b1");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c10dc_value, field_25b3) == 0x25b3, "R5Obj_002c10dc_value field_25b3");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c10dc_value, field_25c8) == 0x25c8, "R5Obj_002c10dc_value field_25c8");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c10dc_value, field_25cc) == 0x25cc, "R5Obj_002c10dc_value field_25cc");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c10dc_value, field_25d0) == 0x25d0, "R5Obj_002c10dc_value field_25d0");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c10dc_value, field_25d4) == 0x25d4, "R5Obj_002c10dc_value field_25d4");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c10dc_value, field_25dc) == 0x25dc, "R5Obj_002c10dc_value field_25dc");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c10dc_value, field_25e0) == 0x25e0, "R5Obj_002c10dc_value field_25e0");
#endif

typedef struct R5Obj_002c246c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_120[0x11c];
    u32 field_120;
    u32 field_124;
    u32 field_128;
    u32 field_12c;
    u32 field_130;
} R5Obj_002c246c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c246c_self, field_00) == 0x0, "R5Obj_002c246c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c246c_self, field_120) == 0x120, "R5Obj_002c246c_self field_120");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c246c_self, field_124) == 0x124, "R5Obj_002c246c_self field_124");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c246c_self, field_128) == 0x128, "R5Obj_002c246c_self field_128");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c246c_self, field_12c) == 0x12c, "R5Obj_002c246c_self field_12c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c246c_self, field_130) == 0x130, "R5Obj_002c246c_self field_130");
#endif

typedef struct R5Obj_002c24bc_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002c24bc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c24bc_self, field_00) == 0x0, "R5Obj_002c24bc_self field_00");
#endif

typedef struct R5Obj_002c24fc_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002c24fc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c24fc_self, field_00) == 0x0, "R5Obj_002c24fc_self field_00");
#endif

typedef struct R5Obj_002c2658_self {
    u32 field_00;
    u32 field_04;
    u8 pad_2598[0x2590];
    u32 field_2598;
    u32 field_259c;
    u32 field_25a0;
    u32 field_25a4;
    u32 field_25a8;
    u32 field_25ac;
    u8 field_25b0;
    u8 pad_25b4[0x3];
    u8 field_25b4;
    u8 pad_25b8[0x3];
    u32 field_25b8;
    u32 field_25bc;
    u8 pad_25dc[0x1c];
    u8 field_25dc;
    u8 pad_25e0[0x3];
    u32 field_25e0;
    u32 field_25e4;
} R5Obj_002c2658_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2658_self, field_00) == 0x0, "R5Obj_002c2658_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2658_self, field_04) == 0x4, "R5Obj_002c2658_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2658_self, field_2598) == 0x2598, "R5Obj_002c2658_self field_2598");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2658_self, field_259c) == 0x259c, "R5Obj_002c2658_self field_259c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2658_self, field_25a0) == 0x25a0, "R5Obj_002c2658_self field_25a0");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2658_self, field_25a4) == 0x25a4, "R5Obj_002c2658_self field_25a4");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2658_self, field_25a8) == 0x25a8, "R5Obj_002c2658_self field_25a8");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2658_self, field_25ac) == 0x25ac, "R5Obj_002c2658_self field_25ac");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2658_self, field_25b0) == 0x25b0, "R5Obj_002c2658_self field_25b0");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2658_self, field_25b4) == 0x25b4, "R5Obj_002c2658_self field_25b4");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2658_self, field_25b8) == 0x25b8, "R5Obj_002c2658_self field_25b8");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2658_self, field_25bc) == 0x25bc, "R5Obj_002c2658_self field_25bc");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2658_self, field_25dc) == 0x25dc, "R5Obj_002c2658_self field_25dc");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2658_self, field_25e0) == 0x25e0, "R5Obj_002c2658_self field_25e0");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2658_self, field_25e4) == 0x25e4, "R5Obj_002c2658_self field_25e4");
#endif

typedef struct R5Obj_002c2704_self {
    u32 field_00;
    u32 field_04;
    u8 pad_2598[0x2590];
    u32 field_2598;
    u32 field_259c;
    u32 field_25a0;
    u32 field_25a4;
    u32 field_25a8;
    u32 field_25ac;
    u8 field_25b0;
    u8 pad_25b4[0x3];
    u8 field_25b4;
    u8 pad_25b8[0x3];
    u32 field_25b8;
    u32 field_25bc;
    u8 pad_25dc[0x1c];
    u8 field_25dc;
    u8 pad_25e0[0x3];
    u32 field_25e0;
    u32 field_25e4;
} R5Obj_002c2704_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2704_self, field_00) == 0x0, "R5Obj_002c2704_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2704_self, field_04) == 0x4, "R5Obj_002c2704_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2704_self, field_2598) == 0x2598, "R5Obj_002c2704_self field_2598");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2704_self, field_259c) == 0x259c, "R5Obj_002c2704_self field_259c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2704_self, field_25a0) == 0x25a0, "R5Obj_002c2704_self field_25a0");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2704_self, field_25a4) == 0x25a4, "R5Obj_002c2704_self field_25a4");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2704_self, field_25a8) == 0x25a8, "R5Obj_002c2704_self field_25a8");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2704_self, field_25ac) == 0x25ac, "R5Obj_002c2704_self field_25ac");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2704_self, field_25b0) == 0x25b0, "R5Obj_002c2704_self field_25b0");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2704_self, field_25b4) == 0x25b4, "R5Obj_002c2704_self field_25b4");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2704_self, field_25b8) == 0x25b8, "R5Obj_002c2704_self field_25b8");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2704_self, field_25bc) == 0x25bc, "R5Obj_002c2704_self field_25bc");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2704_self, field_25dc) == 0x25dc, "R5Obj_002c2704_self field_25dc");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2704_self, field_25e0) == 0x25e0, "R5Obj_002c2704_self field_25e0");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2704_self, field_25e4) == 0x25e4, "R5Obj_002c2704_self field_25e4");
#endif

typedef struct R5Obj_002c27b0_value {
    u8 pad_25b2[0x25b2];
    u8 field_25b2;
    u8 pad_25b8[0x5];
    u32 field_25b8;
} R5Obj_002c27b0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c27b0_value, field_25b2) == 0x25b2, "R5Obj_002c27b0_value field_25b2");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c27b0_value, field_25b8) == 0x25b8, "R5Obj_002c27b0_value field_25b8");
#endif

typedef struct R5Obj_002c2928_value {
    u8 pad_28[0x28];
    u8 field_28;
    u8 field_29;
    u8 pad_2c[0x2];
    u32 field_2c;
    u32 field_30;
    u32 field_34;
    u32 field_38;
    u32 field_3c;
    u32 field_40;
    u32 field_44;
} R5Obj_002c2928_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2928_value, field_28) == 0x28, "R5Obj_002c2928_value field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2928_value, field_29) == 0x29, "R5Obj_002c2928_value field_29");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2928_value, field_2c) == 0x2c, "R5Obj_002c2928_value field_2c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2928_value, field_30) == 0x30, "R5Obj_002c2928_value field_30");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2928_value, field_34) == 0x34, "R5Obj_002c2928_value field_34");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2928_value, field_38) == 0x38, "R5Obj_002c2928_value field_38");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2928_value, field_3c) == 0x3c, "R5Obj_002c2928_value field_3c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2928_value, field_40) == 0x40, "R5Obj_002c2928_value field_40");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2928_value, field_44) == 0x44, "R5Obj_002c2928_value field_44");
#endif

typedef struct R5Obj_002c2974_value {
    u8 pad_28[0x28];
    u8 field_28;
    u8 field_29;
    u8 pad_2c[0x2];
    u32 field_2c;
    u32 field_30;
    u32 field_34;
    u32 field_38;
    u32 field_3c;
    u32 field_40;
    u32 field_44;
} R5Obj_002c2974_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2974_value, field_28) == 0x28, "R5Obj_002c2974_value field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2974_value, field_29) == 0x29, "R5Obj_002c2974_value field_29");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2974_value, field_2c) == 0x2c, "R5Obj_002c2974_value field_2c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2974_value, field_30) == 0x30, "R5Obj_002c2974_value field_30");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2974_value, field_34) == 0x34, "R5Obj_002c2974_value field_34");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2974_value, field_38) == 0x38, "R5Obj_002c2974_value field_38");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2974_value, field_3c) == 0x3c, "R5Obj_002c2974_value field_3c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2974_value, field_40) == 0x40, "R5Obj_002c2974_value field_40");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2974_value, field_44) == 0x44, "R5Obj_002c2974_value field_44");
#endif

typedef struct R5Obj_002c29f4_extra {
    u8 pad_5a4[0x5a4];
    s32 field_5a4;
} R5Obj_002c29f4_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c29f4_extra, field_5a4) == 0x5a4, "R5Obj_002c29f4_extra field_5a4");
#endif

typedef struct R5Obj_002c2a10_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002c2a10_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2a10_self, field_00) == 0x0, "R5Obj_002c2a10_self field_00");
#endif

typedef struct R5Obj_002c2a70_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002c2a70_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2a70_self, field_00) == 0x0, "R5Obj_002c2a70_self field_00");
#endif

typedef struct R5Obj_002c2aa0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002c2aa0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2aa0_self, field_00) == 0x0, "R5Obj_002c2aa0_self field_00");
#endif

typedef struct R5Obj_002c2ae0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002c2ae0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2ae0_self, field_00) == 0x0, "R5Obj_002c2ae0_self field_00");
#endif

typedef struct R5Obj_002c2e68_count {
    u8 pad_550[0x550];
    u32 field_550;
} R5Obj_002c2e68_count;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2e68_count, field_550) == 0x550, "R5Obj_002c2e68_count field_550");
#endif

typedef struct R5Obj_002c2e78_extra {
    u8 pad_569[0x569];
    u8 field_569;
    u8 pad_5a8[0x3e];
    s32 field_5a8;
    u8 pad_5b8[0xc];
    u32 field_5b8;
} R5Obj_002c2e78_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2e78_extra, field_569) == 0x569, "R5Obj_002c2e78_extra field_569");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2e78_extra, field_5a8) == 0x5a8, "R5Obj_002c2e78_extra field_5a8");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2e78_extra, field_5b8) == 0x5b8, "R5Obj_002c2e78_extra field_5b8");
#endif

typedef struct R5Obj_002c2e78_fifth {
    u32 field_00;
} R5Obj_002c2e78_fifth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2e78_fifth, field_00) == 0x0, "R5Obj_002c2e78_fifth field_00");
#endif

typedef struct R5Obj_002c2e78_fourth {
    u32 field_00;
} R5Obj_002c2e78_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2e78_fourth, field_00) == 0x0, "R5Obj_002c2e78_fourth field_00");
#endif

typedef struct R5Obj_002c2e78_third {
    u8 field_00;
} R5Obj_002c2e78_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2e78_third, field_00) == 0x0, "R5Obj_002c2e78_third field_00");
#endif

typedef struct R5Obj_002c2f3c_extra {
    u8 pad_550[0x550];
    u32 field_550;
    u32 field_554;
    u32 field_558;
    u32 field_55c;
    u32 field_560;
    u8 pad_566[0x2];
    u8 field_566;
} R5Obj_002c2f3c_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2f3c_extra, field_550) == 0x550, "R5Obj_002c2f3c_extra field_550");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2f3c_extra, field_554) == 0x554, "R5Obj_002c2f3c_extra field_554");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2f3c_extra, field_558) == 0x558, "R5Obj_002c2f3c_extra field_558");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2f3c_extra, field_55c) == 0x55c, "R5Obj_002c2f3c_extra field_55c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2f3c_extra, field_560) == 0x560, "R5Obj_002c2f3c_extra field_560");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c2f3c_extra, field_566) == 0x566, "R5Obj_002c2f3c_extra field_566");
#endif

typedef struct R5Obj_002c31b4_self {
    u32 field_00;
    u32 field_04;
    u8 pad_550[0x548];
    u32 field_550;
    u32 field_554;
    u32 field_558;
    u32 field_55c;
    u32 field_560;
    u8 field_564;
    u8 pad_568[0x3];
    u8 field_568;
    u8 pad_56c[0x3];
    u32 field_56c;
    u32 field_570;
    u32 field_574;
    u8 pad_594[0x1c];
    u8 field_594;
    u8 pad_598[0x3];
    u32 field_598;
    u32 field_59c;
    u32 field_5a0;
    u32 field_5a4;
    u32 field_5a8;
    u32 field_5ac;
    u32 field_5b0;
    u32 field_5b4;
    u32 field_5b8;
} R5Obj_002c31b4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c31b4_self, field_00) == 0x0, "R5Obj_002c31b4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c31b4_self, field_04) == 0x4, "R5Obj_002c31b4_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c31b4_self, field_550) == 0x550, "R5Obj_002c31b4_self field_550");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c31b4_self, field_554) == 0x554, "R5Obj_002c31b4_self field_554");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c31b4_self, field_558) == 0x558, "R5Obj_002c31b4_self field_558");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c31b4_self, field_55c) == 0x55c, "R5Obj_002c31b4_self field_55c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c31b4_self, field_560) == 0x560, "R5Obj_002c31b4_self field_560");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c31b4_self, field_564) == 0x564, "R5Obj_002c31b4_self field_564");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c31b4_self, field_568) == 0x568, "R5Obj_002c31b4_self field_568");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c31b4_self, field_56c) == 0x56c, "R5Obj_002c31b4_self field_56c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c31b4_self, field_570) == 0x570, "R5Obj_002c31b4_self field_570");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c31b4_self, field_574) == 0x574, "R5Obj_002c31b4_self field_574");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c31b4_self, field_594) == 0x594, "R5Obj_002c31b4_self field_594");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c31b4_self, field_598) == 0x598, "R5Obj_002c31b4_self field_598");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c31b4_self, field_59c) == 0x59c, "R5Obj_002c31b4_self field_59c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c31b4_self, field_5a0) == 0x5a0, "R5Obj_002c31b4_self field_5a0");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c31b4_self, field_5a4) == 0x5a4, "R5Obj_002c31b4_self field_5a4");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c31b4_self, field_5a8) == 0x5a8, "R5Obj_002c31b4_self field_5a8");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c31b4_self, field_5ac) == 0x5ac, "R5Obj_002c31b4_self field_5ac");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c31b4_self, field_5b0) == 0x5b0, "R5Obj_002c31b4_self field_5b0");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c31b4_self, field_5b4) == 0x5b4, "R5Obj_002c31b4_self field_5b4");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c31b4_self, field_5b8) == 0x5b8, "R5Obj_002c31b4_self field_5b8");
#endif

typedef struct R5Obj_002c3288_self {
    u32 field_00;
    u32 field_04;
    u8 pad_550[0x548];
    u32 field_550;
    u32 field_554;
    u32 field_558;
    u32 field_55c;
    u32 field_560;
    u8 field_564;
    u8 pad_568[0x3];
    u8 field_568;
    u8 pad_56c[0x3];
    u32 field_56c;
    u32 field_570;
    u32 field_574;
    u8 pad_594[0x1c];
    u8 field_594;
    u8 pad_598[0x3];
    u32 field_598;
    u32 field_59c;
    u32 field_5a0;
    u32 field_5a4;
    u32 field_5a8;
    u32 field_5ac;
    u32 field_5b0;
    u32 field_5b4;
    u32 field_5b8;
} R5Obj_002c3288_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c3288_self, field_00) == 0x0, "R5Obj_002c3288_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c3288_self, field_04) == 0x4, "R5Obj_002c3288_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c3288_self, field_550) == 0x550, "R5Obj_002c3288_self field_550");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c3288_self, field_554) == 0x554, "R5Obj_002c3288_self field_554");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c3288_self, field_558) == 0x558, "R5Obj_002c3288_self field_558");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c3288_self, field_55c) == 0x55c, "R5Obj_002c3288_self field_55c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c3288_self, field_560) == 0x560, "R5Obj_002c3288_self field_560");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c3288_self, field_564) == 0x564, "R5Obj_002c3288_self field_564");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c3288_self, field_568) == 0x568, "R5Obj_002c3288_self field_568");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c3288_self, field_56c) == 0x56c, "R5Obj_002c3288_self field_56c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c3288_self, field_570) == 0x570, "R5Obj_002c3288_self field_570");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c3288_self, field_574) == 0x574, "R5Obj_002c3288_self field_574");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c3288_self, field_594) == 0x594, "R5Obj_002c3288_self field_594");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c3288_self, field_598) == 0x598, "R5Obj_002c3288_self field_598");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c3288_self, field_59c) == 0x59c, "R5Obj_002c3288_self field_59c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c3288_self, field_5a0) == 0x5a0, "R5Obj_002c3288_self field_5a0");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c3288_self, field_5a4) == 0x5a4, "R5Obj_002c3288_self field_5a4");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c3288_self, field_5a8) == 0x5a8, "R5Obj_002c3288_self field_5a8");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c3288_self, field_5ac) == 0x5ac, "R5Obj_002c3288_self field_5ac");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c3288_self, field_5b0) == 0x5b0, "R5Obj_002c3288_self field_5b0");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c3288_self, field_5b4) == 0x5b4, "R5Obj_002c3288_self field_5b4");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c3288_self, field_5b8) == 0x5b8, "R5Obj_002c3288_self field_5b8");
#endif

typedef struct R5Obj_002c3508_value {
    u8 pad_29[0x29];
    u8 field_29;
} R5Obj_002c3508_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c3508_value, field_29) == 0x29, "R5Obj_002c3508_value field_29");
#endif

typedef struct R5Obj_002c35f8_extra {
    u8 pad_558[0x558];
    u32 field_558;
    u32 field_55c;
    u32 field_560;
} R5Obj_002c35f8_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c35f8_extra, field_558) == 0x558, "R5Obj_002c35f8_extra field_558");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c35f8_extra, field_55c) == 0x55c, "R5Obj_002c35f8_extra field_55c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c35f8_extra, field_560) == 0x560, "R5Obj_002c35f8_extra field_560");
#endif

typedef struct R5Obj_002c366c_value {
    u8 pad_560[0x560];
    u32 field_560;
    u8 pad_565[0x1];
    u8 field_565;
} R5Obj_002c366c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c366c_value, field_560) == 0x560, "R5Obj_002c366c_value field_560");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c366c_value, field_565) == 0x565, "R5Obj_002c366c_value field_565");
#endif

typedef struct R5Obj_002c36e8_extra {
    u8 pad_558[0x558];
    u32 field_558;
    u32 field_55c;
    u32 field_560;
    u8 pad_565[0x1];
    s8 field_565;
} R5Obj_002c36e8_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c36e8_extra, field_558) == 0x558, "R5Obj_002c36e8_extra field_558");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c36e8_extra, field_55c) == 0x55c, "R5Obj_002c36e8_extra field_55c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c36e8_extra, field_560) == 0x560, "R5Obj_002c36e8_extra field_560");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c36e8_extra, field_565) == 0x565, "R5Obj_002c36e8_extra field_565");
#endif

typedef struct R5Obj_002c37b0_value {
    u8 pad_560[0x560];
    u32 field_560;
    u8 pad_566[0x2];
    u8 field_566;
    u8 pad_56c[0x5];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_56c;
    u8 pad_5a4[0x34];
    u32 field_5a4;
} R5Obj_002c37b0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c37b0_value, field_560) == 0x560, "R5Obj_002c37b0_value field_560");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c37b0_value, field_566) == 0x566, "R5Obj_002c37b0_value field_566");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c37b0_value, field_56c) == 0x56c, "R5Obj_002c37b0_value field_56c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c37b0_value, field_5a4) == 0x5a4, "R5Obj_002c37b0_value field_5a4");
#endif

typedef struct R5Obj_002c3820_self {
    u32 field_00;
    u32 field_04;
} R5Obj_002c3820_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c3820_self, field_00) == 0x0, "R5Obj_002c3820_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c3820_self, field_04) == 0x4, "R5Obj_002c3820_self field_04");
#endif

typedef struct R5Obj_002c393c_value {
    u8 pad_5a8[0x5a8];
    s32 field_5a8;
    u8 pad_5b0[0x4];
    s32 field_5b0;
    s32 field_5b4;
    s32 field_5b8;
} R5Obj_002c393c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c393c_value, field_5a8) == 0x5a8, "R5Obj_002c393c_value field_5a8");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c393c_value, field_5b0) == 0x5b0, "R5Obj_002c393c_value field_5b0");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c393c_value, field_5b4) == 0x5b4, "R5Obj_002c393c_value field_5b4");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c393c_value, field_5b8) == 0x5b8, "R5Obj_002c393c_value field_5b8");
#endif

typedef struct R5Obj_002c39b0_self {
    u32 field_00;
    u32 field_04;
} R5Obj_002c39b0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c39b0_self, field_00) == 0x0, "R5Obj_002c39b0_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c39b0_self, field_04) == 0x4, "R5Obj_002c39b0_self field_04");
#endif

typedef struct R5Obj_002c3e5c_value {
    u8 pad_566[0x566];
    s8 field_566;
    u8 pad_584[0x1d];
    s32 field_584;
    u8 pad_594[0xc];
    u8 field_594;
} R5Obj_002c3e5c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c3e5c_value, field_566) == 0x566, "R5Obj_002c3e5c_value field_566");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c3e5c_value, field_584) == 0x584, "R5Obj_002c3e5c_value field_584");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c3e5c_value, field_594) == 0x594, "R5Obj_002c3e5c_value field_594");
#endif

typedef struct R5Obj_002c3f94_value {
    u8 pad_566[0x566];
    u8 field_566;
    u8 pad_56c[0x5];
    u32 field_56c;
} R5Obj_002c3f94_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c3f94_value, field_566) == 0x566, "R5Obj_002c3f94_value field_566");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c3f94_value, field_56c) == 0x56c, "R5Obj_002c3f94_value field_56c");
#endif

typedef struct R5Obj_002c44e4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_18[0x14];
    u32 field_18;
} R5Obj_002c44e4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c44e4_self, field_00) == 0x0, "R5Obj_002c44e4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c44e4_self, field_18) == 0x18, "R5Obj_002c44e4_self field_18");
#endif

typedef struct R5Obj_002c4518_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_18[0x14];
    u32 field_18;
} R5Obj_002c4518_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c4518_self, field_00) == 0x0, "R5Obj_002c4518_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c4518_self, field_18) == 0x18, "R5Obj_002c4518_self field_18");
#endif

typedef struct R5Obj_002c454c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_18[0x14];
    u32 field_18;
} R5Obj_002c454c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c454c_self, field_00) == 0x0, "R5Obj_002c454c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c454c_self, field_18) == 0x18, "R5Obj_002c454c_self field_18");
#endif

typedef struct R5Obj_002c458c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_18[0x14];
    u32 field_18;
} R5Obj_002c458c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c458c_self, field_00) == 0x0, "R5Obj_002c458c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c458c_self, field_18) == 0x18, "R5Obj_002c458c_self field_18");
#endif

typedef struct R5Obj_002c45dc_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002c45dc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c45dc_self, field_00) == 0x0, "R5Obj_002c45dc_self field_00");
#endif

typedef struct R5Obj_002c4bac_self {
    u32 field_00;
    u32 field_04;
} R5Obj_002c4bac_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c4bac_self, field_00) == 0x0, "R5Obj_002c4bac_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c4bac_self, field_04) == 0x4, "R5Obj_002c4bac_self field_04");
#endif

typedef struct R5Obj_002c4bdc_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002c4bdc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c4bdc_self, field_00) == 0x0, "R5Obj_002c4bdc_self field_00");
#endif

typedef struct R5Obj_002c4c4c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002c4c4c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c4c4c_self, field_00) == 0x0, "R5Obj_002c4c4c_self field_00");
#endif

typedef struct R5Obj_002c4dc8_extra {
    u8 pad_04[0x4];
    void * field_04;
} R5Obj_002c4dc8_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c4dc8_extra, field_04) == 0x4, "R5Obj_002c4dc8_extra field_04");
#endif

typedef struct R5Obj_002c4f74_extra {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002c4f74_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c4f74_extra, field_04) == 0x4, "R5Obj_002c4f74_extra field_04");
#endif

typedef struct R5Obj_002c4f74_self {
    s32 field_00;
} R5Obj_002c4f74_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c4f74_self, field_00) == 0x0, "R5Obj_002c4f74_self field_00");
#endif

typedef struct R5Obj_002c511c_flags {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002c511c_flags;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c511c_flags, field_04) == 0x4, "R5Obj_002c511c_flags field_04");
#endif

typedef struct R5Obj_002c5130_count {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002c5130_count;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c5130_count, field_04) == 0x4, "R5Obj_002c5130_count field_04");
#endif

typedef struct R5Obj_002c513c_count {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002c513c_count;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c513c_count, field_04) == 0x4, "R5Obj_002c513c_count field_04");
#endif

typedef struct R5Obj_002c51d0_value {
    u8 pad_28[0x28];
    u32 field_28;
    union {
        s32 m_s32;
        void * m_ptr;
    } field_2c;
    u32 field_30;
    u8 field_34;
    u8 field_35;
} R5Obj_002c51d0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c51d0_value, field_28) == 0x28, "R5Obj_002c51d0_value field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c51d0_value, field_2c) == 0x2c, "R5Obj_002c51d0_value field_2c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c51d0_value, field_30) == 0x30, "R5Obj_002c51d0_value field_30");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c51d0_value, field_34) == 0x34, "R5Obj_002c51d0_value field_34");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c51d0_value, field_35) == 0x35, "R5Obj_002c51d0_value field_35");
#endif

typedef struct R5Obj_002c5208_value {
    u8 pad_28[0x28];
    u32 field_28;
    union {
        s32 m_s32;
        void * m_ptr;
    } field_2c;
    u32 field_30;
    u8 field_34;
    u8 field_35;
} R5Obj_002c5208_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c5208_value, field_28) == 0x28, "R5Obj_002c5208_value field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c5208_value, field_2c) == 0x2c, "R5Obj_002c5208_value field_2c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c5208_value, field_30) == 0x30, "R5Obj_002c5208_value field_30");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c5208_value, field_34) == 0x34, "R5Obj_002c5208_value field_34");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c5208_value, field_35) == 0x35, "R5Obj_002c5208_value field_35");
#endif

typedef struct R5Obj_002c5294_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002c5294_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c5294_self, field_00) == 0x0, "R5Obj_002c5294_self field_00");
#endif

typedef struct R5Obj_002c5304_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002c5304_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c5304_self, field_00) == 0x0, "R5Obj_002c5304_self field_00");
#endif

typedef struct R5Obj_002c53d0_fourth {
    s32 field_00;
} R5Obj_002c53d0_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c53d0_fourth, field_00) == 0x0, "R5Obj_002c53d0_fourth field_00");
#endif

typedef struct R5Obj_002c53d0_third {
    s32 field_00;
} R5Obj_002c53d0_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c53d0_third, field_00) == 0x0, "R5Obj_002c53d0_third field_00");
#endif

typedef struct R5Obj_002c5470_extra {
    u8 pad_04[0x4];
    u32 field_04;
} R5Obj_002c5470_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c5470_extra, field_04) == 0x4, "R5Obj_002c5470_extra field_04");
#endif

typedef struct R5Obj_002c54dc_count {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002c54dc_count;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c54dc_count, field_04) == 0x4, "R5Obj_002c54dc_count field_04");
#endif

typedef struct R5Obj_002c54e8_count {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002c54e8_count;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c54e8_count, field_04) == 0x4, "R5Obj_002c54e8_count field_04");
#endif

typedef struct R5Obj_002c54f4_count {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002c54f4_count;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c54f4_count, field_04) == 0x4, "R5Obj_002c54f4_count field_04");
#endif

typedef struct R5Obj_002c5500_count {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002c5500_count;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c5500_count, field_04) == 0x4, "R5Obj_002c5500_count field_04");
#endif

typedef struct R5Obj_002c5540_extra {
    u8 pad_04[0x4];
    void * field_04;
} R5Obj_002c5540_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c5540_extra, field_04) == 0x4, "R5Obj_002c5540_extra field_04");
#endif

typedef struct R5Obj_002c5540_self {
    s32 field_00;
} R5Obj_002c5540_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c5540_self, field_00) == 0x0, "R5Obj_002c5540_self field_00");
#endif

typedef struct R5Obj_002c5630_extra {
    u8 pad_04[0x4];
    u32 field_04;
} R5Obj_002c5630_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c5630_extra, field_04) == 0x4, "R5Obj_002c5630_extra field_04");
#endif

typedef struct R5Obj_002c563c_third {
    u32 field_00;
} R5Obj_002c563c_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c563c_third, field_00) == 0x0, "R5Obj_002c563c_third field_00");
#endif

typedef struct R5Obj_002c572c_flags {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002c572c_flags;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c572c_flags, field_04) == 0x4, "R5Obj_002c572c_flags field_04");
#endif

typedef struct R5Obj_002c572c_other {
    u8 field_00;
} R5Obj_002c572c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c572c_other, field_00) == 0x0, "R5Obj_002c572c_other field_00");
#endif

typedef struct R5Obj_002c5854_extra {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002c5854_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c5854_extra, field_04) == 0x4, "R5Obj_002c5854_extra field_04");
#endif

typedef struct R5Obj_002c5854_self {
    s32 field_00;
} R5Obj_002c5854_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c5854_self, field_00) == 0x0, "R5Obj_002c5854_self field_00");
#endif

typedef struct R5Obj_002c58c0_extra {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002c58c0_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c58c0_extra, field_04) == 0x4, "R5Obj_002c58c0_extra field_04");
#endif

typedef struct R5Obj_002c5a8c_extra {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002c5a8c_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c5a8c_extra, field_04) == 0x4, "R5Obj_002c5a8c_extra field_04");
#endif

typedef struct R5Obj_002c5b54_other {
    s32 field_00;
} R5Obj_002c5b54_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c5b54_other, field_00) == 0x0, "R5Obj_002c5b54_other field_00");
#endif

typedef struct R5Obj_002c6378_third {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002c6378_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c6378_third, field_00) == 0x0, "R5Obj_002c6378_third field_00");
#endif

typedef struct R5Obj_002c6378_value {
    u8 pad_220[0x220];
    u32 field_220;
} R5Obj_002c6378_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c6378_value, field_220) == 0x220, "R5Obj_002c6378_value field_220");
#endif

typedef struct R5Obj_002c63f4_self {
    s32 field_00;
    s32 field_04;
} R5Obj_002c63f4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c63f4_self, field_00) == 0x0, "R5Obj_002c63f4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c63f4_self, field_04) == 0x4, "R5Obj_002c63f4_self field_04");
#endif

typedef struct R5Obj_002c6438_self {
    s32 field_00;
    s32 field_04;
} R5Obj_002c6438_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c6438_self, field_00) == 0x0, "R5Obj_002c6438_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c6438_self, field_04) == 0x4, "R5Obj_002c6438_self field_04");
#endif

typedef struct R5Obj_002c6460_self {
    u32 field_00;
    u32 field_04;
} R5Obj_002c6460_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c6460_self, field_00) == 0x0, "R5Obj_002c6460_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c6460_self, field_04) == 0x4, "R5Obj_002c6460_self field_04");
#endif

typedef struct R5Obj_002c6948_self {
    s32 field_00;
} R5Obj_002c6948_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c6948_self, field_00) == 0x0, "R5Obj_002c6948_self field_00");
#endif

typedef struct R5Obj_002c6970_self {
    u32 field_00;
    union {
        u32 m_u32;
        void * m_ptr;
    } field_04;
} R5Obj_002c6970_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c6970_self, field_00) == 0x0, "R5Obj_002c6970_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c6970_self, field_04) == 0x4, "R5Obj_002c6970_self field_04");
#endif

typedef struct R5Obj_002c6d3c_extra {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002c6d3c_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c6d3c_extra, field_04) == 0x4, "R5Obj_002c6d3c_extra field_04");
#endif

typedef struct R5Obj_002c7048_self {
    u32 field_00;
    u32 field_04;
} R5Obj_002c7048_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c7048_self, field_00) == 0x0, "R5Obj_002c7048_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c7048_self, field_04) == 0x4, "R5Obj_002c7048_self field_04");
#endif

typedef struct R5Obj_002c70d8_self {
    u32 field_00;
    u32 field_04;
} R5Obj_002c70d8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c70d8_self, field_00) == 0x0, "R5Obj_002c70d8_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c70d8_self, field_04) == 0x4, "R5Obj_002c70d8_self field_04");
#endif

typedef struct R5Obj_002c773c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_a4[0xa0];
    u8 field_a4;
} R5Obj_002c773c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c773c_self, field_00) == 0x0, "R5Obj_002c773c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c773c_self, field_a4) == 0xa4, "R5Obj_002c773c_self field_a4");
#endif

typedef struct R5Obj_002c7788_other {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
} R5Obj_002c7788_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c7788_other, field_00) == 0x0, "R5Obj_002c7788_other field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c7788_other, field_04) == 0x4, "R5Obj_002c7788_other field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c7788_other, field_08) == 0x8, "R5Obj_002c7788_other field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c7788_other, field_0c) == 0xc, "R5Obj_002c7788_other field_0c");
#endif

typedef struct R5Obj_002c7a58_self {
    s32 field_00;
} R5Obj_002c7a58_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c7a58_self, field_00) == 0x0, "R5Obj_002c7a58_self field_00");
#endif

typedef struct R5Obj_002c7bf4_self {
    u32 field_00;
} R5Obj_002c7bf4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c7bf4_self, field_00) == 0x0, "R5Obj_002c7bf4_self field_00");
#endif

typedef struct R5Obj_002c7c10_self {
    s32 field_00;
    u8 pad_a4[0xa0];
    s32 field_a4;
} R5Obj_002c7c10_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c7c10_self, field_00) == 0x0, "R5Obj_002c7c10_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c7c10_self, field_a4) == 0xa4, "R5Obj_002c7c10_self field_a4");
#endif

typedef struct R5Obj_002c7c78_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002c7c78_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c7c78_self, field_00) == 0x0, "R5Obj_002c7c78_self field_00");
#endif

typedef struct R5Obj_002c80ec_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002c80ec_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c80ec_self, field_00) == 0x0, "R5Obj_002c80ec_self field_00");
#endif

typedef struct R5Obj_002c80f4_self {
    u32 field_00;
    union {
        u32 m_u32;
        void * m_ptr;
    } field_04;
} R5Obj_002c80f4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c80f4_self, field_00) == 0x0, "R5Obj_002c80f4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c80f4_self, field_04) == 0x4, "R5Obj_002c80f4_self field_04");
#endif

typedef struct R5Obj_002c813c_self {
    u32 field_00;
    union {
        u32 m_u32;
        void * m_ptr;
    } field_04;
} R5Obj_002c813c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c813c_self, field_00) == 0x0, "R5Obj_002c813c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c813c_self, field_04) == 0x4, "R5Obj_002c813c_self field_04");
#endif

typedef struct R5Obj_002c8184_self {
    u32 field_00;
    u32 field_04;
} R5Obj_002c8184_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8184_self, field_00) == 0x0, "R5Obj_002c8184_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8184_self, field_04) == 0x4, "R5Obj_002c8184_self field_04");
#endif

typedef struct R5Obj_002c8220_self {
    u32 field_00;
    u32 field_04;
} R5Obj_002c8220_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8220_self, field_00) == 0x0, "R5Obj_002c8220_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8220_self, field_04) == 0x4, "R5Obj_002c8220_self field_04");
#endif

typedef struct R5Obj_002c82bc_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_8c[0x88];
    u8 field_8c;
    u8 pad_90[0x3];
    u32 field_90;
    u32 field_94;
} R5Obj_002c82bc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c82bc_self, field_00) == 0x0, "R5Obj_002c82bc_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c82bc_self, field_8c) == 0x8c, "R5Obj_002c82bc_self field_8c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c82bc_self, field_90) == 0x90, "R5Obj_002c82bc_self field_90");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c82bc_self, field_94) == 0x94, "R5Obj_002c82bc_self field_94");
#endif

typedef struct R5Obj_002c8624_self {
    u32 field_00;
} R5Obj_002c8624_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8624_self, field_00) == 0x0, "R5Obj_002c8624_self field_00");
#endif

typedef struct R5Obj_002c8640_self {
    s32 field_00;
    u8 pad_90[0x8c];
    s32 field_90;
} R5Obj_002c8640_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8640_self, field_00) == 0x0, "R5Obj_002c8640_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8640_self, field_90) == 0x90, "R5Obj_002c8640_self field_90");
#endif

typedef struct R5Obj_002c86b4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002c86b4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c86b4_self, field_00) == 0x0, "R5Obj_002c86b4_self field_00");
#endif

typedef struct R5Obj_002c86bc_self {
    u32 field_00;
    union {
        u32 m_u32;
        void * m_ptr;
    } field_04;
} R5Obj_002c86bc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c86bc_self, field_00) == 0x0, "R5Obj_002c86bc_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c86bc_self, field_04) == 0x4, "R5Obj_002c86bc_self field_04");
#endif

typedef struct R5Obj_002c88c0_self {
    u32 field_00;
} R5Obj_002c88c0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c88c0_self, field_00) == 0x0, "R5Obj_002c88c0_self field_00");
#endif

typedef struct R5Obj_002c88d8_self {
    u32 field_00;
} R5Obj_002c88d8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c88d8_self, field_00) == 0x0, "R5Obj_002c88d8_self field_00");
#endif

typedef struct R5Obj_002c893c_self {
    s32 field_00;
} R5Obj_002c893c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c893c_self, field_00) == 0x0, "R5Obj_002c893c_self field_00");
#endif

typedef struct R5Obj_002c89d0_self {
    u32 field_00;
    union {
        u32 m_u32;
        void * m_ptr;
    } field_04;
} R5Obj_002c89d0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c89d0_self, field_00) == 0x0, "R5Obj_002c89d0_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c89d0_self, field_04) == 0x4, "R5Obj_002c89d0_self field_04");
#endif

typedef struct R5Obj_002c8a18_self {
    u32 field_00;
    u32 field_04;
} R5Obj_002c8a18_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8a18_self, field_00) == 0x0, "R5Obj_002c8a18_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8a18_self, field_04) == 0x4, "R5Obj_002c8a18_self field_04");
#endif

typedef struct R5Obj_002c8ab4_self {
    u32 field_00;
    u32 field_04;
} R5Obj_002c8ab4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8ab4_self, field_00) == 0x0, "R5Obj_002c8ab4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8ab4_self, field_04) == 0x4, "R5Obj_002c8ab4_self field_04");
#endif

typedef struct R5Obj_002c8b50_fourth {
    u32 field_00;
} R5Obj_002c8b50_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8b50_fourth, field_00) == 0x0, "R5Obj_002c8b50_fourth field_00");
#endif

typedef struct R5Obj_002c8b50_third {
    u32 field_00;
} R5Obj_002c8b50_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8b50_third, field_00) == 0x0, "R5Obj_002c8b50_third field_00");
#endif

typedef struct R5Obj_002c8b50_value {
    u8 pad_328[0x328];
    s32 field_328;
} R5Obj_002c8b50_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8b50_value, field_328) == 0x328, "R5Obj_002c8b50_value field_328");
#endif

typedef struct R5Obj_002c8ba0_value {
    u8 pad_510[0x510];
    s32 field_510;
    u32 field_514;
    u32 field_518;
} R5Obj_002c8ba0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8ba0_value, field_510) == 0x510, "R5Obj_002c8ba0_value field_510");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8ba0_value, field_514) == 0x514, "R5Obj_002c8ba0_value field_514");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8ba0_value, field_518) == 0x518, "R5Obj_002c8ba0_value field_518");
#endif

typedef struct R5Obj_002c8cb4_value {
    u8 pad_300[0x300];
    u32 field_300;
    u8 field_304;
    u8 field_305;
    u8 field_306;
} R5Obj_002c8cb4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8cb4_value, field_300) == 0x300, "R5Obj_002c8cb4_value field_300");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8cb4_value, field_304) == 0x304, "R5Obj_002c8cb4_value field_304");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8cb4_value, field_305) == 0x305, "R5Obj_002c8cb4_value field_305");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8cb4_value, field_306) == 0x306, "R5Obj_002c8cb4_value field_306");
#endif

typedef struct R5Obj_002c8d2c_value {
    u8 pad_300[0x300];
    u32 field_300;
    u8 field_304;
    u8 field_305;
    u8 field_306;
} R5Obj_002c8d2c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8d2c_value, field_300) == 0x300, "R5Obj_002c8d2c_value field_300");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8d2c_value, field_304) == 0x304, "R5Obj_002c8d2c_value field_304");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8d2c_value, field_305) == 0x305, "R5Obj_002c8d2c_value field_305");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8d2c_value, field_306) == 0x306, "R5Obj_002c8d2c_value field_306");
#endif

typedef struct R5Obj_002c8e04_value {
    u8 pad_304[0x304];
    s8 field_304;
    u8 pad_328[0x23];
    s32 field_328;
    s32 field_32c;
    u8 pad_415[0xe5];
    s8 field_415;
    u8 pad_4e9[0xd3];
    s8 field_4e9;
} R5Obj_002c8e04_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8e04_value, field_304) == 0x304, "R5Obj_002c8e04_value field_304");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8e04_value, field_328) == 0x328, "R5Obj_002c8e04_value field_328");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8e04_value, field_32c) == 0x32c, "R5Obj_002c8e04_value field_32c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8e04_value, field_415) == 0x415, "R5Obj_002c8e04_value field_415");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8e04_value, field_4e9) == 0x4e9, "R5Obj_002c8e04_value field_4e9");
#endif

typedef struct R5Obj_002c8f00_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
    s32 field_04;
    s32 field_08;
    s32 field_0c;
    s32 field_10;
} R5Obj_002c8f00_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8f00_self, field_00) == 0x0, "R5Obj_002c8f00_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8f00_self, field_04) == 0x4, "R5Obj_002c8f00_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8f00_self, field_08) == 0x8, "R5Obj_002c8f00_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8f00_self, field_0c) == 0xc, "R5Obj_002c8f00_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8f00_self, field_10) == 0x10, "R5Obj_002c8f00_self field_10");
#endif

typedef struct R5Obj_002c8f90_value {
    u8 pad_2004[0x2004];
    u32 field_2004;
} R5Obj_002c8f90_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8f90_value, field_2004) == 0x2004, "R5Obj_002c8f90_value field_2004");
#endif

typedef struct R5Obj_002c8ff8_value {
    u8 pad_3e0[0x3e0];
    s32 field_3e0;
    u8 pad_41d[0x39];
    s8 field_41d;
} R5Obj_002c8ff8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8ff8_value, field_3e0) == 0x3e0, "R5Obj_002c8ff8_value field_3e0");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8ff8_value, field_41d) == 0x41d, "R5Obj_002c8ff8_value field_41d");
#endif

typedef struct R5Obj_002c9174_extra {
    u8 pad_32c[0x32c];
    s32 field_32c;
} R5Obj_002c9174_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c9174_extra, field_32c) == 0x32c, "R5Obj_002c9174_extra field_32c");
#endif

typedef struct R5Obj_002c91f8_value {
    u8 pad_32c[0x32c];
    s32 field_32c;
} R5Obj_002c91f8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c91f8_value, field_32c) == 0x32c, "R5Obj_002c91f8_value field_32c");
#endif

typedef struct R5Obj_002c92ec_value {
    u8 pad_32c[0x32c];
    s32 field_32c;
} R5Obj_002c92ec_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c92ec_value, field_32c) == 0x32c, "R5Obj_002c92ec_value field_32c");
#endif

typedef struct R5Obj_002c9404_extra {
    u8 pad_ac[0xac];
    s32 field_ac;
    u8 pad_e4[0x34];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_e4;
    u8 field_e8;
} R5Obj_002c9404_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c9404_extra, field_ac) == 0xac, "R5Obj_002c9404_extra field_ac");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c9404_extra, field_e4) == 0xe4, "R5Obj_002c9404_extra field_e4");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c9404_extra, field_e8) == 0xe8, "R5Obj_002c9404_extra field_e8");
#endif

typedef struct R5Obj_002c94a8_extra {
    u8 pad_e2[0xe2];
    u8 field_e2;
} R5Obj_002c94a8_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c94a8_extra, field_e2) == 0xe2, "R5Obj_002c94a8_extra field_e2");
#endif

typedef struct R5Obj_002c94f0_extra {
    u8 pad_e2[0xe2];
    union {
        u8 m_u8;
        s8 m_s8;
    } field_e2;
} R5Obj_002c94f0_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c94f0_extra, field_e2) == 0xe2, "R5Obj_002c94f0_extra field_e2");
#endif

typedef struct R5Obj_002c97f4_extra {
    u8 pad_d0[0xd0];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_d0;
    u8 field_d4;
} R5Obj_002c97f4_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c97f4_extra, field_d0) == 0xd0, "R5Obj_002c97f4_extra field_d0");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c97f4_extra, field_d4) == 0xd4, "R5Obj_002c97f4_extra field_d4");
#endif

typedef struct R5Obj_002c986c_extra {
    u8 pad_ca[0xca];
    u8 field_ca;
} R5Obj_002c986c_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c986c_extra, field_ca) == 0xca, "R5Obj_002c986c_extra field_ca");
#endif

typedef struct R5Obj_002c98b4_extra {
    u8 pad_ca[0xca];
    union {
        u8 m_u8;
        s8 m_s8;
    } field_ca;
} R5Obj_002c98b4_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c98b4_extra, field_ca) == 0xca, "R5Obj_002c98b4_extra field_ca");
#endif

typedef struct R5Obj_002c9c00_extra {
    u8 pad_e4[0xe4];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_e4;
    union {
        u32 m_u32;
        s32 m_s32;
    } field_e8;
    u8 pad_ed[0x1];
    u8 field_ed;
} R5Obj_002c9c00_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c9c00_extra, field_e4) == 0xe4, "R5Obj_002c9c00_extra field_e4");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c9c00_extra, field_e8) == 0xe8, "R5Obj_002c9c00_extra field_e8");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c9c00_extra, field_ed) == 0xed, "R5Obj_002c9c00_extra field_ed");
#endif

typedef struct R5Obj_002ca5cc_extra {
    u8 pad_a8[0xa8];
    u32 field_a8;
    u8 pad_d8[0x2c];
    u32 field_d8;
    u32 field_dc;
    u32 field_e0;
    u8 pad_ec[0x8];
    s8 field_ec;
    s8 field_ed;
} R5Obj_002ca5cc_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ca5cc_extra, field_a8) == 0xa8, "R5Obj_002ca5cc_extra field_a8");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ca5cc_extra, field_d8) == 0xd8, "R5Obj_002ca5cc_extra field_d8");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ca5cc_extra, field_dc) == 0xdc, "R5Obj_002ca5cc_extra field_dc");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ca5cc_extra, field_e0) == 0xe0, "R5Obj_002ca5cc_extra field_e0");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ca5cc_extra, field_ec) == 0xec, "R5Obj_002ca5cc_extra field_ec");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ca5cc_extra, field_ed) == 0xed, "R5Obj_002ca5cc_extra field_ed");
#endif

typedef struct R5Obj_002ca6e0_value {
    u8 pad_300[0x300];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_300;
    u8 pad_305[0x1];
    u8 field_305;
    u8 field_306;
} R5Obj_002ca6e0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ca6e0_value, field_300) == 0x300, "R5Obj_002ca6e0_value field_300");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ca6e0_value, field_305) == 0x305, "R5Obj_002ca6e0_value field_305");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ca6e0_value, field_306) == 0x306, "R5Obj_002ca6e0_value field_306");
#endif

typedef struct R5Obj_002ca768_value {
    u8 pad_304[0x304];
    u8 field_304;
} R5Obj_002ca768_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ca768_value, field_304) == 0x304, "R5Obj_002ca768_value field_304");
#endif

typedef struct R5Obj_002ca96c_extra {
    u8 pad_e4[0xe4];
    u32 field_e4;
    u8 field_e8;
} R5Obj_002ca96c_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ca96c_extra, field_e4) == 0xe4, "R5Obj_002ca96c_extra field_e4");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ca96c_extra, field_e8) == 0xe8, "R5Obj_002ca96c_extra field_e8");
#endif

typedef struct R5Obj_002caa1c_extra {
    u8 pad_d0[0xd0];
    u32 field_d0;
    u8 field_d4;
} R5Obj_002caa1c_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002caa1c_extra, field_d0) == 0xd0, "R5Obj_002caa1c_extra field_d0");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002caa1c_extra, field_d4) == 0xd4, "R5Obj_002caa1c_extra field_d4");
#endif

typedef struct R5Obj_002caa8c_extra {
    u8 pad_d8[0xd8];
    u32 field_d8;
    u8 pad_e4[0x8];
    u32 field_e4;
    u32 field_e8;
    u8 pad_ed[0x1];
    u8 field_ed;
} R5Obj_002caa8c_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002caa8c_extra, field_d8) == 0xd8, "R5Obj_002caa8c_extra field_d8");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002caa8c_extra, field_e4) == 0xe4, "R5Obj_002caa8c_extra field_e4");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002caa8c_extra, field_e8) == 0xe8, "R5Obj_002caa8c_extra field_e8");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002caa8c_extra, field_ed) == 0xed, "R5Obj_002caa8c_extra field_ed");
#endif

typedef struct R5Obj_002cb010_value {
    u8 pad_18[0x18];
    s32 field_18;
    u8 pad_f0[0xd4];
    s32 field_f0;
    u8 pad_f8[0x4];
    s32 field_f8;
    u8 pad_522[0x426];
    s8 field_522;
} R5Obj_002cb010_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cb010_value, field_18) == 0x18, "R5Obj_002cb010_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cb010_value, field_f0) == 0xf0, "R5Obj_002cb010_value field_f0");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cb010_value, field_f8) == 0xf8, "R5Obj_002cb010_value field_f8");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cb010_value, field_522) == 0x522, "R5Obj_002cb010_value field_522");
#endif

typedef struct R5Obj_002cb49c_value {
    u8 pad_10[0x10];
    s32 field_10;
    s32 field_14;
    s32 field_18;
    u32 field_1c;
    u8 pad_f8[0xd8];
    u32 field_f8;
} R5Obj_002cb49c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cb49c_value, field_10) == 0x10, "R5Obj_002cb49c_value field_10");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cb49c_value, field_14) == 0x14, "R5Obj_002cb49c_value field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cb49c_value, field_18) == 0x18, "R5Obj_002cb49c_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cb49c_value, field_1c) == 0x1c, "R5Obj_002cb49c_value field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cb49c_value, field_f8) == 0xf8, "R5Obj_002cb49c_value field_f8");
#endif

typedef struct R5Obj_002cb7ec_other {
    u32 field_00;
    u32 field_04;
} R5Obj_002cb7ec_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cb7ec_other, field_00) == 0x0, "R5Obj_002cb7ec_other field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cb7ec_other, field_04) == 0x4, "R5Obj_002cb7ec_other field_04");
#endif

typedef struct R5Obj_002cb7ec_value {
    u8 pad_0c[0xc];
    u32 field_0c;
    u32 field_10;
    union {
        u32 m_u32;
        s32 m_s32;
    } field_14;
    union {
        u32 m_u32;
        s32 m_s32;
        void * m_ptr;
    } field_18;
    s32 field_1c;
    u8 pad_f8[0xd8];
    s32 field_f8;
} R5Obj_002cb7ec_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cb7ec_value, field_0c) == 0xc, "R5Obj_002cb7ec_value field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cb7ec_value, field_10) == 0x10, "R5Obj_002cb7ec_value field_10");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cb7ec_value, field_14) == 0x14, "R5Obj_002cb7ec_value field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cb7ec_value, field_18) == 0x18, "R5Obj_002cb7ec_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cb7ec_value, field_1c) == 0x1c, "R5Obj_002cb7ec_value field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cb7ec_value, field_f8) == 0xf8, "R5Obj_002cb7ec_value field_f8");
#endif

typedef struct R5Obj_002cb920_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_0c[0x8];
    u32 field_0c;
    u8 pad_f0[0xe0];
    u32 field_f0;
    u32 field_f4;
    u32 field_f8;
} R5Obj_002cb920_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cb920_self, field_00) == 0x0, "R5Obj_002cb920_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cb920_self, field_0c) == 0xc, "R5Obj_002cb920_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cb920_self, field_f0) == 0xf0, "R5Obj_002cb920_self field_f0");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cb920_self, field_f4) == 0xf4, "R5Obj_002cb920_self field_f4");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cb920_self, field_f8) == 0xf8, "R5Obj_002cb920_self field_f8");
#endif

typedef struct R5Obj_002cba08_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_0c[0x8];
    u32 field_0c;
    u8 pad_f0[0xe0];
    u32 field_f0;
    u32 field_f4;
    u32 field_f8;
} R5Obj_002cba08_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cba08_self, field_00) == 0x0, "R5Obj_002cba08_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cba08_self, field_0c) == 0xc, "R5Obj_002cba08_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cba08_self, field_f0) == 0xf0, "R5Obj_002cba08_self field_f0");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cba08_self, field_f4) == 0xf4, "R5Obj_002cba08_self field_f4");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cba08_self, field_f8) == 0xf8, "R5Obj_002cba08_self field_f8");
#endif

typedef struct R5Obj_002cbfc4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002cbfc4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cbfc4_self, field_00) == 0x0, "R5Obj_002cbfc4_self field_00");
#endif

typedef struct R5Obj_002cbfd4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002cbfd4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cbfd4_self, field_00) == 0x0, "R5Obj_002cbfd4_self field_00");
#endif

typedef struct R5Obj_002cc018_value {
    u8 pad_60[0x60];
    u32 field_60;
} R5Obj_002cc018_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc018_value, field_60) == 0x60, "R5Obj_002cc018_value field_60");
#endif

typedef struct R5Obj_002cc058_value {
    u8 pad_60[0x60];
    s32 field_60;
} R5Obj_002cc058_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc058_value, field_60) == 0x60, "R5Obj_002cc058_value field_60");
#endif

typedef struct R5Obj_002cc23c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_60[0x5c];
    u32 field_60;
} R5Obj_002cc23c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc23c_self, field_00) == 0x0, "R5Obj_002cc23c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc23c_self, field_60) == 0x60, "R5Obj_002cc23c_self field_60");
#endif

typedef struct R5Obj_002cc280_value {
    u8 pad_60[0x60];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_60;
} R5Obj_002cc280_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc280_value, field_60) == 0x60, "R5Obj_002cc280_value field_60");
#endif

typedef struct R5Obj_002cc2c8_other {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
    u8 pad_60[0x5c];
    s32 field_60;
} R5Obj_002cc2c8_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc2c8_other, field_00) == 0x0, "R5Obj_002cc2c8_other field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc2c8_other, field_60) == 0x60, "R5Obj_002cc2c8_other field_60");
#endif

typedef struct R5Obj_002cc39c_self {
    s32 field_00;
} R5Obj_002cc39c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc39c_self, field_00) == 0x0, "R5Obj_002cc39c_self field_00");
#endif

typedef struct R5Obj_002cc3ec_self {
    u32 field_00;
    u8 field_04;
    u8 pad_08[0x3];
    u32 field_08;
    u8 field_0c;
    u8 pad_10[0x3];
    u8 field_10;
    u8 pad_414[0x403];
    u32 field_414;
    u32 field_418;
    u32 field_41c;
    u32 field_420;
    u32 field_424;
    u32 field_428;
    u32 field_42c;
    u32 field_430;
} R5Obj_002cc3ec_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc3ec_self, field_00) == 0x0, "R5Obj_002cc3ec_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc3ec_self, field_04) == 0x4, "R5Obj_002cc3ec_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc3ec_self, field_08) == 0x8, "R5Obj_002cc3ec_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc3ec_self, field_0c) == 0xc, "R5Obj_002cc3ec_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc3ec_self, field_10) == 0x10, "R5Obj_002cc3ec_self field_10");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc3ec_self, field_414) == 0x414, "R5Obj_002cc3ec_self field_414");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc3ec_self, field_418) == 0x418, "R5Obj_002cc3ec_self field_418");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc3ec_self, field_41c) == 0x41c, "R5Obj_002cc3ec_self field_41c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc3ec_self, field_420) == 0x420, "R5Obj_002cc3ec_self field_420");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc3ec_self, field_424) == 0x424, "R5Obj_002cc3ec_self field_424");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc3ec_self, field_428) == 0x428, "R5Obj_002cc3ec_self field_428");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc3ec_self, field_42c) == 0x42c, "R5Obj_002cc3ec_self field_42c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc3ec_self, field_430) == 0x430, "R5Obj_002cc3ec_self field_430");
#endif

typedef struct R5Obj_002cc4ac_self {
    u32 field_00;
    u8 field_04;
    u8 pad_08[0x3];
    u32 field_08;
    u8 field_0c;
    u8 pad_10[0x3];
    u8 field_10;
    u8 pad_414[0x403];
    u32 field_414;
    u32 field_418;
    u32 field_41c;
    u32 field_420;
    u32 field_424;
    u32 field_428;
    u32 field_42c;
    u32 field_430;
} R5Obj_002cc4ac_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc4ac_self, field_00) == 0x0, "R5Obj_002cc4ac_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc4ac_self, field_04) == 0x4, "R5Obj_002cc4ac_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc4ac_self, field_08) == 0x8, "R5Obj_002cc4ac_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc4ac_self, field_0c) == 0xc, "R5Obj_002cc4ac_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc4ac_self, field_10) == 0x10, "R5Obj_002cc4ac_self field_10");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc4ac_self, field_414) == 0x414, "R5Obj_002cc4ac_self field_414");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc4ac_self, field_418) == 0x418, "R5Obj_002cc4ac_self field_418");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc4ac_self, field_41c) == 0x41c, "R5Obj_002cc4ac_self field_41c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc4ac_self, field_420) == 0x420, "R5Obj_002cc4ac_self field_420");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc4ac_self, field_424) == 0x424, "R5Obj_002cc4ac_self field_424");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc4ac_self, field_428) == 0x428, "R5Obj_002cc4ac_self field_428");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc4ac_self, field_42c) == 0x42c, "R5Obj_002cc4ac_self field_42c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc4ac_self, field_430) == 0x430, "R5Obj_002cc4ac_self field_430");
#endif

typedef struct R5Obj_002cc700_value {
    u8 pad_360[0x360];
    u32 field_360;
    union {
        u32 m_u32;
        void * m_ptr;
    } field_364;
} R5Obj_002cc700_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc700_value, field_360) == 0x360, "R5Obj_002cc700_value field_360");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc700_value, field_364) == 0x364, "R5Obj_002cc700_value field_364");
#endif

typedef struct R5Obj_002cc75c_value {
    u8 pad_360[0x360];
    u32 field_360;
    union {
        u32 m_u32;
        void * m_ptr;
    } field_364;
} R5Obj_002cc75c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc75c_value, field_360) == 0x360, "R5Obj_002cc75c_value field_360");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002cc75c_value, field_364) == 0x364, "R5Obj_002cc75c_value field_364");
#endif

extern u8 r5_sym_004b09bc[];
extern u8 r5_sym_004b0a00[];
extern u8 r5_sym_004b0a04[];
extern u8 r5_sym_004dba88[];
extern u8 r5_sym_004fbcb0[];
extern u8 r5_sym_004fbccc[];
extern u8 r5_sym_004fbcf4[];
extern u8 r5_sym_004fbd0c[];
extern u8 r5_sym_004fbd30[];
extern u8 r5_sym_004fbd58[];
extern u8 r5_sym_004fbd70[];
extern u8 r5_sym_004fbd74[];
extern u8 r5_sym_004fbd90[];
extern u8 r5_sym_004fbd98[];
extern u8 r5_sym_004fbe40[];
extern u8 r5_sym_004fbec4[];
extern u8 r5_sym_004fbf30[];
extern u8 r5_sym_004fbf44[];
extern u8 r5_sym_004fbf58[];
extern u8 r5_sym_004fbf6c[];
extern u8 r5_sym_004fbf94[];
extern u8 r5_sym_004fbf98[];
extern u8 r5_sym_004fbf99[];
extern u8 r5_sym_004fbf9c[];
extern u8 r5_sym_004fbfa0[];
extern u8 r5_sym_004fbfc8[];
extern u8 r5_sym_004fbfe4[];
extern u8 r5_sym_004fc000[];
extern u8 r5_sym_004fc114[];
extern u8 r5_sym_004fc118[];
extern u8 r5_sym_004fc120[];
extern u8 r5_sym_004fc138[];
extern u8 r5_sym_004fc150[];
extern u8 r5_sym_004fc178[];
extern u8 r5_sym_004fc194[];
extern u8 r5_sym_004fc1b4[];
extern u8 r5_sym_004fc3e8[];
extern u8 r5_sym_004fc440[];
extern u8 r5_sym_004fc448[];
extern u8 r5_sym_004fc44c[];
extern u8 r5_sym_0053c59c[];
extern u8 r5_sym_0053c5a4[];
extern u8 r5_sym_00565170[];
extern u8 r5_sym_00573198[];
extern u8 r5_sym_005731a0[];
extern u8 r5_sym_005731a8[];
extern u8 r5_sym_005731b0[];
extern u8 r5_sym_005731b8[];
extern u8 r5_sym_005731bc[];
extern u8 r5_sym_005731c0[];
extern u8 r5_sym_005731c4[];
extern u8 r5_sym_005731d0[];
extern u8 r5_sym_00573204[];
extern u8 r5_sym_00573240[];
extern u8 r5_sym_00573248[];
extern u8 r5_sym_00573250[];
extern u8 r5_sym_00573258[];
extern u8 r5_sym_002c3edc[];
extern u8 r5_sym_002c48a0[];
extern u8 r5_sym_002bbc38[];
extern u8 r5_sym_002c2414[];
extern u8 r5_sym_002c4484[];
extern u8 r5_sym_002c4898[];
extern u8 r5_sym_002c48f4[];
extern u8 r5_sym_002c97e8[];
extern u8 r5_sym_002c9bf4[];
extern u8 r5_sym_002ca6d4[];
extern u8 r5_sym_002ca964[];
extern u8 r5_dataptr_004d2660[];
extern u8 r5_dataptr_004d2690[];
extern u8 r5_dataptr_004d26b8[];
extern u8 r5_dataptr_004d2718[];
extern u8 r5_dataptr_004d2740[];
extern u8 r5_dataptr_004d27a0[];
extern u8 r5_dataptr_004d27f0[];
extern u8 r5_dataptr_004d2890[];
extern u8 r5_dataptr_004d2940[];
extern u8 r5_dataptr_004d2a18[];
extern u8 r5_dataptr_004d2a70[];
extern u8 r5_dataptr_004d2aa0[];
extern u8 r5_dataptr_004d2af8[];
extern u8 r5_dataptr_004d2b38[];
extern u8 r5_dataptr_004d2b88[];
extern u8 r5_dataptr_004d2be8[];
extern u8 r5_dataptr_004dba84[];
extern u8 r5_str_004b074c[];
extern u8 r5_str_004b0744[];
extern u8 r5_str_004b0758[];
extern u8 r5_str_004b09e0[];
extern u8 r5_str_004b0950[];
extern u8 r5_str_004b09a4[];
extern u8 r5_str_004b09ac[];
extern u8 r5_str_004b0948[];

void r5_fn_002c0050(u8 *self, u32 extra2);
u32 r5_getter_002c006c(u8 *value, u8 *other, s32 count);
void r5_fn_002c016c(u8 *self, u32 extra2, u32 extra3);
void r5_getter_002c0188(u8 *self);
void r5_getter_002c01f4(u8 *self);
void r5_vtable_init_002c0260(u8 *self);
void r5_vtable_init_002c02fc(u8 *self);
void r5_fn_002c0398(void);
void r5_vtable_init_002c03fc(u8 *self);
void r5_getter_002c0440(u8 *value, u32 extra2, u32 extra3, u32 extra4);
void r5_getter_002c0464(u8 *value);
u8 * r5_fn_002c04a0(u8 *self, u8 *other);
void r5_vtable_init_002c04e0(u8 *self);
void r5_vtable_init_002c0540(u8 *self, u32 extra2);
void r5_vtable_init_002c0570(u8 *self, u32 extra2);
void r5_vtable_init_002c05b0(u8 *self);
void r5_fn_002c076c(void);
void r5_fn_002c0778(void);
void r5_getter_002c0784(u32 value, u32 extra, u8 *count);
void r5_fn_002c0794(u32 value, u8 *extra, u8 *third, u8 *fourth, u8 *fifth);
u32 r5_getter_002c0850(u8 *value);
s32 r5_getter_002c08d0(u8 *value, u8 *extra, s32 count);
float r5_getter_002c0b78(float value, u8 *extra);
u64 r5_fn_002c0c24(u8 *value, s32 extra, u32 count, s32 flags);
void r5_getter_002c0e60(float value, u8 *extra);
void r5_getter_002c0ed4(float value, u8 *extra);
void r5_fn_002c0f80(u32 value, s32 extra);
void r5_getter_002c0f98(u8 *value, u8 extra);
void r5_fn_002c0ff4(u32 value, s32 extra, u8 count);
void r5_getter_002c1014(u8 *value);
void r5_fn_002c108c(u8 *value, s32 extra);
void r5_getter_002c10dc(u8 *value);
void r5_vtable_init_002c246c(u8 *self);
void r5_vtable_init_002c24bc(u8 *self);
void r5_vtable_init_002c24fc(u8 *self);
void r5_fn_002c2590(u32 value, u8 *extra);
void r5_getter_002c2658(u8 *self);
void r5_getter_002c2704(u8 *self);
void r5_getter_002c27b0(u8 *value);
u8 * r5_getter_002c283c(u32 value, u32 extra, u32 count, u8 *flags, u8 kind);
void r5_getter_002c2928(u8 *value);
void r5_getter_002c2974(u8 *value);
void r5_fn_002c29c0(s32 value);
void r5_fn_002c29f4(float value, u8 *extra);
void r5_vtable_init_002c2a10(u8 *self);
void r5_vtable_init_002c2a70(u8 *self, u32 extra2);
void r5_vtable_init_002c2aa0(u8 *self, u32 extra2);
void r5_vtable_init_002c2ae0(u8 *self);
void r5_getter_002c2b24(void);
u32 r5_fn_002c2bd8(u32 value, u8 *extra);
void r5_getter_002c2d38(void);
void r5_getter_002c2e68(u32 value, u32 extra, u8 *count);
void r5_getter_002c2e78(u32 value, u8 *extra, u8 *third, u8 *fourth, u8 *fifth);
float r5_getter_002c2f3c(float value, u8 *extra);
void r5_getter_002c31b4(u8 *self);
void r5_getter_002c3288(u8 *self);
u8 r5_getter_002c3508(u8 *value);
void r5_getter_002c35f8(float value, u8 *extra);
void r5_getter_002c366c(u8 *value, u8 extra);
void r5_fn_002c36c8(u32 value, s32 extra, u8 count);
void r5_getter_002c36e8(float value, u8 *extra);
void r5_fn_002c3798(u32 value, s32 extra);
void r5_getter_002c37b0(u8 *value);
void r5_fn_002c3820(u8 *self, u32 extra2);
void r5_fn_002c3874(u32 value, u8 *extra);
void r5_fn_002c393c(u8 *value, s32 extra);
u32 r5_getter_002c39b0(u8 *self, u32 extra);
u32 r5_getter_002c3e5c(u8 *value);
void r5_getter_002c3f94(u8 *value);
u8 * r5_getter_002c400c(u32 value, u32 extra, u32 count, u32 flags, u8 *kind, u8 index);
void r5_vtable_init_002c44e4(u8 *self);
void r5_vtable_init_002c4518(u8 *self);
void r5_vtable_init_002c454c(u8 *self, u32 extra);
void r5_vtable_init_002c458c(u8 *self, u32 extra);
void r5_vtable_init_002c45dc(u8 *self);
void r5_fn_002c47e4(void);
void r5_fn_002c4880(void);
void r5_fn_002c488c(void);
void r5_fn_002c48a0(float value, u32 extra2);
void r5_fn_002c4948(u32 value, s8 extra);
void r5_fn_002c4a40(void);
void r5_fn_002c4a4c(void);
void r5_fn_002c4a58(u32 value, u32 extra2);
void r5_vtable_init_002c4af4(u32 value, u32 extra);
void r5_fn_002c4bac(u8 *self);
void r5_vtable_init_002c4bdc(u8 *self);
void r5_vtable_init_002c4c4c(u8 *self);
void r5_fn_002c4c9c(void);
void r5_fn_002c4cf0(void);
void r5_fn_002c4d20(void);
void r5_fn_002c4d84(u32 extra1, u32 extra2);
void r5_fn_002c4da4(u32 extra1, u32 extra2);
void r5_fn_002c4dc8(u32 value, u8 *extra);
void r5_fn_002c4f5c(void);
void r5_fn_002c4f68(void);
void r5_fn_002c4f74(u8 *self, u8 *extra);
u32 r5_getter_002c4fdc(u32 value, u32 extra, u32 count);
void r5_getter_002c511c(u32 value, u32 extra, u32 count, u8 *flags);
void r5_getter_002c5130(u32 value, u32 extra, u8 *count);
void r5_getter_002c513c(u32 value, u32 extra, u8 *count);
u8 * r5_fn_002c5158(u32 value);
void r5_getter_002c51d0(u8 *value);
void r5_getter_002c5208(u8 *value);
void r5_fn_002c5240(s32 value);
void r5_vtable_init_002c5294(u8 *self);
void r5_vtable_init_002c5304(u8 *self);
void r5_fn_002c5354(void);
void r5_fn_002c539c(void);
void r5_fn_002c53c0(void);
u32 r5_fn_002c53d0(u32 value, u32 extra, u8 *third, u8 *fourth);
u8 r5_getter_002c5470(u32 value, u8 *extra);
void r5_fn_002c5490(u32 extra1, u32 extra2);
void r5_fn_002c5498(u32 value, u32 extra, u8 *count);
void r5_getter_002c54dc(u32 value, u32 extra, u8 *count);
void r5_getter_002c54e8(u32 value, u32 extra, u8 *count);
void r5_getter_002c54f4(u32 value, u32 extra, u8 *count);
void r5_getter_002c5500(u32 value, u32 extra, u8 *count, s32 flags);
void r5_getter_002c5540(u8 *self, u8 *extra);
void r5_getter_002c5630(u32 value, u8 *extra, u8 count);
void r5_fn_002c563c(u32 value, u32 extra, u8 *third, s32 flags, s32 kind, s32 index);
u32 r5_getter_002c572c(u32 value, u8 *other, s32 count, u8 *flags, u8 *kind);
void r5_getter_002c5854(u8 *self, u8 *extra);
void r5_fn_002c58c0(u32 value, u8 *extra);
s32 r5_fn_002c59a4(s32 value, s32 extra);
s32 r5_getter_002c59f4(u32 value, u32 extra);
void r5_fn_002c5a68(u32 extra1);
s32 r5_getter_002c5a8c(u32 value, u8 *extra, s32 count);
s32 r5_getter_002c5b54(u32 value, u8 *other);
s32 r5_getter_002c5cc8(u32 value, u8 *extra, s8 count, u32 extra4, u32 extra5, u32 extra6, u32 extra7, u32 extra8);
void r5_fn_002c612c(void);
void r5_fn_002c6138(void);
u32 r5_fn_002c6144(s32 value);
u32 r5_fn_002c630c(u32 value, s32 extra, s32 count);
u32 r5_fn_002c6378(u8 *value, u32 extra, u8 *third);
u32 r5_fn_002c63f4(u8 *self);
u32 r5_fn_002c6438(u8 *self, u8 *extra);
void r5_fn_002c6460(u8 *self);
u32 r5_fn_002c64f4(u32 value, u8 *extra);
u32 r5_fn_002c653c(u32 value, u8 *extra);
u32 r5_fn_002c6584(u32 value, u8 *extra);
u32 r5_fn_002c65d4(u32 value, u8 *extra);
u32 r5_fn_002c6624(u32 value, u8 *extra);
s32 r5_fn_002c6674(u32 value, u8 *extra, s32 count, s32 flags);
u32 r5_getter_002c6754(u32 value, u8 *extra, u8 *count);
u32 r5_fn_002c6948(u8 *self);
void r5_fn_002c6970(u8 *self);
void r5_fn_002c69b4(s32 value, s32 extra);
void r5_fn_002c6a08(void);
void r5_fn_002c6a14(void);
void r5_fn_002c6c0c(s32 value);
u32 r5_fn_002c6d3c(u32 value, u8 *extra);
void r5_vtable_init_002c7048(u8 *self);
void r5_vtable_init_002c70d8(u8 *self);
void r5_vtable_init_002c773c(u8 *self);
void r5_fn_002c7788(u8 *value, u8 *other);
void r5_fn_002c77cc(s32 value, s32 extra);
void r5_fn_002c78f8(void);
void r5_fn_002c7904(void);
u32 r5_getter_002c7a58(u8 *self);
void r5_fn_002c7bf4(u8 *self);
void r5_fn_002c7c10(u8 *self);
u32 r5_getter_002c7c78(u8 *self, u8 *extra);
u32 r5_fn_002c7d20(u8 *value, u8 *extra, u32 count);
u32 r5_fn_002c7df0(u8 *value, u8 *extra);
u32 r5_fn_002c7eb0(u8 *value, u8 *extra);
u32 r5_fn_002c7f70(u8 *value);
u32 r5_fn_002c7ff0(u8 *value);
u32 r5_fn_002c8070(u8 *value);
void r5_fn_002c80ec(u8 *self);
void r5_fn_002c80f4(u8 *self);
void r5_fn_002c813c(u8 *self);
void r5_vtable_init_002c8184(u8 *self);
void r5_vtable_init_002c8220(u8 *self);
void r5_vtable_init_002c82bc(u8 *self);
void r5_fn_002c8314(s32 value, s32 extra);
void r5_fn_002c8440(void);
void r5_fn_002c844c(void);
void r5_fn_002c8624(u8 *self);
s32 r5_getter_002c8640(u8 *self);
s32 r5_getter_002c86b4(u8 *self);
void r5_fn_002c86bc(u8 *self);
void r5_fn_002c88c0(u8 *self, u32 extra, u32 count);
void r5_fn_002c88d8(u8 *self, u32 extra, u32 count);
u32 r5_getter_002c893c(u8 *self);
void r5_fn_002c8944(u8 *value);
void r5_fn_002c8980(u32 value, u32 extra2, u32 extra3);
void r5_fn_002c89a8(u32 value, u32 extra2, u32 extra3);
void r5_fn_002c89d0(u8 *self);
void r5_vtable_init_002c8a18(u8 *self);
void r5_vtable_init_002c8ab4(u8 *self);
void r5_getter_002c8b50(u8 *value, s32 extra, u8 *third, u8 *fourth);
void r5_getter_002c8ba0(u8 *value, s32 extra);
void r5_getter_002c8cb4(u8 *value);
void r5_getter_002c8d2c(u8 *value);
u32 r5_getter_002c8e04(u8 *value);
void r5_fn_002c8f00(u8 *self, s32 extra, u8 *count, s32 flags);
void r5_getter_002c8f90(u8 *value, s32 extra, u8 *count, s32 flags);
s32 r5_getter_002c8ff8(u8 *value, s32 extra, u32 count, s32 flags);
void r5_getter_002c9174(u32 value, u8 *extra);
void r5_getter_002c91f8(u8 *value);
u32 r5_getter_002c9284(u8 *value, s32 extra);
void r5_getter_002c92ec(u8 *value, s8 extra);
void r5_getter_002c9404(u32 value, u8 *extra);
void r5_getter_002c94a8(u32 value, u8 *extra);
void r5_getter_002c94f0(u32 value, u8 *extra);
void r5_getter_002c955c(s32 value, s32 extra);
void r5_getter_002c97f4(u32 value, u8 *extra);
void r5_getter_002c986c(u32 value, u8 *extra);
void r5_getter_002c98b4(u32 value, u8 *extra);
void r5_getter_002c9c00(u32 value, u8 *extra);
void r5_getter_002c9c90(s32 value, s32 extra);
void r5_getter_002ca5cc(u32 value, u8 *extra);
void r5_getter_002ca6e0(u8 *value);
void r5_getter_002ca768(u8 *value);
void r5_getter_002ca96c(u32 value, u8 *extra);
void r5_getter_002ca9dc(s32 value, s32 extra, u32 count);
void r5_getter_002caa1c(u32 value, u8 *extra);
void r5_getter_002caa8c(u32 value, u8 *extra);
void r5_getter_002cab40(s32 value, s32 extra, u32 count);
void r5_fn_002cafd4(s32 value);
void r5_fn_002cb008(void);
void r5_getter_002cb010(u8 *value);
u32 r5_ret_002cb14c(void);
void r5_fn_002cb184(s32 value, u8 extra);
void r5_getter_002cb49c(u8 *value, u32 extra2);
void r5_getter_002cb7ec(u8 *value, u8 *other);
void r5_vtable_init_002cb920(u8 *self, u32 extra2);
void r5_vtable_init_002cba08(u8 *self, u32 extra2);
void r5_vtable_init_002cbfc4(u8 *self);
void r5_vtable_init_002cbfd4(u8 *self);
void r5_getter_002cc018(u8 *value);
void r5_fn_002cc058(u8 *value);
void r5_fn_002cc0f8(s32 value, s32 extra);
void r5_fn_002cc224(void);
void r5_fn_002cc230(void);
void r5_vtable_init_002cc23c(u8 *self);
void r5_getter_002cc280(u8 *value);
void r5_getter_002cc2c8(u32 value, u8 *other);
void r5_vtable_init_002cc39c(u8 *self);
void r5_getter_002cc3ec(u8 *self, u32 extra2, u32 extra3, u32 extra4, u32 extra5, u32 extra6, u32 extra7, u32 extra8);
void r5_getter_002cc4ac(u8 *self, u32 extra2, u32 extra3, u32 extra4, u32 extra5, u32 extra6, u32 extra7, u32 extra8);
void r5_getter_002cc700(u8 *value);
void r5_getter_002cc75c(u8 *value);

/* callees */
u32 callee_002b54e4(u8 * a0); /* 0x002b54e4 */
u32 callee_002b5610(u32 a0, u32 a1); /* 0x002b5610 */
u32 callee_002b5a9c(void); /* 0x002b5a9c */
u32 callee_002b5bf4(u8 * a0); /* 0x002b5bf4 */
u32 callee_002b5c48(void); /* 0x002b5c48 */
u32 callee_002b5cb0(void); /* 0x002b5cb0 */
u32 callee_002b5cfc(void); /* 0x002b5cfc */
u32 callee_002b5e30(u8 * a0); /* 0x002b5e30 */
u32 callee_002b5ed0(u32 a0, u32 a1, u8 * a2, u8 * a3, u8 * a4); /* 0x002b5ed0 */
u32 callee_002b600c(u8 * a0); /* 0x002b600c */
u32 callee_002b60bc(u8 * a0, u32 a1); /* 0x002b60bc */
u32 callee_002b7390(u8 * a0); /* 0x002b7390 */
u32 callee_002b7b90(u8 * a0); /* 0x002b7b90 */
u32 callee_002b7cd8(u8 * a0); /* 0x002b7cd8 */
u32 callee_002b85e0(u8 * a0); /* 0x002b85e0 */
u32 callee_002b8eb4(u8 * a0); /* 0x002b8eb4 */
u32 callee_002b9d54(void); /* 0x002b9d54 */
u32 callee_002bbab8(u8 * a0); /* 0x002bbab8 */
u32 callee_002bbb14(u8 * a0); /* 0x002bbb14 */
u32 callee_002bbd0c(u8 * a0, u32 a1, u32 a2); /* 0x002bbd0c */
u32 callee_002bbf20(s32 a0, u8 * a1); /* 0x002bbf20 */
u32 callee_002bc030(u8 * a0); /* 0x002bc030 */
u32 callee_002bc194(u8 * a0); /* 0x002bc194 */
u32 callee_002bee7c(s32 a0); /* 0x002bee7c */
u32 callee_002bf030(u8 * a0); /* 0x002bf030 */
u32 callee_002bf308(u8 * a0); /* 0x002bf308 */
u8 callee_002bfddc(s32 a0, u32 a1); /* 0x002bfddc */
u32 callee_002bffd4(s32 a0, u32 a1); /* 0x002bffd4 */
u32 callee_002c006c(s32 a0, u8 * a1, s32 a2); /* 0x002c006c */
u32 callee_002c01f4(u8 * a0); /* 0x002c01f4 */
u32 callee_002c02fc(u8 * a0); /* 0x002c02fc */
u32 callee_002c06b8(s32 a0, s32 a1); /* 0x002c06b8 */
float callee_002c0b78(float a0, s32 a1); /* 0x002c0b78 */
u32 callee_002c0e60(float a0, s32 a1); /* 0x002c0e60 */
u32 callee_002c0ed4(float a0, s32 a1); /* 0x002c0ed4 */
u32 callee_002c0f98(s32 a0, u8 a1); /* 0x002c0f98 */
u32 callee_002c1014(s32 a0); /* 0x002c1014 */
u32 callee_002c108c(s32 a0, s32 a1); /* 0x002c108c */
u32 callee_002c246c(u8 * a0); /* 0x002c246c */
u32 callee_002c253c(u8 * a0); /* 0x002c253c */
u32 callee_002c2658(u8 * a0); /* 0x002c2658 */
u32 callee_002c27b0(s32 a0); /* 0x002c27b0 */
u32 callee_002c2974(s32 a0); /* 0x002c2974 */
u32 callee_002c29c0(s32 a0); /* 0x002c29c0 */
u32 callee_002c29f4(float a0, s32 a1); /* 0x002c29f4 */
u32 callee_002c318c(u32 a0); /* 0x002c318c */
u32 callee_002c31b4(u8 * a0); /* 0x002c31b4 */
u32 callee_002c35f8(float a0, s32 a1); /* 0x002c35f8 */
u32 callee_002c366c(s32 a0, u8 a1); /* 0x002c366c */
u32 callee_002c36e8(float a0, s32 a1); /* 0x002c36e8 */
u32 callee_002c37b0(s32 a0); /* 0x002c37b0 */
u32 callee_002c3820(u8 * a0); /* 0x002c3820 */
u32 callee_002c39b0(u8 * a0, u32 a1); /* 0x002c39b0 */
u32 callee_002c3f94(s32 a0); /* 0x002c3f94 */
u32 callee_002c499c(s32 a0, s32 a1); /* 0x002c499c */
u32 callee_002c4bac(u8 * a0); /* 0x002c4bac */
u32 callee_002c4e2c(s32 a0, s32 a1); /* 0x002c4e2c */
u32 callee_002c5208(s32 a0); /* 0x002c5208 */
u32 callee_002c5240(s32 a0); /* 0x002c5240 */
u32 callee_002c563c(u32 a0, u32 a1, u8 * a2, s32 a3, s32 a4, s32 a5); /* 0x002c563c */
s32 callee_002c59a4(s32 a0, s32 a1); /* 0x002c59a4 */
s32 callee_002c59f4(u32 a0, u32 a1); /* 0x002c59f4 */
u32 callee_002c5a68(u32 a0); /* 0x002c5a68 */
u32 callee_002c602c(s32 a0, s32 a1); /* 0x002c602c */
u32 callee_002c6300(s32 a0); /* 0x002c6300 */
u32 callee_002c630c(u32 a0, s32 a1, s32 a2); /* 0x002c630c */
u32 callee_002c6378(s32 a0, u32 a1, u8 * a2); /* 0x002c6378 */
u32 callee_002c63b0(s32 a0); /* 0x002c63b0 */
u32 callee_002c63b8(u8 * a0); /* 0x002c63b8 */
u32 callee_002c63d4(s32 a0); /* 0x002c63d4 */
u32 callee_002c63e0(s32 a0); /* 0x002c63e0 */
u32 callee_002c63f4(u8 * a0); /* 0x002c63f4 */
u32 callee_002c6438(u8 * a0, u32 a1); /* 0x002c6438 */
u32 callee_002c6460(u8 * a0); /* 0x002c6460 */
u8 callee_002c64bc(u8 * a0); /* 0x002c64bc */
u32 callee_002c69b4(s32 a0, s32 a1); /* 0x002c69b4 */
u32 callee_002c6a20(u32 a0, s32 a1, s32 a2, u32 a3, u8 * a4); /* 0x002c6a20 */
u32 callee_002c773c(u8 * a0); /* 0x002c773c */
u32 callee_002c7788(s32 a0, u8 * a1); /* 0x002c7788 */
u32 callee_002c77cc(s32 a0, s32 a1); /* 0x002c77cc */
u8 callee_002c7910(u32 a0, u8 * a1); /* 0x002c7910 */
u32 callee_002c7ba8(s32 a0); /* 0x002c7ba8 */
u32 callee_002c7c10(u8 * a0); /* 0x002c7c10 */
u32 callee_002c7c78(u8 * a0, u32 a1); /* 0x002c7c78 */
u32 callee_002c80ec(u8 * a0); /* 0x002c80ec */
u32 callee_002c82bc(u8 * a0); /* 0x002c82bc */
u32 callee_002c8314(s32 a0, s32 a1); /* 0x002c8314 */
u8 callee_002c85dc(s32 a0); /* 0x002c85dc */
s32 callee_002c86b4(u8 * a0); /* 0x002c86b4 */
u32 callee_002c8704(u8 * a0, s32 a1, s32 a2, s32 a3, u32 a4); /* 0x002c8704 */
u32 callee_002c88c0(u8 * a0, u32 a1, u32 a2); /* 0x002c88c0 */
u32 callee_002c88d8(u8 * a0, u32 a1, u32 a2); /* 0x002c88d8 */
u32 callee_002c893c(u8 * a0); /* 0x002c893c */
u32 callee_002c8944(u32 a0); /* 0x002c8944 */
u32 callee_002c9404(u32 a0, s32 a1); /* 0x002c9404 */
u32 callee_002c94f0(u32 a0, s32 a1); /* 0x002c94f0 */
u32 callee_002c97f4(u32 a0, s32 a1); /* 0x002c97f4 */
u32 callee_002c98b4(u32 a0, s32 a1); /* 0x002c98b4 */
u32 callee_002c9c00(u32 a0, s32 a1); /* 0x002c9c00 */
u32 callee_002ca96c(u32 a0, s32 a1); /* 0x002ca96c */
u32 callee_002caa1c(u32 a0, s32 a1); /* 0x002caa1c */
u32 callee_002caa8c(u32 a0, s32 a1); /* 0x002caa8c */
u32 callee_002cc0f8(s32 a0, s32 a1); /* 0x002cc0f8 */
s32 callee_002cf310(u8 * a0, u32 a1); /* 0x002cf310 */
s32 callee_002cf37c(u8 * a0, u32 a1); /* 0x002cf37c */
u32 callee_002cf43c(u8 * a0, u32 a1); /* 0x002cf43c */
u32 callee_002cf4e0(u8 * a0); /* 0x002cf4e0 */
u32 callee_002cf54c(void); /* 0x002cf54c */
u32 callee_002cf5c8(s32 a0); /* 0x002cf5c8 */
u32 callee_002cf6ac(s32 a0, s32 a1); /* 0x002cf6ac */
u32 callee_002cf72c(s32 a0, u32 a1, s32 a2, u32 a3); /* 0x002cf72c */
u32 callee_002cf798(s32 a0, u32 a1); /* 0x002cf798 */
u32 callee_002cf7f8(s32 a0, s32 a1); /* 0x002cf7f8 */
u32 callee_002cf80c(s32 a0); /* 0x002cf80c */
u32 callee_002cf8e4(s32 a0); /* 0x002cf8e4 */
u32 callee_002d04b4(s32 a0); /* 0x002d04b4 */
u8 * callee_002d0f8c(u32 a0, u32 a1); /* 0x002d0f8c */
u32 callee_002d12ac(s32 a0, u8 * a1); /* 0x002d12ac */
u32 callee_002d1358(s32 a0); /* 0x002d1358 */
u32 callee_002d1394(s32 a0); /* 0x002d1394 */
u32 callee_002d142c(s32 a0); /* 0x002d142c */
u8 callee_002d1460(s32 a0, u32 a1); /* 0x002d1460 */
u32 callee_002d1524(s32 a0, u8 * a1); /* 0x002d1524 */
u32 callee_002d1590(u8 * a0); /* 0x002d1590 */
u32 callee_002d15ec(u8 * a0); /* 0x002d15ec */
u32 callee_002d1624(s32 a0); /* 0x002d1624 */
u32 callee_002d1658(s32 a0, u8 a1); /* 0x002d1658 */
u32 callee_002d169c(s32 a0); /* 0x002d169c */
u32 callee_002d172c(u8 * a0, u32 a1); /* 0x002d172c */
u32 callee_002d18d8(u8 * a0); /* 0x002d18d8 */
u32 callee_002d1b80(u8 * a0); /* 0x002d1b80 */
u32 callee_002d5404(void); /* 0x002d5404 */
u32 callee_002d55a0(void); /* 0x002d55a0 */
u32 callee_002d56a0(u32 a0); /* 0x002d56a0 */
u32 callee_002d5784(u32 a0); /* 0x002d5784 */
u32 callee_002d57d8(u32 a0); /* 0x002d57d8 */
u32 callee_002d84e0(u32 a0, u8 * a1, u8 * a2, u8 * a3, u8 * a4); /* 0x002d84e0 */
u32 callee_002d8988(u32 a0, u32 a1); /* 0x002d8988 */
u32 callee_002dc244(float a0, u32 a1); /* 0x002dc244 */
u32 callee_002e7954(void); /* 0x002e7954 */
s32 callee_002ec508(u32 a0, s32 a1, s32 a2, u32 a3); /* 0x002ec508 */
u32 callee_002ec7c8(u32 a0, s32 a1); /* 0x002ec7c8 */
u32 callee_002eca74(float a0, float a1, u32 a2); /* 0x002eca74 */
u32 callee_002ecb78(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x002ecb78 */
u32 callee_002f0ea8(s32 a0); /* 0x002f0ea8 */
u32 callee_002f1164(u8 * a0, s8 a1); /* 0x002f1164 */
u32 callee_002f69f8(u32 a0); /* 0x002f69f8 */
u32 callee_002f6a04(void); /* 0x002f6a04 */
u32 callee_002f6a10(u32 a0); /* 0x002f6a10 */
u32 callee_002f6a1c(void); /* 0x002f6a1c */
u32 callee_002f74b4(u8 * a0); /* 0x002f74b4 */
u64 callee_003085c0(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x003085c0 */
u32 callee_00308650(u32 a0, u32 a1); /* 0x00308650 */
u32 callee_00308778(s32 a0); /* 0x00308778 */
u32 callee_00308808(u8 * a0); /* 0x00308808 */
u32 callee_0030899c(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x0030899c */
u32 callee_00308c04(u8 * a0); /* 0x00308c04 */
u8 * callee_0030c204(u8 * a0, u32 a1, u8 a2); /* 0x0030c204 */
u32 callee_003163f4(s32 a0); /* 0x003163f4 */
u32 callee_00316fb8(s32 a0); /* 0x00316fb8 */
s32 callee_0031792c(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x0031792c */
u32 callee_0031799c(u32 a0); /* 0x0031799c */
u32 callee_00317c98(s32 a0, u32 a1); /* 0x00317c98 */
u32 callee_00318374(u32 a0, u32 a1); /* 0x00318374 */
u32 callee_003183f8(u32 a0, u32 a1); /* 0x003183f8 */
u32 callee_00318468(u32 a0, u32 a1); /* 0x00318468 */
u64 callee_00318e38(u8 * a0); /* 0x00318e38 */
s32 callee_0031acc8(void); /* 0x0031acc8 */
u32 callee_0031ad7c(u8 * a0, u32 a1); /* 0x0031ad7c */
u32 callee_0031bbec(s32 a0, s32 a1); /* 0x0031bbec */
u32 callee_0031bc48(s32 a0, s32 a1); /* 0x0031bc48 */
u32 callee_00320238(s32 a0); /* 0x00320238 */
u32 callee_00320278(s32 a0); /* 0x00320278 */
s32 callee_0032032c(s32 a0, s32 a1, s32 a2); /* 0x0032032c */
u32 callee_0032050c(s32 a0); /* 0x0032050c */
u32 callee_00320a60(s32 a0, s32 a1); /* 0x00320a60 */
s32 callee_00320ab8(s32 a0, s32 a1); /* 0x00320ab8 */
u32 callee_00324c44(u32 a0); /* 0x00324c44 */
u32 callee_00324c74(u32 a0); /* 0x00324c74 */
u32 callee_00324d34(s32 a0); /* 0x00324d34 */
s32 callee_003274d8(u32 a0, u32 a1); /* 0x003274d8 */
s32 callee_003275e0(u32 a0); /* 0x003275e0 */
u32 callee_003276f4(s32 a0); /* 0x003276f4 */
u32 callee_00327760(u8 * a0, s32 a1, s32 a2, s32 a3); /* 0x00327760 */
u32 callee_003277d8(s32 a0, u32 a1); /* 0x003277d8 */
u32 callee_00327800(s32 a0, u8 * a1); /* 0x00327800 */
u32 callee_00329e38(u32 a0, u32 a1); /* 0x00329e38 */
s32 callee_0032a134(s32 a0); /* 0x0032a134 */
s32 callee_0032a314(u32 a0, s32 a1); /* 0x0032a314 */
u32 callee_0032ae10(u8 * a0, u32 a1, u32 a2); /* 0x0032ae10 */
u32 callee_0032ae2c(u8 * a0); /* 0x0032ae2c */
u32 callee_0032aeb8(u8 * a0); /* 0x0032aeb8 */
u32 callee_0032afdc(u32 a0, u32 a1); /* 0x0032afdc */
u8 callee_0032d990(u32 a0); /* 0x0032d990 */
u8 callee_0032d9a4(u32 a0); /* 0x0032d9a4 */
u32 callee_0032e7ac(u32 a0, s32 a1); /* 0x0032e7ac */
u32 callee_0033012c(void); /* 0x0033012c */
u32 callee_003304b0(s32 a0); /* 0x003304b0 */
u32 callee_003304e0(u32 a0); /* 0x003304e0 */
u32 callee_0033057c(u32 a0); /* 0x0033057c */
u32 callee_003306b4(u32 a0); /* 0x003306b4 */
u32 callee_00330888(s32 a0); /* 0x00330888 */
u32 callee_00330b24(u8 * a0); /* 0x00330b24 */
u32 callee_00330b2c(s32 a0); /* 0x00330b2c */
u32 callee_00330c1c(s32 a0); /* 0x00330c1c */
u32 callee_00331254(s32 a0); /* 0x00331254 */
u32 callee_00331840(u32 a0, u32 a1); /* 0x00331840 */
u32 callee_00331da0(u32 a0); /* 0x00331da0 */
s32 callee_00331f60(u8 * a0); /* 0x00331f60 */
s32 callee_00331fd8(u8 * a0, u8 * a1); /* 0x00331fd8 */
u8 * callee_00332018(u8 * a0, u32 a1, u32 a2); /* 0x00332018 */
u32 callee_00333640(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7); /* 0x00333640 */
u32 callee_0033367c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4); /* 0x0033367c */
u32 callee_003531f4(u8 * a0); /* 0x003531f4 */
u8 * callee_00354874(u32 a0); /* 0x00354874 */
u8 * callee_00354f84(void); /* 0x00354f84 */
u32 callee_0035508c(s32 a0, s32 a1); /* 0x0035508c */
u32 callee_003559e0(s32 a0); /* 0x003559e0 */
u32 callee_00356344(u32 a0); /* 0x00356344 */
u32 callee_003564fc(void); /* 0x003564fc */
u32 callee_0035e344(s32 a0); /* 0x0035e344 */
u32 callee_0036041c(u8 * a0); /* 0x0036041c */
u32 callee_00360494(u8 * a0); /* 0x00360494 */
u32 callee_00360654(s32 a0); /* 0x00360654 */
u8 * callee_00375a88(u8 * a0, u8 * a1, u32 a2); /* 0x00375a88 */
s32 callee_003778c4(u8 * a0, u8 * a1); /* 0x003778c4 */
s32 callee_00378598(u8 * a0, u8 * a1, s32 a2); /* 0x00378598 */
u8 * callee_00378830(u8 * a0, u8 * a1, u32 a2); /* 0x00378830 */
s32 callee_0037a8a4(s32 a0); /* 0x0037a8a4 */
u32 callee_004160c4(s32 a0); /* 0x004160c4 */
u32 callee_004161b8(s32 a0); /* 0x004161b8 */
u32 callee_00438c64(u8 * a0, u32 a1, u32 a2); /* 0x00438c64 */
u32 callee_00438cd0(u8 * a0); /* 0x00438cd0 */
u32 callee_00438ce0(u8 * a0, u32 a1, u32 a2); /* 0x00438ce0 */
u32 callee_00438edc(s32 a0); /* 0x00438edc */
s32 callee_004390c8(s32 a0, s32 a1, s32 a2); /* 0x004390c8 */
u32 callee_0043912c(u8 * a0, u8 * a1, u8 * a2); /* 0x0043912c */
u32 callee_00439298(u8 * a0, s32 a1, u32 a2, u8 * a3); /* 0x00439298 */
u32 callee_004395a8(u8 * a0); /* 0x004395a8 */
u32 callee_004395d8(u8 * a0); /* 0x004395d8 */
u32 callee_00439628(u8 * a0); /* 0x00439628 */
u32 callee_00439638(u8 * a0); /* 0x00439638 */

#endif /* R5_2C_H */
