#ifndef R5_27_H
#define R5_27_H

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

typedef struct R5Obj_00270004_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00270004_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00270004_fourth, field_00) == 0x0, "R5Obj_00270004_fourth field_00");
#endif

typedef struct R5Obj_00270004_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_00270004_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00270004_value, field_14) == 0x14, "R5Obj_00270004_value field_14");
#endif

typedef struct R5Obj_00270084_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00270084_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00270084_fourth, field_00) == 0x0, "R5Obj_00270084_fourth field_00");
#endif

typedef struct R5Obj_00270084_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_00270084_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00270084_value, field_14) == 0x14, "R5Obj_00270084_value field_14");
#endif

typedef struct R5Obj_00270104_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_00270104_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00270104_value, field_14) == 0x14, "R5Obj_00270104_value field_14");
#endif

typedef struct R5Obj_002702f8_extra {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_002702f8_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002702f8_extra, field_14) == 0x14, "R5Obj_002702f8_extra field_14");
#endif

typedef struct R5Obj_00270394_other {
    s32 field_00;
} R5Obj_00270394_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00270394_other, field_00) == 0x0, "R5Obj_00270394_other field_00");
#endif

typedef struct R5Obj_00270468_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00270468_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00270468_self, field_00) == 0x0, "R5Obj_00270468_self field_00");
#endif

typedef struct R5Obj_002704ac_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002704ac_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002704ac_self, field_00) == 0x0, "R5Obj_002704ac_self field_00");
#endif

typedef struct R5Obj_002705f0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002705f0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002705f0_self, field_00) == 0x0, "R5Obj_002705f0_self field_00");
#endif

typedef struct R5Obj_00270660_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00270660_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00270660_self, field_00) == 0x0, "R5Obj_00270660_self field_00");
#endif

typedef struct R5Obj_002706a8_value {
    u8 pad_14[0x14];
    union {
        u32 m_u32;
        void * m_ptr;
    } field_14;
} R5Obj_002706a8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002706a8_value, field_14) == 0x14, "R5Obj_002706a8_value field_14");
#endif

typedef struct R5Obj_00270758_third {
    s32 field_00;
} R5Obj_00270758_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00270758_third, field_00) == 0x0, "R5Obj_00270758_third field_00");
#endif

typedef struct R5Obj_00270758_value {
    u8 pad_14[0x14];
    void * field_14;
} R5Obj_00270758_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00270758_value, field_14) == 0x14, "R5Obj_00270758_value field_14");
#endif

typedef struct R5Obj_0027081c_extra {
    u8 pad_14[0x14];
    void * field_14;
} R5Obj_0027081c_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027081c_extra, field_14) == 0x14, "R5Obj_0027081c_extra field_14");
#endif

typedef struct R5Obj_002709c4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002709c4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002709c4_self, field_00) == 0x0, "R5Obj_002709c4_self field_00");
#endif

typedef struct R5Obj_00270a08_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00270a08_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00270a08_self, field_00) == 0x0, "R5Obj_00270a08_self field_00");
#endif

typedef struct R5Obj_00270abc_other {
    s32 field_00;
} R5Obj_00270abc_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00270abc_other, field_00) == 0x0, "R5Obj_00270abc_other field_00");
#endif

typedef struct R5Obj_00270b34_extra {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00270b34_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00270b34_extra, field_14) == 0x14, "R5Obj_00270b34_extra field_14");
#endif

typedef struct R5Obj_00270db4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00270db4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00270db4_self, field_00) == 0x0, "R5Obj_00270db4_self field_00");
#endif

typedef struct R5Obj_00270e24_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00270e24_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00270e24_self, field_00) == 0x0, "R5Obj_00270e24_self field_00");
#endif

typedef struct R5Obj_00270ebc_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00270ebc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00270ebc_self, field_00) == 0x0, "R5Obj_00270ebc_self field_00");
#endif

typedef struct R5Obj_00270f70_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00270f70_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00270f70_self, field_00) == 0x0, "R5Obj_00270f70_self field_00");
#endif

typedef struct R5Obj_002710a4_other {
    s32 field_00;
} R5Obj_002710a4_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002710a4_other, field_00) == 0x0, "R5Obj_002710a4_other field_00");
#endif

typedef struct R5Obj_00271264_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00271264_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271264_self, field_00) == 0x0, "R5Obj_00271264_self field_00");
#endif

typedef struct R5Obj_002712d4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002712d4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002712d4_self, field_00) == 0x0, "R5Obj_002712d4_self field_00");
#endif

typedef struct R5Obj_0027131c_extra {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_0027131c_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027131c_extra, field_14) == 0x14, "R5Obj_0027131c_extra field_14");
#endif

typedef struct R5Obj_00271410_third {
    s32 field_00;
} R5Obj_00271410_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271410_third, field_00) == 0x0, "R5Obj_00271410_third field_00");
#endif

typedef struct R5Obj_0027146c_other {
    s32 field_00;
} R5Obj_0027146c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027146c_other, field_00) == 0x0, "R5Obj_0027146c_other field_00");
#endif

typedef struct R5Obj_00271524_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00271524_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271524_self, field_00) == 0x0, "R5Obj_00271524_self field_00");
#endif

typedef struct R5Obj_00271564_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00271564_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271564_self, field_00) == 0x0, "R5Obj_00271564_self field_00");
#endif

typedef struct R5Obj_002715b4_other {
    s32 field_00;
} R5Obj_002715b4_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002715b4_other, field_00) == 0x0, "R5Obj_002715b4_other field_00");
#endif

typedef struct R5Obj_002715b4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002715b4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002715b4_self, field_00) == 0x0, "R5Obj_002715b4_self field_00");
#endif

typedef struct R5Obj_00271738_other {
    s32 field_00;
} R5Obj_00271738_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271738_other, field_00) == 0x0, "R5Obj_00271738_other field_00");
#endif

typedef struct R5Obj_00271738_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00271738_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271738_self, field_00) == 0x0, "R5Obj_00271738_self field_00");
#endif

typedef struct R5Obj_002719e0_other {
    s32 field_00;
} R5Obj_002719e0_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002719e0_other, field_00) == 0x0, "R5Obj_002719e0_other field_00");
#endif

typedef struct R5Obj_00271a14_extra {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_00271a14_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271a14_extra, field_04) == 0x4, "R5Obj_00271a14_extra field_04");
#endif

typedef struct R5Obj_00271a54_extra {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_00271a54_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271a54_extra, field_04) == 0x4, "R5Obj_00271a54_extra field_04");
#endif

typedef struct R5Obj_00271a88_self {
    s32 field_00;
    s32 field_04;
    s32 field_08;
} R5Obj_00271a88_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271a88_self, field_00) == 0x0, "R5Obj_00271a88_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271a88_self, field_04) == 0x4, "R5Obj_00271a88_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271a88_self, field_08) == 0x8, "R5Obj_00271a88_self field_08");
#endif

typedef struct R5Obj_00271ae0_self {
    s32 field_00;
    s32 field_04;
    s32 field_08;
} R5Obj_00271ae0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271ae0_self, field_00) == 0x0, "R5Obj_00271ae0_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271ae0_self, field_04) == 0x4, "R5Obj_00271ae0_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271ae0_self, field_08) == 0x8, "R5Obj_00271ae0_self field_08");
#endif

typedef struct R5Obj_00271b38_self {
    s32 field_00;
    s32 field_04;
    s32 field_08;
} R5Obj_00271b38_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271b38_self, field_00) == 0x0, "R5Obj_00271b38_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271b38_self, field_04) == 0x4, "R5Obj_00271b38_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271b38_self, field_08) == 0x8, "R5Obj_00271b38_self field_08");
#endif

typedef struct R5Obj_00271bdc_self {
    s32 field_00;
    s32 field_04;
    s32 field_08;
} R5Obj_00271bdc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271bdc_self, field_00) == 0x0, "R5Obj_00271bdc_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271bdc_self, field_04) == 0x4, "R5Obj_00271bdc_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271bdc_self, field_08) == 0x8, "R5Obj_00271bdc_self field_08");
#endif

typedef struct R5Obj_00271c80_other {
    s32 field_00;
    s32 field_04;
} R5Obj_00271c80_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271c80_other, field_00) == 0x0, "R5Obj_00271c80_other field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271c80_other, field_04) == 0x4, "R5Obj_00271c80_other field_04");
#endif

typedef struct R5Obj_00271c80_self {
    s32 field_00;
    s32 field_04;
    s32 field_08;
} R5Obj_00271c80_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271c80_self, field_00) == 0x0, "R5Obj_00271c80_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271c80_self, field_04) == 0x4, "R5Obj_00271c80_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271c80_self, field_08) == 0x8, "R5Obj_00271c80_self field_08");
#endif

typedef struct R5Obj_00271d04_other {
    s32 field_00;
    s32 field_04;
} R5Obj_00271d04_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271d04_other, field_00) == 0x0, "R5Obj_00271d04_other field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271d04_other, field_04) == 0x4, "R5Obj_00271d04_other field_04");
#endif

typedef struct R5Obj_00271d04_self {
    s32 field_00;
    s32 field_04;
    s32 field_08;
} R5Obj_00271d04_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271d04_self, field_00) == 0x0, "R5Obj_00271d04_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271d04_self, field_04) == 0x4, "R5Obj_00271d04_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271d04_self, field_08) == 0x8, "R5Obj_00271d04_self field_08");
#endif

typedef struct R5Obj_00271db8_self {
    s32 field_00;
    s32 field_04;
} R5Obj_00271db8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271db8_self, field_00) == 0x0, "R5Obj_00271db8_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271db8_self, field_04) == 0x4, "R5Obj_00271db8_self field_04");
#endif

typedef struct R5Obj_00271ed8_self {
    s32 field_00;
    s32 field_04;
    s32 field_08;
} R5Obj_00271ed8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271ed8_self, field_00) == 0x0, "R5Obj_00271ed8_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271ed8_self, field_04) == 0x4, "R5Obj_00271ed8_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00271ed8_self, field_08) == 0x8, "R5Obj_00271ed8_self field_08");
#endif

typedef struct R5Obj_002720b4_other {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
    s32 field_04;
} R5Obj_002720b4_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002720b4_other, field_00) == 0x0, "R5Obj_002720b4_other field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002720b4_other, field_04) == 0x4, "R5Obj_002720b4_other field_04");
#endif

typedef struct R5Obj_002720b4_self {
    s32 field_00;
    s32 field_04;
} R5Obj_002720b4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002720b4_self, field_00) == 0x0, "R5Obj_002720b4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002720b4_self, field_04) == 0x4, "R5Obj_002720b4_self field_04");
#endif

typedef struct R5Obj_00272330_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00272330_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00272330_other, field_00) == 0x0, "R5Obj_00272330_other field_00");
#endif

typedef struct R5Obj_00272724_self {
    u32 field_00;
    u32 field_04;
    u32 field_08;
} R5Obj_00272724_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00272724_self, field_00) == 0x0, "R5Obj_00272724_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00272724_self, field_04) == 0x4, "R5Obj_00272724_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00272724_self, field_08) == 0x8, "R5Obj_00272724_self field_08");
#endif

typedef struct R5Obj_00272744_self {
    u32 field_00;
    u32 field_04;
    u32 field_08;
} R5Obj_00272744_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00272744_self, field_00) == 0x0, "R5Obj_00272744_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00272744_self, field_04) == 0x4, "R5Obj_00272744_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00272744_self, field_08) == 0x8, "R5Obj_00272744_self field_08");
#endif

typedef struct R5Obj_00272764_self {
    u32 field_00;
    u8 field_04;
} R5Obj_00272764_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00272764_self, field_00) == 0x0, "R5Obj_00272764_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00272764_self, field_04) == 0x4, "R5Obj_00272764_self field_04");
#endif

typedef struct R5Obj_0027277c_value {
    u8 pad_08[0x8];
    void * field_08;
} R5Obj_0027277c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027277c_value, field_08) == 0x8, "R5Obj_0027277c_value field_08");
#endif

typedef struct R5Obj_002727ec_self {
    s32 field_00;
    union {
        u8 m_u8;
        s32 m_s32;
    } field_04;
} R5Obj_002727ec_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002727ec_self, field_00) == 0x0, "R5Obj_002727ec_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002727ec_self, field_04) == 0x4, "R5Obj_002727ec_self field_04");
#endif

typedef struct R5Obj_00272acc_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_0c[0x8];
    u32 field_0c;
    u32 field_10;
} R5Obj_00272acc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00272acc_self, field_00) == 0x0, "R5Obj_00272acc_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00272acc_self, field_0c) == 0xc, "R5Obj_00272acc_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00272acc_self, field_10) == 0x10, "R5Obj_00272acc_self field_10");
#endif

typedef struct R5Obj_00272b04_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_0c[0x8];
    u32 field_0c;
    u32 field_10;
} R5Obj_00272b04_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00272b04_self, field_00) == 0x0, "R5Obj_00272b04_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00272b04_self, field_0c) == 0xc, "R5Obj_00272b04_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00272b04_self, field_10) == 0x10, "R5Obj_00272b04_self field_10");
#endif

typedef struct R5Obj_00272d00_self {
    s32 field_00;
} R5Obj_00272d00_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00272d00_self, field_00) == 0x0, "R5Obj_00272d00_self field_00");
#endif

typedef struct R5Obj_00272e3c_self {
    s32 field_00;
} R5Obj_00272e3c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00272e3c_self, field_00) == 0x0, "R5Obj_00272e3c_self field_00");
#endif

typedef struct R5Obj_00272e94_self {
    s32 field_00;
} R5Obj_00272e94_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00272e94_self, field_00) == 0x0, "R5Obj_00272e94_self field_00");
#endif

typedef struct R5Obj_00272f20_self {
    s32 field_00;
} R5Obj_00272f20_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00272f20_self, field_00) == 0x0, "R5Obj_00272f20_self field_00");
#endif

typedef struct R5Obj_00273020_other {
    s32 field_00;
} R5Obj_00273020_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00273020_other, field_00) == 0x0, "R5Obj_00273020_other field_00");
#endif

typedef struct R5Obj_00273444_other {
    s32 field_00;
} R5Obj_00273444_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00273444_other, field_00) == 0x0, "R5Obj_00273444_other field_00");
#endif

typedef struct R5Obj_00273444_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_00273444_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00273444_self, field_00) == 0x0, "R5Obj_00273444_self field_00");
#endif

typedef struct R5Obj_002734b0_self {
    s32 field_00;
} R5Obj_002734b0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002734b0_self, field_00) == 0x0, "R5Obj_002734b0_self field_00");
#endif

typedef struct R5Obj_0027361c_self {
    s32 field_00;
} R5Obj_0027361c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027361c_self, field_00) == 0x0, "R5Obj_0027361c_self field_00");
#endif

typedef struct R5Obj_00273cec_other {
    s32 field_00;
} R5Obj_00273cec_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00273cec_other, field_00) == 0x0, "R5Obj_00273cec_other field_00");
#endif

typedef struct R5Obj_00273ff8_value {
    u8 pad_10[0x10];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_10;
} R5Obj_00273ff8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00273ff8_value, field_10) == 0x10, "R5Obj_00273ff8_value field_10");
#endif

typedef struct R5Obj_0027405c_value {
    u8 pad_10[0x10];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_10;
} R5Obj_0027405c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027405c_value, field_10) == 0x10, "R5Obj_0027405c_value field_10");
#endif

typedef struct R5Obj_002740b0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_10[0xc];
    u32 field_10;
} R5Obj_002740b0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002740b0_self, field_00) == 0x0, "R5Obj_002740b0_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002740b0_self, field_10) == 0x10, "R5Obj_002740b0_self field_10");
#endif

typedef struct R5Obj_0027410c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_10[0xc];
    u32 field_10;
} R5Obj_0027410c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027410c_self, field_00) == 0x0, "R5Obj_0027410c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027410c_self, field_10) == 0x10, "R5Obj_0027410c_self field_10");
#endif

typedef struct R5Obj_00274168_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_10[0xc];
    u32 field_10;
} R5Obj_00274168_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00274168_self, field_00) == 0x0, "R5Obj_00274168_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00274168_self, field_10) == 0x10, "R5Obj_00274168_self field_10");
#endif

typedef struct R5Obj_002741d4_extra {
    u8 pad_0c[0xc];
    u32 field_0c;
    s32 field_10;
} R5Obj_002741d4_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002741d4_extra, field_0c) == 0xc, "R5Obj_002741d4_extra field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002741d4_extra, field_10) == 0x10, "R5Obj_002741d4_extra field_10");
#endif

typedef struct R5Obj_002741d4_value {
    u8 pad_0c[0xc];
    u32 field_0c;
    union {
        u32 m_u32;
        s32 m_s32;
    } field_10;
} R5Obj_002741d4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002741d4_value, field_0c) == 0xc, "R5Obj_002741d4_value field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002741d4_value, field_10) == 0x10, "R5Obj_002741d4_value field_10");
#endif

typedef struct R5Obj_002742d8_extra {
    u8 pad_0c[0xc];
    u32 field_0c;
    s32 field_10;
} R5Obj_002742d8_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002742d8_extra, field_0c) == 0xc, "R5Obj_002742d8_extra field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002742d8_extra, field_10) == 0x10, "R5Obj_002742d8_extra field_10");
#endif

typedef struct R5Obj_002742d8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_0c[0x8];
    u32 field_0c;
    u32 field_10;
} R5Obj_002742d8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002742d8_self, field_00) == 0x0, "R5Obj_002742d8_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002742d8_self, field_0c) == 0xc, "R5Obj_002742d8_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002742d8_self, field_10) == 0x10, "R5Obj_002742d8_self field_10");
#endif

typedef struct R5Obj_002743b4_extra {
    u8 pad_0c[0xc];
    u32 field_0c;
    s32 field_10;
} R5Obj_002743b4_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002743b4_extra, field_0c) == 0xc, "R5Obj_002743b4_extra field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002743b4_extra, field_10) == 0x10, "R5Obj_002743b4_extra field_10");
#endif

typedef struct R5Obj_002743b4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_0c[0x8];
    u32 field_0c;
    u32 field_10;
} R5Obj_002743b4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002743b4_self, field_00) == 0x0, "R5Obj_002743b4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002743b4_self, field_0c) == 0xc, "R5Obj_002743b4_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002743b4_self, field_10) == 0x10, "R5Obj_002743b4_self field_10");
#endif

typedef struct R5Obj_00274490_other {
    s32 field_00;
} R5Obj_00274490_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00274490_other, field_00) == 0x0, "R5Obj_00274490_other field_00");
#endif

typedef struct R5Obj_002749d8_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002749d8_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002749d8_other, field_00) == 0x0, "R5Obj_002749d8_other field_00");
#endif

typedef struct R5Obj_00274a4c_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00274a4c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00274a4c_other, field_00) == 0x0, "R5Obj_00274a4c_other field_00");
#endif

typedef struct R5Obj_00274b20_other {
    s32 field_00;
} R5Obj_00274b20_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00274b20_other, field_00) == 0x0, "R5Obj_00274b20_other field_00");
#endif

typedef struct R5Obj_00274b84_other {
    s32 field_00;
} R5Obj_00274b84_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00274b84_other, field_00) == 0x0, "R5Obj_00274b84_other field_00");
#endif

typedef struct R5Obj_00274be8_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00274be8_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00274be8_other, field_00) == 0x0, "R5Obj_00274be8_other field_00");
#endif

typedef struct R5Obj_00274d20_other {
    s32 field_00;
} R5Obj_00274d20_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00274d20_other, field_00) == 0x0, "R5Obj_00274d20_other field_00");
#endif

typedef struct R5Obj_00274df8_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00274df8_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00274df8_other, field_00) == 0x0, "R5Obj_00274df8_other field_00");
#endif

typedef struct R5Obj_00274e6c_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00274e6c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00274e6c_other, field_00) == 0x0, "R5Obj_00274e6c_other field_00");
#endif

typedef struct R5Obj_00274f54_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00274f54_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00274f54_other, field_00) == 0x0, "R5Obj_00274f54_other field_00");
#endif

typedef struct R5Obj_00274fcc_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00274fcc_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00274fcc_other, field_00) == 0x0, "R5Obj_00274fcc_other field_00");
#endif

typedef struct R5Obj_00275040_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00275040_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00275040_other, field_00) == 0x0, "R5Obj_00275040_other field_00");
#endif

typedef struct R5Obj_002750b4_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002750b4_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002750b4_other, field_00) == 0x0, "R5Obj_002750b4_other field_00");
#endif

typedef struct R5Obj_00275214_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00275214_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00275214_other, field_00) == 0x0, "R5Obj_00275214_other field_00");
#endif

typedef struct R5Obj_00275354_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00275354_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00275354_other, field_00) == 0x0, "R5Obj_00275354_other field_00");
#endif

typedef struct R5Obj_00275420_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00275420_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00275420_other, field_00) == 0x0, "R5Obj_00275420_other field_00");
#endif

typedef struct R5Obj_002754ac_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002754ac_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002754ac_other, field_00) == 0x0, "R5Obj_002754ac_other field_00");
#endif

typedef struct R5Obj_0027551c_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027551c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027551c_fourth, field_00) == 0x0, "R5Obj_0027551c_fourth field_00");
#endif

typedef struct R5Obj_0027551c_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027551c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027551c_other, field_00) == 0x0, "R5Obj_0027551c_other field_00");
#endif

typedef struct R5Obj_0027572c_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027572c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027572c_other, field_00) == 0x0, "R5Obj_0027572c_other field_00");
#endif

typedef struct R5Obj_002757a0_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002757a0_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002757a0_fourth, field_00) == 0x0, "R5Obj_002757a0_fourth field_00");
#endif

typedef struct R5Obj_002757a0_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002757a0_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002757a0_other, field_00) == 0x0, "R5Obj_002757a0_other field_00");
#endif

typedef struct R5Obj_00275a0c_other {
    s32 field_00;
} R5Obj_00275a0c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00275a0c_other, field_00) == 0x0, "R5Obj_00275a0c_other field_00");
#endif

typedef struct R5Obj_00275a0c_third {
    s32 field_00;
} R5Obj_00275a0c_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00275a0c_third, field_00) == 0x0, "R5Obj_00275a0c_third field_00");
#endif

typedef struct R5Obj_00275a5c_other {
    s32 field_00;
} R5Obj_00275a5c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00275a5c_other, field_00) == 0x0, "R5Obj_00275a5c_other field_00");
#endif

typedef struct R5Obj_00275a5c_third {
    s32 field_00;
} R5Obj_00275a5c_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00275a5c_third, field_00) == 0x0, "R5Obj_00275a5c_third field_00");
#endif

typedef struct R5Obj_00275dd4_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00275dd4_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00275dd4_fourth, field_00) == 0x0, "R5Obj_00275dd4_fourth field_00");
#endif

typedef struct R5Obj_00275dd4_other {
    s32 field_00;
} R5Obj_00275dd4_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00275dd4_other, field_00) == 0x0, "R5Obj_00275dd4_other field_00");
#endif

typedef struct R5Obj_00275dd4_third {
    u32 field_00;
} R5Obj_00275dd4_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00275dd4_third, field_00) == 0x0, "R5Obj_00275dd4_third field_00");
#endif

typedef struct R5Obj_00275dd4_value {
    u8 pad_10[0x10];
    s32 field_10;
} R5Obj_00275dd4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00275dd4_value, field_10) == 0x10, "R5Obj_00275dd4_value field_10");
#endif

typedef struct R5Obj_002760d8_other {
    u32 field_00;
} R5Obj_002760d8_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002760d8_other, field_00) == 0x0, "R5Obj_002760d8_other field_00");
#endif

typedef struct R5Obj_002760d8_third {
    s32 field_00;
} R5Obj_002760d8_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002760d8_third, field_00) == 0x0, "R5Obj_002760d8_third field_00");
#endif

typedef struct R5Obj_002760d8_value {
    u8 pad_10[0x10];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_10;
} R5Obj_002760d8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002760d8_value, field_10) == 0x10, "R5Obj_002760d8_value field_10");
#endif

typedef struct R5Obj_002763d4_extra {
    u8 pad_10[0x10];
    s32 field_10;
} R5Obj_002763d4_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002763d4_extra, field_10) == 0x10, "R5Obj_002763d4_extra field_10");
#endif

typedef struct R5Obj_002763d4_value {
    u8 pad_10[0x10];
    s32 field_10;
} R5Obj_002763d4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002763d4_value, field_10) == 0x10, "R5Obj_002763d4_value field_10");
#endif

typedef struct R5Obj_00276f84_other {
    s32 field_00;
} R5Obj_00276f84_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00276f84_other, field_00) == 0x0, "R5Obj_00276f84_other field_00");
#endif

typedef struct R5Obj_00277030_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00277030_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00277030_self, field_00) == 0x0, "R5Obj_00277030_self field_00");
#endif

typedef struct R5Obj_0027708c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027708c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027708c_self, field_00) == 0x0, "R5Obj_0027708c_self field_00");
#endif

typedef struct R5Obj_00277288_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00277288_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00277288_self, field_00) == 0x0, "R5Obj_00277288_self field_00");
#endif

typedef struct R5Obj_002772c8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002772c8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002772c8_self, field_00) == 0x0, "R5Obj_002772c8_self field_00");
#endif

typedef struct R5Obj_00277308_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00277308_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00277308_self, field_00) == 0x0, "R5Obj_00277308_self field_00");
#endif

typedef struct R5Obj_0027742c_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_0027742c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027742c_value, field_14) == 0x14, "R5Obj_0027742c_value field_14");
#endif

typedef struct R5Obj_0027744c_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_0027744c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027744c_value, field_14) == 0x14, "R5Obj_0027744c_value field_14");
#endif

typedef struct R5Obj_00277500_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00277500_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00277500_self, field_00) == 0x0, "R5Obj_00277500_self field_00");
#endif

typedef struct R5Obj_002776b8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002776b8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002776b8_self, field_00) == 0x0, "R5Obj_002776b8_self field_00");
#endif

typedef struct R5Obj_00277728_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00277728_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00277728_self, field_00) == 0x0, "R5Obj_00277728_self field_00");
#endif

typedef struct R5Obj_00277770_extra {
    u8 pad_14[0x14];
    void * field_14;
} R5Obj_00277770_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00277770_extra, field_14) == 0x14, "R5Obj_00277770_extra field_14");
#endif

typedef struct R5Obj_002778c8_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_002778c8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002778c8_value, field_14) == 0x14, "R5Obj_002778c8_value field_14");
#endif

typedef struct R5Obj_00277dbc_value {
    u8 pad_1c[0x1c];
    s32 field_1c;
} R5Obj_00277dbc_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00277dbc_value, field_1c) == 0x1c, "R5Obj_00277dbc_value field_1c");
#endif

typedef struct R5Obj_00277e18_value {
    u8 pad_1c[0x1c];
    s32 field_1c;
} R5Obj_00277e18_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00277e18_value, field_1c) == 0x1c, "R5Obj_00277e18_value field_1c");
#endif

typedef struct R5Obj_00277f7c_value {
    u8 pad_34[0x34];
    u32 field_34;
} R5Obj_00277f7c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00277f7c_value, field_34) == 0x34, "R5Obj_00277f7c_value field_34");
#endif

typedef struct R5Obj_00277fd0_self {
    s32 field_00;
} R5Obj_00277fd0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00277fd0_self, field_00) == 0x0, "R5Obj_00277fd0_self field_00");
#endif

typedef struct R5Obj_00278054_self {
    s32 field_00;
} R5Obj_00278054_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00278054_self, field_00) == 0x0, "R5Obj_00278054_self field_00");
#endif

typedef struct R5Obj_00278230_value {
    u8 pad_1c[0x1c];
    s32 field_1c;
} R5Obj_00278230_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00278230_value, field_1c) == 0x1c, "R5Obj_00278230_value field_1c");
#endif

typedef struct R5Obj_002784cc_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002784cc_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002784cc_third, field_00) == 0x0, "R5Obj_002784cc_third field_00");
#endif

typedef struct R5Obj_00278550_other {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_00278550_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00278550_other, field_00) == 0x0, "R5Obj_00278550_other field_00");
#endif

typedef struct R5Obj_0027863c_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027863c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027863c_other, field_00) == 0x0, "R5Obj_0027863c_other field_00");
#endif

typedef struct R5Obj_002786d4_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002786d4_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002786d4_fourth, field_00) == 0x0, "R5Obj_002786d4_fourth field_00");
#endif

typedef struct R5Obj_00278cb8_other {
    s32 field_00;
} R5Obj_00278cb8_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00278cb8_other, field_00) == 0x0, "R5Obj_00278cb8_other field_00");
#endif

typedef struct R5Obj_00278d30_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00278d30_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00278d30_fourth, field_00) == 0x0, "R5Obj_00278d30_fourth field_00");
#endif

typedef struct R5Obj_002791f8_value {
    u8 pad_2c[0x2c];
    u32 field_2c;
} R5Obj_002791f8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002791f8_value, field_2c) == 0x2c, "R5Obj_002791f8_value field_2c");
#endif

typedef struct R5Obj_0027924c_value {
    u8 pad_18[0x18];
    s32 field_18;
    u8 pad_28[0xc];
    u32 field_28;
    s32 field_2c;
    s32 field_30;
    u32 field_34;
} R5Obj_0027924c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027924c_value, field_18) == 0x18, "R5Obj_0027924c_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027924c_value, field_28) == 0x28, "R5Obj_0027924c_value field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027924c_value, field_2c) == 0x2c, "R5Obj_0027924c_value field_2c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027924c_value, field_30) == 0x30, "R5Obj_0027924c_value field_30");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027924c_value, field_34) == 0x34, "R5Obj_0027924c_value field_34");
#endif

typedef struct R5Obj_002794e4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_1c[0x18];
    u32 field_1c;
    u8 pad_28[0x8];
    u32 field_28;
} R5Obj_002794e4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002794e4_self, field_00) == 0x0, "R5Obj_002794e4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002794e4_self, field_1c) == 0x1c, "R5Obj_002794e4_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002794e4_self, field_28) == 0x28, "R5Obj_002794e4_self field_28");
#endif

typedef struct R5Obj_0027953c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_1c[0x18];
    u32 field_1c;
    u8 pad_28[0x8];
    u32 field_28;
} R5Obj_0027953c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027953c_self, field_00) == 0x0, "R5Obj_0027953c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027953c_self, field_1c) == 0x1c, "R5Obj_0027953c_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027953c_self, field_28) == 0x28, "R5Obj_0027953c_self field_28");
#endif

typedef struct R5Obj_00279594_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_1c[0x18];
    u32 field_1c;
    u8 pad_28[0x8];
    u32 field_28;
} R5Obj_00279594_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00279594_self, field_00) == 0x0, "R5Obj_00279594_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00279594_self, field_1c) == 0x1c, "R5Obj_00279594_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00279594_self, field_28) == 0x28, "R5Obj_00279594_self field_28");
#endif

typedef struct R5Obj_002795fc_value {
    u8 pad_34[0x34];
    s32 field_34;
} R5Obj_002795fc_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002795fc_value, field_34) == 0x34, "R5Obj_002795fc_value field_34");
#endif

typedef struct R5Obj_00279a34_third {
    s32 field_00;
} R5Obj_00279a34_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00279a34_third, field_00) == 0x0, "R5Obj_00279a34_third field_00");
#endif

typedef struct R5Obj_00279b1c_self {
    s32 field_00;
} R5Obj_00279b1c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00279b1c_self, field_00) == 0x0, "R5Obj_00279b1c_self field_00");
#endif

typedef struct R5Obj_00279c44_self {
    s32 field_00;
} R5Obj_00279c44_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00279c44_self, field_00) == 0x0, "R5Obj_00279c44_self field_00");
#endif

typedef struct R5Obj_00279cd8_self {
    s32 field_00;
} R5Obj_00279cd8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00279cd8_self, field_00) == 0x0, "R5Obj_00279cd8_self field_00");
#endif

typedef struct R5Obj_00279d6c_third {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_00279d6c_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00279d6c_third, field_00) == 0x0, "R5Obj_00279d6c_third field_00");
#endif

typedef struct R5Obj_00279e18_value {
    u8 pad_34[0x34];
    s32 field_34;
} R5Obj_00279e18_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00279e18_value, field_34) == 0x34, "R5Obj_00279e18_value field_34");
#endif

typedef struct R5Obj_00279f34_other {
    s32 field_00;
    s32 field_04;
} R5Obj_00279f34_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00279f34_other, field_00) == 0x0, "R5Obj_00279f34_other field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00279f34_other, field_04) == 0x4, "R5Obj_00279f34_other field_04");
#endif

typedef struct R5Obj_0027a360_other {
    s32 field_00;
} R5Obj_0027a360_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a360_other, field_00) == 0x0, "R5Obj_0027a360_other field_00");
#endif

typedef struct R5Obj_0027a450_extra {
    u8 pad_1c[0x1c];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_1c;
} R5Obj_0027a450_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a450_extra, field_1c) == 0x1c, "R5Obj_0027a450_extra field_1c");
#endif

typedef struct R5Obj_0027a450_value {
    u8 pad_1c[0x1c];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_1c;
} R5Obj_0027a450_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a450_value, field_1c) == 0x1c, "R5Obj_0027a450_value field_1c");
#endif

typedef struct R5Obj_0027a4f0_extra {
    u8 pad_1c[0x1c];
    s32 field_1c;
    u8 pad_28[0x8];
    s32 field_28;
    u8 pad_34[0x8];
    u32 field_34;
} R5Obj_0027a4f0_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a4f0_extra, field_1c) == 0x1c, "R5Obj_0027a4f0_extra field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a4f0_extra, field_28) == 0x28, "R5Obj_0027a4f0_extra field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a4f0_extra, field_34) == 0x34, "R5Obj_0027a4f0_extra field_34");
#endif

typedef struct R5Obj_0027a4f0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
    u8 pad_1c[0x4];
    u32 field_1c;
    u8 pad_24[0x4];
    u32 field_24;
    u32 field_28;
    u32 field_2c;
    u32 field_30;
    u32 field_34;
} R5Obj_0027a4f0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a4f0_self, field_00) == 0x0, "R5Obj_0027a4f0_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a4f0_self, field_14) == 0x14, "R5Obj_0027a4f0_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a4f0_self, field_1c) == 0x1c, "R5Obj_0027a4f0_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a4f0_self, field_24) == 0x24, "R5Obj_0027a4f0_self field_24");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a4f0_self, field_28) == 0x28, "R5Obj_0027a4f0_self field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a4f0_self, field_2c) == 0x2c, "R5Obj_0027a4f0_self field_2c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a4f0_self, field_30) == 0x30, "R5Obj_0027a4f0_self field_30");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a4f0_self, field_34) == 0x34, "R5Obj_0027a4f0_self field_34");
#endif

typedef struct R5Obj_0027a5e8_extra {
    u8 pad_1c[0x1c];
    s32 field_1c;
    u8 pad_28[0x8];
    s32 field_28;
    u8 pad_34[0x8];
    u32 field_34;
} R5Obj_0027a5e8_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a5e8_extra, field_1c) == 0x1c, "R5Obj_0027a5e8_extra field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a5e8_extra, field_28) == 0x28, "R5Obj_0027a5e8_extra field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a5e8_extra, field_34) == 0x34, "R5Obj_0027a5e8_extra field_34");
#endif

typedef struct R5Obj_0027a5e8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
    u8 pad_1c[0x4];
    u32 field_1c;
    u8 pad_24[0x4];
    u32 field_24;
    u32 field_28;
    u32 field_2c;
    u32 field_30;
    u32 field_34;
} R5Obj_0027a5e8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a5e8_self, field_00) == 0x0, "R5Obj_0027a5e8_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a5e8_self, field_14) == 0x14, "R5Obj_0027a5e8_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a5e8_self, field_1c) == 0x1c, "R5Obj_0027a5e8_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a5e8_self, field_24) == 0x24, "R5Obj_0027a5e8_self field_24");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a5e8_self, field_28) == 0x28, "R5Obj_0027a5e8_self field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a5e8_self, field_2c) == 0x2c, "R5Obj_0027a5e8_self field_2c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a5e8_self, field_30) == 0x30, "R5Obj_0027a5e8_self field_30");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a5e8_self, field_34) == 0x34, "R5Obj_0027a5e8_self field_34");
#endif

typedef struct R5Obj_0027a6e0_other {
    s32 field_00;
} R5Obj_0027a6e0_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a6e0_other, field_00) == 0x0, "R5Obj_0027a6e0_other field_00");
#endif

typedef struct R5Obj_0027a6e0_third {
    u32 field_00;
} R5Obj_0027a6e0_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a6e0_third, field_00) == 0x0, "R5Obj_0027a6e0_third field_00");
#endif

typedef struct R5Obj_0027a7e8_other {
    s32 field_00;
} R5Obj_0027a7e8_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a7e8_other, field_00) == 0x0, "R5Obj_0027a7e8_other field_00");
#endif

typedef struct R5Obj_0027a88c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
    u8 pad_1c[0x4];
    u32 field_1c;
    u8 pad_24[0x4];
    u32 field_24;
    u32 field_28;
    u32 field_2c;
    u32 field_30;
    u32 field_34;
} R5Obj_0027a88c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a88c_self, field_00) == 0x0, "R5Obj_0027a88c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a88c_self, field_14) == 0x14, "R5Obj_0027a88c_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a88c_self, field_1c) == 0x1c, "R5Obj_0027a88c_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a88c_self, field_24) == 0x24, "R5Obj_0027a88c_self field_24");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a88c_self, field_28) == 0x28, "R5Obj_0027a88c_self field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a88c_self, field_2c) == 0x2c, "R5Obj_0027a88c_self field_2c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a88c_self, field_30) == 0x30, "R5Obj_0027a88c_self field_30");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a88c_self, field_34) == 0x34, "R5Obj_0027a88c_self field_34");
#endif

typedef struct R5Obj_0027a914_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
    u8 pad_1c[0x4];
    u32 field_1c;
    u8 pad_24[0x4];
    u32 field_24;
    u32 field_28;
    u32 field_2c;
    u32 field_30;
    u32 field_34;
} R5Obj_0027a914_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a914_self, field_00) == 0x0, "R5Obj_0027a914_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a914_self, field_14) == 0x14, "R5Obj_0027a914_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a914_self, field_1c) == 0x1c, "R5Obj_0027a914_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a914_self, field_24) == 0x24, "R5Obj_0027a914_self field_24");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a914_self, field_28) == 0x28, "R5Obj_0027a914_self field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a914_self, field_2c) == 0x2c, "R5Obj_0027a914_self field_2c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a914_self, field_30) == 0x30, "R5Obj_0027a914_self field_30");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027a914_self, field_34) == 0x34, "R5Obj_0027a914_self field_34");
#endif

typedef struct R5Obj_0027ab58_flags {
    u8 pad_04[0x4];
    void * field_04;
    void * field_08;
} R5Obj_0027ab58_flags;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027ab58_flags, field_04) == 0x4, "R5Obj_0027ab58_flags field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027ab58_flags, field_08) == 0x8, "R5Obj_0027ab58_flags field_08");
#endif

typedef struct R5Obj_0027ad20_fourth {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_0027ad20_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027ad20_fourth, field_00) == 0x0, "R5Obj_0027ad20_fourth field_00");
#endif

typedef struct R5Obj_0027b140_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027b140_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027b140_fourth, field_00) == 0x0, "R5Obj_0027b140_fourth field_00");
#endif

typedef struct R5Obj_0027b3d0_fourth {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_0027b3d0_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027b3d0_fourth, field_00) == 0x0, "R5Obj_0027b3d0_fourth field_00");
#endif

typedef struct R5Obj_0027b5fc_self {
    s32 field_00;
} R5Obj_0027b5fc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027b5fc_self, field_00) == 0x0, "R5Obj_0027b5fc_self field_00");
#endif

typedef struct R5Obj_0027b8e8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027b8e8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027b8e8_self, field_00) == 0x0, "R5Obj_0027b8e8_self field_00");
#endif

typedef struct R5Obj_0027c244_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027c244_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027c244_self, field_00) == 0x0, "R5Obj_0027c244_self field_00");
#endif

typedef struct R5Obj_0027c37c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027c37c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027c37c_self, field_00) == 0x0, "R5Obj_0027c37c_self field_00");
#endif

typedef struct R5Obj_0027c468_extra {
    u8 pad_18[0x18];
    s32 field_18;
} R5Obj_0027c468_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027c468_extra, field_18) == 0x18, "R5Obj_0027c468_extra field_18");
#endif

typedef struct R5Obj_0027c5ac_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027c5ac_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027c5ac_self, field_00) == 0x0, "R5Obj_0027c5ac_self field_00");
#endif

typedef struct R5Obj_0027c608_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027c608_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027c608_self, field_00) == 0x0, "R5Obj_0027c608_self field_00");
#endif

typedef struct R5Obj_0027c66c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027c66c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027c66c_self, field_00) == 0x0, "R5Obj_0027c66c_self field_00");
#endif

typedef struct R5Obj_0027c6d0_value {
    u8 pad_18[0x18];
    void * field_18;
} R5Obj_0027c6d0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027c6d0_value, field_18) == 0x18, "R5Obj_0027c6d0_value field_18");
#endif

typedef struct R5Obj_0027c7d0_value {
    u8 pad_18[0x18];
    void * field_18;
} R5Obj_0027c7d0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027c7d0_value, field_18) == 0x18, "R5Obj_0027c7d0_value field_18");
#endif

typedef struct R5Obj_0027c91c_other {
    s32 field_00;
} R5Obj_0027c91c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027c91c_other, field_00) == 0x0, "R5Obj_0027c91c_other field_00");
#endif

typedef struct R5Obj_0027c91c_value {
    u8 pad_14[0x14];
    s32 field_14;
    s32 field_18;
} R5Obj_0027c91c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027c91c_value, field_14) == 0x14, "R5Obj_0027c91c_value field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027c91c_value, field_18) == 0x18, "R5Obj_0027c91c_value field_18");
#endif

typedef struct R5Obj_0027c9a8_other {
    s32 field_00;
} R5Obj_0027c9a8_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027c9a8_other, field_00) == 0x0, "R5Obj_0027c9a8_other field_00");
#endif

typedef struct R5Obj_0027c9a8_value {
    u8 pad_14[0x14];
    s32 field_14;
    s32 field_18;
} R5Obj_0027c9a8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027c9a8_value, field_14) == 0x14, "R5Obj_0027c9a8_value field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027c9a8_value, field_18) == 0x18, "R5Obj_0027c9a8_value field_18");
#endif

typedef struct R5Obj_0027ca34_other {
    s32 field_00;
} R5Obj_0027ca34_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027ca34_other, field_00) == 0x0, "R5Obj_0027ca34_other field_00");
#endif

typedef struct R5Obj_0027ccb8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027ccb8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027ccb8_self, field_00) == 0x0, "R5Obj_0027ccb8_self field_00");
#endif

typedef struct R5Obj_0027ccf8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027ccf8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027ccf8_self, field_00) == 0x0, "R5Obj_0027ccf8_self field_00");
#endif

typedef struct R5Obj_0027cd38_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027cd38_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027cd38_self, field_00) == 0x0, "R5Obj_0027cd38_self field_00");
#endif

typedef struct R5Obj_0027cfac_extra {
    u8 pad_20[0x20];
    u32 field_20;
} R5Obj_0027cfac_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027cfac_extra, field_20) == 0x20, "R5Obj_0027cfac_extra field_20");
#endif

typedef struct R5Obj_0027d174_other {
    s32 field_00;
} R5Obj_0027d174_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027d174_other, field_00) == 0x0, "R5Obj_0027d174_other field_00");
#endif

typedef struct R5Obj_0027d1e0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_1c[0x18];
    u32 field_1c;
} R5Obj_0027d1e0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027d1e0_self, field_00) == 0x0, "R5Obj_0027d1e0_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027d1e0_self, field_1c) == 0x1c, "R5Obj_0027d1e0_self field_1c");
#endif

typedef struct R5Obj_0027d23c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_1c[0x18];
    u32 field_1c;
} R5Obj_0027d23c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027d23c_self, field_00) == 0x0, "R5Obj_0027d23c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027d23c_self, field_1c) == 0x1c, "R5Obj_0027d23c_self field_1c");
#endif

typedef struct R5Obj_0027d288_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_1c[0x18];
    u32 field_1c;
} R5Obj_0027d288_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027d288_self, field_00) == 0x0, "R5Obj_0027d288_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027d288_self, field_1c) == 0x1c, "R5Obj_0027d288_self field_1c");
#endif

typedef struct R5Obj_0027d380_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
    u32 field_28;
} R5Obj_0027d380_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027d380_self, field_00) == 0x0, "R5Obj_0027d380_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027d380_self, field_14) == 0x14, "R5Obj_0027d380_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027d380_self, field_18) == 0x18, "R5Obj_0027d380_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027d380_self, field_1c) == 0x1c, "R5Obj_0027d380_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027d380_self, field_20) == 0x20, "R5Obj_0027d380_self field_20");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027d380_self, field_24) == 0x24, "R5Obj_0027d380_self field_24");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027d380_self, field_28) == 0x28, "R5Obj_0027d380_self field_28");
#endif

typedef struct R5Obj_0027d494_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
    u32 field_28;
} R5Obj_0027d494_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027d494_self, field_00) == 0x0, "R5Obj_0027d494_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027d494_self, field_14) == 0x14, "R5Obj_0027d494_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027d494_self, field_18) == 0x18, "R5Obj_0027d494_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027d494_self, field_1c) == 0x1c, "R5Obj_0027d494_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027d494_self, field_20) == 0x20, "R5Obj_0027d494_self field_20");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027d494_self, field_24) == 0x24, "R5Obj_0027d494_self field_24");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027d494_self, field_28) == 0x28, "R5Obj_0027d494_self field_28");
#endif

typedef struct R5Obj_0027d548_fourth {
    u32 field_00;
} R5Obj_0027d548_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027d548_fourth, field_00) == 0x0, "R5Obj_0027d548_fourth field_00");
#endif

typedef struct R5Obj_0027d6c4_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027d6c4_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027d6c4_other, field_00) == 0x0, "R5Obj_0027d6c4_other field_00");
#endif

typedef struct R5Obj_0027d6c4_value {
    u8 pad_20[0x20];
    s32 field_20;
} R5Obj_0027d6c4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027d6c4_value, field_20) == 0x20, "R5Obj_0027d6c4_value field_20");
#endif

typedef struct R5Obj_0027d8a0_extra {
    u8 pad_28[0x28];
    s32 field_28;
    u8 pad_30[0x4];
    void * field_30;
} R5Obj_0027d8a0_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027d8a0_extra, field_28) == 0x28, "R5Obj_0027d8a0_extra field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027d8a0_extra, field_30) == 0x30, "R5Obj_0027d8a0_extra field_30");
#endif

typedef struct R5Obj_0027d8a0_third {
    s32 field_00;
} R5Obj_0027d8a0_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027d8a0_third, field_00) == 0x0, "R5Obj_0027d8a0_third field_00");
#endif

typedef struct R5Obj_0027deb4_value {
    u8 pad_1c[0x1c];
    u32 field_1c;
    union {
        s32 m_s32;
        void * m_ptr;
    } field_20;
    union {
        s32 m_s32;
        void * m_ptr;
    } field_24;
    u32 field_28;
} R5Obj_0027deb4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027deb4_value, field_1c) == 0x1c, "R5Obj_0027deb4_value field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027deb4_value, field_20) == 0x20, "R5Obj_0027deb4_value field_20");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027deb4_value, field_24) == 0x24, "R5Obj_0027deb4_value field_24");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027deb4_value, field_28) == 0x28, "R5Obj_0027deb4_value field_28");
#endif

typedef struct R5Obj_0027df80_value {
    u8 pad_28[0x28];
    s32 field_28;
} R5Obj_0027df80_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027df80_value, field_28) == 0x28, "R5Obj_0027df80_value field_28");
#endif

typedef struct R5Obj_0027e07c_self {
    s32 field_00;
} R5Obj_0027e07c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027e07c_self, field_00) == 0x0, "R5Obj_0027e07c_self field_00");
#endif

typedef struct R5Obj_0027e20c_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_0027e20c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027e20c_value, field_14) == 0x14, "R5Obj_0027e20c_value field_14");
#endif

typedef struct R5Obj_0027e594_other {
    s32 field_00;
    u8 pad_20[0x1c];
    union {
        s32 m_s32;
        void * m_ptr;
    } field_20;
    u8 pad_28[0x4];
    s32 field_28;
} R5Obj_0027e594_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027e594_other, field_00) == 0x0, "R5Obj_0027e594_other field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027e594_other, field_20) == 0x20, "R5Obj_0027e594_other field_20");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027e594_other, field_28) == 0x28, "R5Obj_0027e594_other field_28");
#endif

typedef struct R5Obj_0027e864_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_0027e864_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027e864_value, field_14) == 0x14, "R5Obj_0027e864_value field_14");
#endif

typedef struct R5Obj_0027eaa0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_18[0x14];
    u32 field_18;
    u32 field_1c;
} R5Obj_0027eaa0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027eaa0_self, field_00) == 0x0, "R5Obj_0027eaa0_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027eaa0_self, field_18) == 0x18, "R5Obj_0027eaa0_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027eaa0_self, field_1c) == 0x1c, "R5Obj_0027eaa0_self field_1c");
#endif

typedef struct R5Obj_0027eaf0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_18[0x14];
    u32 field_18;
    u32 field_1c;
} R5Obj_0027eaf0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027eaf0_self, field_00) == 0x0, "R5Obj_0027eaf0_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027eaf0_self, field_18) == 0x18, "R5Obj_0027eaf0_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027eaf0_self, field_1c) == 0x1c, "R5Obj_0027eaf0_self field_1c");
#endif

typedef struct R5Obj_0027eb40_extra {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_0027eb40_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027eb40_extra, field_18) == 0x18, "R5Obj_0027eb40_extra field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027eb40_extra, field_1c) == 0x1c, "R5Obj_0027eb40_extra field_1c");
#endif

typedef struct R5Obj_0027eb40_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_18[0x14];
    u32 field_18;
    u32 field_1c;
} R5Obj_0027eb40_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027eb40_self, field_00) == 0x0, "R5Obj_0027eb40_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027eb40_self, field_18) == 0x18, "R5Obj_0027eb40_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027eb40_self, field_1c) == 0x1c, "R5Obj_0027eb40_self field_1c");
#endif

typedef struct R5Obj_0027eb8c_extra {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_0027eb8c_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027eb8c_extra, field_18) == 0x18, "R5Obj_0027eb8c_extra field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027eb8c_extra, field_1c) == 0x1c, "R5Obj_0027eb8c_extra field_1c");
#endif

typedef struct R5Obj_0027eb8c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_18[0x14];
    u32 field_18;
    u32 field_1c;
} R5Obj_0027eb8c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027eb8c_self, field_00) == 0x0, "R5Obj_0027eb8c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027eb8c_self, field_18) == 0x18, "R5Obj_0027eb8c_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027eb8c_self, field_1c) == 0x1c, "R5Obj_0027eb8c_self field_1c");
#endif

typedef struct R5Obj_0027ebd8_extra {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_0027ebd8_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027ebd8_extra, field_18) == 0x18, "R5Obj_0027ebd8_extra field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027ebd8_extra, field_1c) == 0x1c, "R5Obj_0027ebd8_extra field_1c");
#endif

typedef struct R5Obj_0027ebd8_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_0027ebd8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027ebd8_value, field_18) == 0x18, "R5Obj_0027ebd8_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027ebd8_value, field_1c) == 0x1c, "R5Obj_0027ebd8_value field_1c");
#endif

typedef struct R5Obj_0027eca0_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_0027eca0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027eca0_value, field_18) == 0x18, "R5Obj_0027eca0_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027eca0_value, field_1c) == 0x1c, "R5Obj_0027eca0_value field_1c");
#endif

typedef struct R5Obj_0027ecc0_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_0027ecc0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027ecc0_value, field_18) == 0x18, "R5Obj_0027ecc0_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027ecc0_value, field_1c) == 0x1c, "R5Obj_0027ecc0_value field_1c");
#endif

typedef struct R5Obj_0027ece0_self {
    s32 field_00;
} R5Obj_0027ece0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027ece0_self, field_00) == 0x0, "R5Obj_0027ece0_self field_00");
#endif

typedef struct R5Obj_0027ed30_self {
    s32 field_00;
} R5Obj_0027ed30_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027ed30_self, field_00) == 0x0, "R5Obj_0027ed30_self field_00");
#endif

typedef struct R5Obj_0027ee68_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027ee68_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027ee68_other, field_00) == 0x0, "R5Obj_0027ee68_other field_00");
#endif

typedef struct R5Obj_0027eec0_other {
    s32 field_00;
} R5Obj_0027eec0_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027eec0_other, field_00) == 0x0, "R5Obj_0027eec0_other field_00");
#endif

typedef struct R5Obj_0027efb0_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027efb0_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027efb0_fourth, field_00) == 0x0, "R5Obj_0027efb0_fourth field_00");
#endif

typedef struct R5Obj_0027f084_other {
    s32 field_00;
} R5Obj_0027f084_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027f084_other, field_00) == 0x0, "R5Obj_0027f084_other field_00");
#endif

typedef struct R5Obj_0027f1d0_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027f1d0_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027f1d0_third, field_00) == 0x0, "R5Obj_0027f1d0_third field_00");
#endif

typedef struct R5Obj_0027f248_extra {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_0027f248_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027f248_extra, field_18) == 0x18, "R5Obj_0027f248_extra field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027f248_extra, field_1c) == 0x1c, "R5Obj_0027f248_extra field_1c");
#endif

typedef struct R5Obj_0027f390_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027f390_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027f390_self, field_00) == 0x0, "R5Obj_0027f390_self field_00");
#endif

typedef struct R5Obj_0027f3dc_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027f3dc_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027f3dc_fourth, field_00) == 0x0, "R5Obj_0027f3dc_fourth field_00");
#endif

typedef struct R5Obj_0027f474_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027f474_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027f474_fourth, field_00) == 0x0, "R5Obj_0027f474_fourth field_00");
#endif

typedef struct R5Obj_0027f50c_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027f50c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027f50c_fourth, field_00) == 0x0, "R5Obj_0027f50c_fourth field_00");
#endif

typedef struct R5Obj_0027f5b0_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027f5b0_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027f5b0_fourth, field_00) == 0x0, "R5Obj_0027f5b0_fourth field_00");
#endif

typedef struct R5Obj_0027f5b0_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_0027f5b0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027f5b0_value, field_18) == 0x18, "R5Obj_0027f5b0_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027f5b0_value, field_1c) == 0x1c, "R5Obj_0027f5b0_value field_1c");
#endif

typedef struct R5Obj_0027f684_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027f684_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027f684_fourth, field_00) == 0x0, "R5Obj_0027f684_fourth field_00");
#endif

typedef struct R5Obj_0027f684_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_0027f684_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027f684_value, field_18) == 0x18, "R5Obj_0027f684_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027f684_value, field_1c) == 0x1c, "R5Obj_0027f684_value field_1c");
#endif

typedef struct R5Obj_0027f758_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027f758_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027f758_fourth, field_00) == 0x0, "R5Obj_0027f758_fourth field_00");
#endif

typedef struct R5Obj_0027f758_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_0027f758_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027f758_value, field_18) == 0x18, "R5Obj_0027f758_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027f758_value, field_1c) == 0x1c, "R5Obj_0027f758_value field_1c");
#endif

typedef struct R5Obj_0027f824_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027f824_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027f824_fourth, field_00) == 0x0, "R5Obj_0027f824_fourth field_00");
#endif

typedef struct R5Obj_0027f8c0_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027f8c0_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027f8c0_fourth, field_00) == 0x0, "R5Obj_0027f8c0_fourth field_00");
#endif

typedef struct R5Obj_0027f960_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027f960_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027f960_fourth, field_00) == 0x0, "R5Obj_0027f960_fourth field_00");
#endif

typedef struct R5Obj_0027f960_value {
    u8 pad_18[0x18];
    u32 field_18;
    s32 field_1c;
} R5Obj_0027f960_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027f960_value, field_18) == 0x18, "R5Obj_0027f960_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027f960_value, field_1c) == 0x1c, "R5Obj_0027f960_value field_1c");
#endif

typedef struct R5Obj_0027fa10_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027fa10_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027fa10_fourth, field_00) == 0x0, "R5Obj_0027fa10_fourth field_00");
#endif

typedef struct R5Obj_0027fa10_value {
    u8 pad_18[0x18];
    u32 field_18;
    s32 field_1c;
} R5Obj_0027fa10_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027fa10_value, field_18) == 0x18, "R5Obj_0027fa10_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027fa10_value, field_1c) == 0x1c, "R5Obj_0027fa10_value field_1c");
#endif

typedef struct R5Obj_0027fac0_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027fac0_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027fac0_fourth, field_00) == 0x0, "R5Obj_0027fac0_fourth field_00");
#endif

typedef struct R5Obj_0027fac0_value {
    u8 pad_18[0x18];
    u32 field_18;
    s32 field_1c;
} R5Obj_0027fac0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027fac0_value, field_18) == 0x18, "R5Obj_0027fac0_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027fac0_value, field_1c) == 0x1c, "R5Obj_0027fac0_value field_1c");
#endif

typedef struct R5Obj_0027fb70_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027fb70_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027fb70_fourth, field_00) == 0x0, "R5Obj_0027fb70_fourth field_00");
#endif

typedef struct R5Obj_0027fb70_value {
    u8 pad_18[0x18];
    u32 field_18;
    s32 field_1c;
} R5Obj_0027fb70_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027fb70_value, field_18) == 0x18, "R5Obj_0027fb70_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027fb70_value, field_1c) == 0x1c, "R5Obj_0027fb70_value field_1c");
#endif

typedef struct R5Obj_0027fc20_value {
    u8 pad_18[0x18];
    s32 field_18;
    s32 field_1c;
} R5Obj_0027fc20_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027fc20_value, field_18) == 0x18, "R5Obj_0027fc20_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027fc20_value, field_1c) == 0x1c, "R5Obj_0027fc20_value field_1c");
#endif

typedef struct R5Obj_0027fc70_value {
    u8 pad_18[0x18];
    s32 field_18;
    s32 field_1c;
} R5Obj_0027fc70_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027fc70_value, field_18) == 0x18, "R5Obj_0027fc70_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027fc70_value, field_1c) == 0x1c, "R5Obj_0027fc70_value field_1c");
#endif

typedef struct R5Obj_0027fcc8_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_0027fcc8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027fcc8_value, field_18) == 0x18, "R5Obj_0027fcc8_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027fcc8_value, field_1c) == 0x1c, "R5Obj_0027fcc8_value field_1c");
#endif

typedef struct R5Obj_0027fd10_value {
    u8 pad_18[0x18];
    u32 field_18;
    union {
        u32 m_u32;
        s32 m_s32;
    } field_1c;
} R5Obj_0027fd10_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027fd10_value, field_18) == 0x18, "R5Obj_0027fd10_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027fd10_value, field_1c) == 0x1c, "R5Obj_0027fd10_value field_1c");
#endif

typedef struct R5Obj_0027fd70_value {
    u8 pad_18[0x18];
    u32 field_18;
    union {
        u32 m_u32;
        s32 m_s32;
    } field_1c;
} R5Obj_0027fd70_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027fd70_value, field_18) == 0x18, "R5Obj_0027fd70_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027fd70_value, field_1c) == 0x1c, "R5Obj_0027fd70_value field_1c");
#endif

typedef struct R5Obj_0027fdd4_value {
    u8 pad_18[0x18];
    u32 field_18;
    union {
        u32 m_u32;
        s32 m_s32;
    } field_1c;
} R5Obj_0027fdd4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027fdd4_value, field_18) == 0x18, "R5Obj_0027fdd4_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027fdd4_value, field_1c) == 0x1c, "R5Obj_0027fdd4_value field_1c");
#endif

typedef struct R5Obj_0027fe34_value {
    u8 pad_18[0x18];
    u32 field_18;
    union {
        u32 m_u32;
        s32 m_s32;
    } field_1c;
} R5Obj_0027fe34_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027fe34_value, field_18) == 0x18, "R5Obj_0027fe34_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027fe34_value, field_1c) == 0x1c, "R5Obj_0027fe34_value field_1c");
#endif

typedef struct R5Obj_0027fe98_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027fe98_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027fe98_fourth, field_00) == 0x0, "R5Obj_0027fe98_fourth field_00");
#endif

typedef struct R5Obj_0027ff28_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027ff28_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027ff28_fourth, field_00) == 0x0, "R5Obj_0027ff28_fourth field_00");
#endif

typedef struct R5Obj_0027ffb8_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0027ffb8_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027ffb8_fourth, field_00) == 0x0, "R5Obj_0027ffb8_fourth field_00");
#endif

extern u8 r5_sym_004acc50[];
extern u8 r5_sym_004acc5c[];
extern u8 r5_sym_004accac[];
extern u8 r5_sym_004accb0[];
extern u8 r5_sym_004acd0c[];
extern u8 r5_sym_004acd70[];
extern u8 r5_sym_004acd74[];
extern u8 r5_sym_004acd78[];
extern u8 r5_sym_004acd94[];
extern u8 r5_sym_004acdd0[];
extern u8 r5_sym_004acec8[];
extern u8 r5_sym_004acecc[];
extern u8 r5_sym_004aced0[];
extern u8 r5_sym_004ad2f0[];
extern u8 r5_sym_004ad2fc[];
extern u8 r5_sym_004ad300[];
extern u8 r5_sym_004ad4a4[];
extern u8 r5_sym_004ad4b4[];
extern u8 r5_sym_004ad4b8[];
extern u8 r5_sym_004ad534[];
extern u8 r5_sym_004ad58c[];
extern u8 r5_sym_004ad5fc[];
extern u8 r5_sym_004ad664[];
extern u8 r5_sym_004ad668[];
extern u8 r5_sym_004ad66c[];
extern u8 r5_sym_004ad670[];
extern u8 r5_sym_004ad674[];
extern u8 r5_sym_004ad678[];
extern u8 r5_sym_004ad67c[];
extern u8 r5_sym_004ad680[];
extern u8 r5_sym_004ad688[];
extern u8 r5_sym_004f2ed8[];
extern u8 r5_sym_004f2f34[];
extern u8 r5_sym_004f2fa0[];
extern u8 r5_sym_004f2fdc[];
extern u8 r5_sym_004f305c[];
extern u8 r5_sym_004fb05c[];
extern u8 r5_sym_004fb3f8[];
extern u8 r5_sym_004fb40c[];
extern u8 r5_sym_004fb414[];
extern u8 r5_sym_004fb450[];
extern u8 r5_sym_004fb47c[];
extern u8 r5_sym_004fb498[];
extern u8 r5_sym_004fb4b4[];
extern u8 r5_sym_00570fd0[];
extern u8 r5_sym_00570fdc[];
extern u8 r5_sym_00272b50[];
extern u8 r5_sym_00272b74[];
extern u8 r5_sym_00276d80[];
extern u8 r5_sym_00276da0[];
extern u8 r5_sym_00276dc4[];
extern u8 r5_sym_00277420[];
extern u8 r5_sym_0027c3dc[];
extern u8 r5_sym_0027c400[];
extern u8 r5_sym_0027cec4[];
extern u8 r5_sym_0027cee4[];
extern u8 r5_sym_0027cf08[];
extern u8 r5_sym_0027cf14[];
extern u8 r5_sym_0027e588[];
extern u8 r5_sym_0027ea70[];
extern u8 r5_sym_0027ea94[];
extern u8 r5_sym_00280394[];
extern u8 r5_dataptr_004db7c8[];
extern u8 r5_dataptr_004db804[];
extern u8 r5_dataptr_004b2b88[];
extern u8 r5_dataptr_004b2da8[];
extern u8 r5_dataptr_004b4798[];
extern u8 r5_dataptr_004b7d00[];
extern u8 r5_dataptr_004cba70[];
extern u8 r5_dataptr_004cdf30[];
extern u8 r5_dataptr_004ce2b8[];
extern u8 r5_dataptr_004ce758[];
extern u8 r5_dataptr_004cfa18[];
extern u8 r5_dataptr_004cfa58[];
extern u8 r5_dataptr_004cfaa0[];
extern u8 r5_dataptr_004cfae8[];
extern u8 r5_dataptr_004cfc58[];
extern u8 r5_dataptr_004d00c8[];
extern u8 r5_dataptr_004d0108[];
extern u8 r5_dataptr_004d0120[];
extern u8 r5_dataptr_004d0168[];
extern u8 r5_dataptr_004d01c8[];
extern u8 r5_dataptr_004d0658[];
extern u8 r5_strptr_004db7cc[];
extern u8 r5_sym_00000000[];
extern u8 r5_str_004ad348[];
extern u8 r5_str_004ace7c[];
extern u8 r5_str_004ad368[];
extern u8 r5_str_004acca4[];
extern u8 r5_str_004ad6c0[];
extern u8 r5_str_004ad538[];
extern u8 r5_str_004ad524[];
extern u8 r5_str_004ad30c[];
extern u8 r5_str_004ad2b8[];
extern u8 r5_str_004ad360[];
extern u8 r5_str_004acba8[];
extern u8 r5_str_004acc20[];
extern u8 r5_str_004acd54[];
extern u8 r5_str_004ace38[];
extern u8 r5_str_004ad350[];
extern u8 r5_str_004ad5a0[];
extern u8 r5_str_004ad68c[];
extern u8 r5_str_004acc8c[];
extern u8 r5_str_004acd10[];
extern u8 r5_str_004ace88[];
extern u8 r5_str_004ad4e0[];
extern u8 r5_str_004ace6c[];
extern u8 r5_str_004ad304[];
extern u8 r5_str_004ad358[];
extern u8 r5_str_004ad514[];
extern u8 r5_str_004ad2e0[];
extern u8 r5_str_004ad4a8[];
extern u8 r5_str_004acd5c[];
extern u8 r5_str_004accf8[];
extern u8 r5_str_004acc94[];
extern u8 r5_str_004acc40[];
extern u8 r5_str_004acc54[];
extern u8 r5_str_004ad2f4[];
extern u8 r5_str_004ad5ec[];
extern u8 r5_str_004ad694[];
extern u8 r5_str_004ad4d0[];
extern u8 r5_str_004ad22c[];
extern u8 r5_str_004ace40[];

void r5_getter_00270004(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_00270084(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_00270104(u8 *value, u8 *other);
u32 r5_getter_002702f8(u8 *value, u8 *extra, u32 extra3, u32 extra4);
u32 r5_fn_00270394(u8 *value, u8 *other, u32 extra3, u32 extra4);
void r5_fn_00270418(u8 *value, u32 extra2, u32 extra3, u32 extra4);
void r5_vtable_init_00270468(u8 *self, u32 extra, u8 *count);
void r5_vtable_init_002704ac(u8 *self, u32 extra, u8 *count);
void r5_fn_002704f0(u8 *value, u32 extra, u32 count, u32 extra4);
void r5_vtable_init_002705f0(u8 *self);
void r5_vtable_init_00270660(u8 *self);
void r5_getter_002706a8(u8 *value, u8 *other);
void r5_fn_00270758(u8 *value, u32 extra, u8 *third);
u32 r5_fn_0027081c(u8 *value, u8 *extra, u32 extra3, u32 extra4);
void r5_fn_00270974(u8 *value, u32 extra2, u32 extra3, u32 extra4);
void r5_vtable_init_002709c4(u8 *self, u32 extra, u8 *count);
void r5_vtable_init_00270a08(u8 *self, u32 extra, u8 *count);
void r5_fn_00270abc(s32 value, u8 *other, u32 count, u32 flags, u32 kind);
u32 r5_fn_00270b34(u8 *value, u8 *extra, u32 extra3, u32 extra4);
void r5_fn_00270cf4(s32 value, u8 *other, u32 count, u32 flags, u32 kind);
void r5_vtable_init_00270db4(u8 *self);
void r5_vtable_init_00270e24(u8 *self);
void r5_fn_00270e6c(u8 *value, u32 extra2, u32 extra3, u32 extra4);
void r5_vtable_init_00270ebc(u8 *self, u32 extra, u8 *count);
void r5_vtable_init_00270f70(u8 *self, u32 extra, u8 *count);
u32 r5_fn_00270fb4(u8 *value, u32 extra, u32 extra3, u32 extra4);
void r5_fn_002710a4(s32 value, u8 *other, u32 count, u32 flags);
void r5_fn_00271124(u8 *value, u32 extra, u32 count, u32 extra4);
void r5_fn_00271194(s32 value, u8 *other, u32 count, u32 flags);
void r5_vtable_init_00271264(u8 *self);
void r5_vtable_init_002712d4(u8 *self);
u32 r5_getter_0027131c(u8 *value, u8 *extra, u32 extra3, u32 extra4);
void r5_fn_00271410(s32 value, u8 *extra, u8 *third);
void r5_fn_0027146c(s32 value, u8 *other, u8 *count);
void r5_vtable_init_00271524(u8 *self);
void r5_vtable_init_00271564(u8 *self);
void r5_vtable_init_002715b4(u8 *self, u8 *other, u32 count, u8 *flags);
void r5_vtable_init_00271738(u8 *self, u8 *other, u32 count, u8 *flags);
void r5_fn_002718bc(u8 *value, u8 *extra, u32 count, u32 flags);
void r5_fn_0027193c(u8 *value, u8 *extra, u32 count, u32 flags);
u32 r5_fn_002719e0(u8 *value, u8 *other, s32 count);
u32 r5_fn_00271a14(u8 *value, u8 *extra);
u32 r5_fn_00271a54(u8 *value, u8 *extra);
void r5_fn_00271a88(u8 *self);
void r5_fn_00271ae0(u8 *self);
void r5_fn_00271b38(u8 *self, u8 *extra);
void r5_fn_00271bdc(u8 *self, u8 *extra);
void r5_fn_00271c80(u8 *self, u8 *other);
void r5_fn_00271d04(u8 *self, u8 *other);
s32 r5_fn_00271d88(s32 value, s32 extra);
void r5_fn_00271db8(u8 *self, u32 extra2, u32 extra3, u32 extra4);
void r5_fn_00271ed8(u8 *self);
void r5_fn_002720b4(u8 *self, u8 *other, u32 extra3);
void r5_getter_00272330(u8 *value, u8 *other, u32 extra3, u32 extra4);
void r5_fn_00272724(u8 *self, u32 extra2);
void r5_fn_00272744(u8 *self, u32 extra2);
void r5_getter_00272764(u8 *self, u32 extra2);
void r5_fn_0027277c(u8 *value, u8 *extra);
void r5_getter_002727ec(u8 *self, u8 *extra, u32 count, u32 flags, u32 kind, u32 index, u32 size, u32 mode);
void r5_fn_00272aa0(u8 *value, u32 extra2, u32 extra3, u32 extra4);
void r5_vtable_init_00272acc(u8 *self);
void r5_vtable_init_00272b04(u8 *self);
void r5_fn_00272b50(void);
u32 r5_fn_00272c88(u8 *value, u32 extra2, u32 extra3, u32 extra4);
u32 r5_fn_00272cb8(u8 *value, u32 extra2, u32 extra3, u32 extra4);
u8 * r5_fn_00272d00(u8 *self);
u32 r5_ret_00272df8(void);
u32 r5_fn_00272e0c(u8 *value);
void r5_fn_00272e3c(u8 *self, u32 extra, u32 count);
void r5_fn_00272e94(u8 *self, u32 extra, u32 count, u32 flags);
u32 r5_fn_00272f20(u8 *self, s32 extra);
void r5_fn_00272f94(s32 value, s32 extra);
void r5_fn_00272fe4(void);
u32 r5_fn_00272ff0(u8 *value, u32 extra, u32 extra3, u32 extra4);
u32 r5_vtable_init_00273020(u8 *value, u8 *other, u32 extra3, u32 extra4);
u32 r5_fn_002732e4(u8 *value, u32 extra, u32 count, u32 extra4);
void r5_fn_002733b8(u32 value, u32 extra2, u32 extra3, u32 extra4);
u8 * r5_fn_00273444(u8 *self, u8 *other);
u32 r5_fn_002734b0(u8 *self, u32 extra, u32 count, u32 extra4);
u32 r5_fn_0027361c(u8 *self, u32 extra, u32 count, u32 extra4);
u32 r5_fn_002736f8(u8 *value, u32 extra, u32 count, u32 extra4);
u32 r5_fn_002737cc(u8 *value, u32 extra, u32 extra3, u32 extra4);
void r5_fn_00273be4(u32 value, u32 extra, s32 count, u32 flags);
void r5_fn_00273cec(u32 value, u8 *other, u32 count, u32 flags);
void r5_getter_00273ff8(u8 *value);
void r5_getter_0027405c(u8 *value);
void r5_vtable_init_002740b0(u8 *self);
void r5_vtable_init_0027410c(u8 *self);
void r5_vtable_init_00274168(u8 *self);
s32 r5_getter_002741d4(u8 *value, u8 *extra, u32 extra3);
void r5_vtable_init_002742d8(u8 *self, u8 *extra, u32 extra3);
void r5_vtable_init_002743b4(u8 *self, u8 *extra, u32 extra3);
u32 r5_fn_00274490(u8 *value, u8 *other, u32 extra3, u32 extra4);
void r5_fn_00274964(u8 *self, u32 extra2, u32 extra3, u32 extra4);
void r5_fn_002749d8(u8 *self, u8 *other);
void r5_fn_00274a4c(u8 *self, u8 *other, u32 extra3, u32 extra4);
void r5_getter_00274b20(u8 *self, u8 *other);
void r5_getter_00274b84(u8 *self, u8 *other);
void r5_fn_00274be8(u8 *self, u8 *other, u32 extra3, u32 extra4);
void r5_fn_00274d20(u8 *self, u8 *other);
void r5_fn_00274df8(u8 *self, u8 *other);
void r5_fn_00274e6c(u8 *self, u8 *other);
void r5_fn_00274f54(u8 *self, u8 *other, u32 extra3, u32 extra4);
void r5_fn_00274fcc(u8 *self, u8 *other);
void r5_fn_00275040(u8 *self, u8 *other);
void r5_fn_002750b4(u8 *self, u8 *other);
void r5_fn_00275214(u8 *self, u8 *other);
void r5_vtable_init_00275354(u8 *self, u8 *other, u32 extra3, u32 extra4);
void r5_fn_00275420(u8 *self, u8 *other, u32 count, u32 flags);
void r5_fn_002754ac(u8 *self, u8 *other, s32 count);
void r5_fn_0027551c(u32 value, u8 *other, s32 count, u8 *fourth);
void r5_fn_0027572c(u8 *self, u8 *other);
void r5_fn_002757a0(u8 *self, u8 *other, s32 count, u8 *fourth);
void r5_fn_00275a0c(u8 *self, u8 *other, u8 *third);
void r5_fn_00275a5c(u8 *self, u8 *other, u8 *third);
void r5_fn_00275d80(u32 value, u8 *other, u32 extra3, u32 extra4);
void r5_getter_00275dd4(u8 *value, u8 *other, u8 *third, u8 *fourth);
void r5_getter_002760d8(u8 *value, u8 *other, u8 *third);
void r5_getter_002763d4(u8 *value, u8 *extra);
void r5_fn_00276dd0(s32 value);
void r5_fn_00276dec(s32 value, s32 extra);
void r5_fn_00276e3c(void);
u8 r5_fn_00276f84(u8 *value, u8 *other);
void r5_vtable_init_00277030(u8 *self, u32 extra, u8 *count, u8 *flags);
void r5_vtable_init_0027708c(u8 *self, u32 extra, u8 *count, u8 *flags);
void r5_fn_00277168(u8 *value, u8 *extra, u32 extra3, u32 extra4);
void r5_fn_002771a8(u8 *value, u8 *extra, u32 extra3, u32 extra4);
void r5_vtable_init_00277288(u8 *self);
void r5_vtable_init_002772c8(u8 *self);
void r5_vtable_init_00277308(u8 *self);
void r5_getter_0027742c(u8 *value, u8 *extra);
void r5_fn_0027744c(u8 *value, u32 extra);
void r5_vtable_init_00277500(u8 *self, u32 extra, u8 *count);
void r5_fn_00277544(u8 *value, u32 extra, u32 count, u32 extra4);
void r5_fn_002775b4(u8 *value, u32 extra2, u32 extra3, u32 extra4);
void r5_fn_00277604(u8 *value, u32 extra, u32 count);
void r5_fn_00277648(u8 *value, u32 extra, u32 count, u32 extra4);
void r5_vtable_init_002776b8(u8 *self);
void r5_vtable_init_00277728(u8 *self);
u32 r5_fn_00277770(u8 *value, u8 *extra, u32 extra3, u32 extra4);
void r5_fn_002778c8(u8 *value, u32 extra, u32 extra3, u32 extra4);
void r5_fn_00277cc8(s32 value, u32 extra2);
void r5_fn_00277cd0(s32 value, u32 extra2);
void r5_fn_00277d98(void);
void r5_fn_00277da4(void);
s32 r5_fn_00277dbc(u8 *value, u32 extra2);
void r5_fn_00277e18(u8 *value, s32 extra);
void r5_fn_00277e84(u32 extra1, u32 extra2);
void r5_fn_00277ebc(u32 value, u8 *extra, u8 *count);
void r5_fn_00277f24(u32 value, u8 *extra);
u32 r5_getter_00277f7c(u8 *value, u32 extra2);
void r5_fn_00277fc8(u32 extra1);
u8 r5_fn_00277fd0(u8 *self, u32 extra, u32 count);
u8 r5_fn_00278054(u8 *self, u32 extra, u32 count);
u32 r5_fn_002780f8(u32 value, u32 extra, u32 extra3, u32 extra4);
u32 r5_fn_00278194(u32 value, u32 extra, u32 extra3, u32 extra4);
s32 r5_fn_00278230(u8 *value, u32 extra2);
void r5_fn_002783e4(u8 *value, u8 *extra, u32 extra3, u32 extra4);
u32 r5_fn_002784cc(u32 value, u8 *extra, u8 *third);
void r5_fn_00278550(u32 value, u8 *other, u32 count);
void r5_fn_0027863c(u32 value, u8 *other, u8 *count);
void r5_fn_002786d4(u32 value, u32 extra, s32 count, u8 *fourth);
void r5_fn_002788a4(u8 *value, u32 extra, u32 count);
void r5_fn_00278910(u8 *value, u32 extra, u32 count);
void r5_fn_0027897c(u8 *value, u32 extra, u32 count);
void r5_fn_002789e8(u8 *value, u32 extra, u32 count);
void r5_fn_00278a54(u8 *value, u32 extra, u32 count, u32 extra4);
void r5_fn_00278ad4(u32 value, u32 extra, u32 count);
void r5_fn_00278b20(u8 *value, u32 extra2, u32 extra3);
void r5_fn_00278b5c(u32 value, u32 extra, u32 count);
void r5_fn_00278ba8(u8 *value, u32 extra2, u32 extra3);
void r5_fn_00278be4(u32 value, u32 extra, u32 count);
void r5_fn_00278c30(u8 *value, u32 extra, u32 extra3, u32 extra4);
void r5_fn_00278cb8(u8 *value, u8 *other);
void r5_fn_00278d30(u32 value, u32 extra, s32 count, u8 *fourth);
void r5_getter_002791f8(u8 *value, u32 extra);
void r5_getter_0027924c(u8 *value, u32 extra2);
void r5_fn_00279398(u32 value);
u32 r5_vtable_init_00279418(u32 value, u32 extra, u32 extra3, u32 extra4);
void r5_vtable_init_002794e4(u8 *self);
void r5_vtable_init_0027953c(u8 *self);
void r5_vtable_init_00279594(u8 *self);
void r5_getter_002795fc(u8 *value, u8 *other, u8 *count, u32 extra4);
u32 r5_fn_00279a34(u8 *value, u8 *extra, u8 *third, u8 *flags);
u8 r5_fn_00279b1c(u8 *self, u32 extra, u32 count);
u8 r5_fn_00279c44(u8 *self, u32 extra, u32 count);
u8 r5_fn_00279cd8(u8 *self, u32 extra, u32 count);
void r5_fn_00279d6c(u32 value, u8 *other, u8 *third);
void r5_fn_00279e18(u8 *value, u8 *extra);
void r5_fn_00279f34(u8 *value, u8 *other, u32 extra3, u32 extra4);
void r5_fn_0027a360(s32 value, u8 *other, u8 *count);
s32 r5_getter_0027a450(u8 *value, u8 *extra);
void r5_vtable_init_0027a4f0(u8 *self, u8 *extra, u32 extra3);
void r5_vtable_init_0027a5e8(u8 *self, u8 *extra, u32 extra3);
void r5_fn_0027a6e0(s32 value, u8 *other, u8 *third);
void r5_fn_0027a7e8(u32 value, u8 *other, u8 *count);
void r5_vtable_init_0027a88c(u8 *self, u8 *extra);
void r5_vtable_init_0027a914(u8 *self, u8 *extra);
void r5_fn_0027aad8(u32 value, u8 *extra, u32 count, u32 flags);
void r5_fn_0027ab58(u32 value, u32 extra, s32 count, u8 *flags);
void r5_fn_0027ad20(u32 value, u8 *other, u32 count, u8 *fourth);
void r5_fn_0027b140(u8 *self, u32 extra, s32 count, u8 *fourth);
void r5_fn_0027b3d0(u32 value, u32 extra, u32 count, u8 *fourth);
u8 * r5_getter_0027b5fc(u8 *self, u32 extra, u8 *count, u32 extra4);
u32 r5_fn_0027b870(u8 *value, u32 extra, u32 count);
u8 * r5_fn_0027b8e8(u8 *self, u8 *extra, s32 count, u8 *flags);
u32 r5_fn_0027ba70(u8 *value, u32 extra, u32 extra3, u32 extra4);
void r5_fn_0027bbe8(u8 *self, u32 extra2, u32 extra3, u32 extra4);
void r5_fn_0027bcd0(u8 *self, u32 extra2, u32 extra3, u32 extra4);
void r5_vtable_init_0027c244(u8 *self, u32 extra2);
void r5_fn_0027c288(u32 value, u32 extra);
void r5_fn_0027c2e0(u32 value, u8 *other, u32 count, u32 extra4);
void r5_vtable_init_0027c37c(u8 *self);
void r5_fn_0027c40c(s32 value, s32 extra);
void r5_fn_0027c45c(void);
u32 r5_fn_0027c468(u8 *value, u8 *extra, u32 extra3, u32 extra4);
void r5_vtable_init_0027c5ac(u8 *self, u8 *extra, u8 *count);
void r5_vtable_init_0027c608(u8 *self, u8 *extra, u32 count, u32 extra4);
void r5_vtable_init_0027c66c(u8 *self, u8 *extra, u32 count, u32 extra4);
void r5_fn_0027c6d0(u8 *value, u32 extra, u32 count, u32 flags);
void r5_fn_0027c7d0(u8 *value, u32 extra2);
u32 r5_vtable_init_0027c840(u32 value, u32 extra, u32 count, u32 flags);
u32 r5_fn_0027c91c(u8 *value, u8 *other);
u32 r5_fn_0027c9a8(u8 *value, u8 *other);
u32 r5_fn_0027ca34(u8 *value, u8 *other);
void r5_getter_0027cbec(u8 *value, u32 extra, s32 count, u32 flags);
void r5_vtable_init_0027ccb8(u8 *self);
void r5_vtable_init_0027ccf8(u8 *self);
void r5_vtable_init_0027cd38(u8 *self);
void r5_fn_0027cf28(s32 value, s32 extra);
void r5_fn_0027cf78(void);
u32 r5_vtable_init_0027cfac(u32 value, u8 *extra, u32 extra3, u32 extra4);
void r5_fn_0027d134(u8 *value, u8 *extra, u32 extra3, u32 extra4);
u32 r5_fn_0027d174(u8 *value, u8 *other);
void r5_vtable_init_0027d1e0(u8 *self);
void r5_vtable_init_0027d23c(u8 *self);
void r5_vtable_init_0027d288(u8 *self);
u32 r5_vtable_init_0027d2d4(u8 *value, u32 extra2, u32 extra3, u32 extra4);
void r5_vtable_init_0027d380(u8 *self, u32 extra2);
void r5_fn_0027d444(u8 *value, u32 extra2, u32 extra3, u32 extra4);
void r5_vtable_init_0027d494(u8 *self, u32 extra2);
void r5_fn_0027d548(u32 value, u32 extra, s32 count, u8 *fourth);
void r5_fn_0027d5b8(u8 *self, u32 extra2);
void r5_getter_0027d63c(u8 *self, u32 extra, s32 count);
void r5_getter_0027d6c4(u8 *value, u8 *other);
void r5_fn_0027d838(u32 value, u32 extra, s32 count, u8 *flags);
u32 r5_fn_0027d8a0(u8 *value, u8 *extra, u8 *third);
u32 r5_fn_0027db74(u8 *value, s32 extra, u32 extra3);
u8 r5_fn_0027dbf4(s32 value, u8 *extra);
void r5_fn_0027de4c(u32 value, u32 extra, s32 count, u8 *flags);
void r5_getter_0027deb4(u8 *value, u32 extra2);
void r5_fn_0027df2c(u32 extra1);
void r5_fn_0027df34(u32 extra1, u32 extra2);
void r5_fn_0027df80(u8 *value, u8 *extra);
void r5_fn_0027e014(u32 value, u32 extra, s32 count, u32 flags);
u8 * r5_getter_0027e07c(u8 *self, s32 extra, u8 *count, u32 extra4);
void r5_fn_0027e170(u8 *self, u32 extra, s32 count, u32 flags);
s32 r5_getter_0027e20c(u8 *value, u8 *extra);
u32 r5_fn_0027e594(u32 value, u8 *other, u32 extra3, u32 extra4);
void r5_fn_0027e864(u8 *value, u8 *extra, u8 *third);
void r5_vtable_init_0027eaa0(u8 *self, u32 extra, u32 count, u32 flags);
void r5_vtable_init_0027eaf0(u8 *self, u32 extra, u32 count, u32 flags);
void r5_vtable_init_0027eb40(u8 *self, u8 *extra);
void r5_vtable_init_0027eb8c(u8 *self, u8 *extra);
s32 r5_getter_0027ebd8(u8 *value, u8 *extra);
void r5_getter_0027eca0(u8 *value);
void r5_getter_0027ecc0(u8 *value);
s32 r5_fn_0027ece0(u8 *self, u32 extra);
void r5_fn_0027ed30(u8 *self, u32 extra, u8 *count, u32 flags);
void r5_fn_0027edec(s32 value, s32 extra);
void r5_fn_0027ee3c(void);
void r5_getter_0027ee68(u8 *value, u8 *other);
u8 r5_fn_0027eec0(u8 *value, u8 *other);
void r5_fn_0027efb0(u32 value, u32 extra, s32 count, u8 *fourth);
void r5_fn_0027f044(u8 *value, u8 *extra, u32 extra3, u32 extra4);
u32 r5_fn_0027f084(u8 *value, u8 *other);
void r5_fn_0027f0f0(u8 *value, u64 arg);
void r5_fn_0027f160(u8 *value, u64 arg);
u32 r5_fn_0027f1d0(u8 *value, u32 extra, u8 *third, u32 extra4);
u32 r5_getter_0027f248(u8 *value, u8 *extra);
void r5_fn_0027f290(u8 *value);
void r5_fn_0027f2e8(u8 *value);
void r5_vtable_init_0027f390(u8 *self);
void r5_fn_0027f3dc(u32 value, u8 *other, u32 count, u8 *fourth);
void r5_fn_0027f474(u32 value, u8 *other, u32 count, u8 *fourth);
void r5_fn_0027f50c(u32 value, u8 *other, u32 count, u8 *fourth);
void r5_getter_0027f5b0(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_0027f684(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_0027f758(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_0027f824(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_0027f8c0(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_0027f960(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_0027fa10(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_0027fac0(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_0027fb70(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_0027fc20(u8 *value, u8 *other);
void r5_fn_0027fc70(u8 *value, u8 *other);
void r5_getter_0027fcc8(u8 *value, u8 *other);
void r5_fn_0027fd10(u8 *value, u8 *other, u32 extra3, u32 extra4);
void r5_fn_0027fd70(u8 *value, u8 *other, u32 extra3, u32 extra4);
void r5_fn_0027fdd4(u8 *value, u8 *other, u32 extra3, u32 extra4);
void r5_fn_0027fe34(u8 *value, u8 *other, u32 extra3, u32 extra4);
void r5_fn_0027fe98(u32 value, u8 *other, u32 count, u8 *fourth);
void r5_fn_0027ff28(u32 value, u8 *other, u32 count, u8 *fourth);
void r5_fn_0027ffb8(u32 value, u8 *other, u32 count, u8 *fourth);

/* callees */
u32 callee_00257828(u8 * a0); /* 0x00257828 */
u32 callee_00257860(u8 * a0); /* 0x00257860 */
u32 callee_002578b0(u32 a0); /* 0x002578b0 */
u32 callee_002578b8(void); /* 0x002578b8 */
u32 callee_00257930(u8 * a0); /* 0x00257930 */
u32 callee_002579ec(u8 * a0); /* 0x002579ec */
u32 callee_00257a08(s32 a0); /* 0x00257a08 */
u32 callee_00257a78(u8 * a0, u8 * a1); /* 0x00257a78 */
u32 callee_00257ab8(u8 * a0, u8 * a1, u32 a2, u32 a3); /* 0x00257ab8 */
u32 callee_00257ad8(u8 * a0, s32 a1); /* 0x00257ad8 */
u32 callee_00257b5c(u8 * a0); /* 0x00257b5c */
u32 callee_00257b7c(u32 a0); /* 0x00257b7c */
u32 callee_00257c20(u32 a0, u32 a1); /* 0x00257c20 */
u32 callee_00258fb8(u8 * a0, u32 a1); /* 0x00258fb8 */
u32 callee_00259354(u8 * a0); /* 0x00259354 */
u32 callee_00259438(u32 a0); /* 0x00259438 */
s32 callee_00259444(s32 a0); /* 0x00259444 */
u32 callee_00259454(s32 a0); /* 0x00259454 */
u32 callee_00259460(s32 a0, s32 a1); /* 0x00259460 */
u32 callee_002594a0(s32 a0, s32 a1); /* 0x002594a0 */
u32 callee_0025950c(u8 * a0); /* 0x0025950c */
u32 callee_002595a0(u8 * a0, u32 a1); /* 0x002595a0 */
u32 callee_00259638(u8 * a0); /* 0x00259638 */
u32 callee_002596d0(s32 a0); /* 0x002596d0 */
u32 callee_0025ba8c(u32 a0, u32 a1); /* 0x0025ba8c */
u32 callee_0025d584(s32 a0, u8 * a1); /* 0x0025d584 */
u32 callee_0025eab8(u32 a0); /* 0x0025eab8 */
s32 callee_0025edc8(s32 a0, u8 * a1, u32 a2, s32 a3, s32 a4); /* 0x0025edc8 */
u8 * callee_00260008(u8 * a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5); /* 0x00260008 */
u32 callee_002601f4(s32 a0, u8 * a1, u32 a2, u32 a3); /* 0x002601f4 */
u32 callee_00265654(u8 * a0, u32 a1); /* 0x00265654 */
u32 callee_002656e4(u8 * a0); /* 0x002656e4 */
u32 callee_0026572c(u8 * a0, u8 * a1); /* 0x0026572c */
u32 callee_00265b3c(u8 * a0, u8 * a1); /* 0x00265b3c */
u32 callee_00265d68(u8 * a0); /* 0x00265d68 */
u8 * callee_0026623c(u8 * a0, u8 * a1); /* 0x0026623c */
u32 callee_0026640c(u32 a0, s32 a1); /* 0x0026640c */
u32 callee_002692d4(u32 a0, u32 a1); /* 0x002692d4 */
u32 callee_0026e5a0(u8 * a0); /* 0x0026e5a0 */
u32 callee_0026e654(u8 * a0); /* 0x0026e654 */
u32 callee_0026f34c(u32 a0, s16 a1); /* 0x0026f34c */
u32 callee_002704ac(u8 * a0, u32 a1, u32 a2); /* 0x002704ac */
u32 callee_00270a4c(u32 a0, u32 a1, u32 a2); /* 0x00270a4c */
u32 callee_00270ebc(u8 * a0, u32 a1, u32 a2); /* 0x00270ebc */
u32 callee_00270f00(u32 a0, u32 a1, u32 a2); /* 0x00270f00 */
u32 callee_00271738(u8 * a0, u8 * a1, u32 a2, u32 a3); /* 0x00271738 */
s32 callee_002719bc(u8 * a0); /* 0x002719bc */
u32 callee_002719e0(u32 a0, u8 * a1, s32 a2); /* 0x002719e0 */
u32 callee_00271a88(u8 * a0); /* 0x00271a88 */
u32 callee_00271db8(u8 * a0); /* 0x00271db8 */
u32 callee_002720b4(u8 * a0, u8 * a1); /* 0x002720b4 */
u32 callee_00272330(u32 a0, u8 * a1); /* 0x00272330 */
u32 callee_00272724(u8 * a0, u32 a1); /* 0x00272724 */
u32 callee_00272744(u8 * a0, u32 a1); /* 0x00272744 */
u32 callee_0027277c(s32 a0, u32 a1); /* 0x0027277c */
u32 callee_00272aa0(u32 a0, u32 a1); /* 0x00272aa0 */
void callee_00272ab4(u8 * a0, u8 * a1); /* 0x00272ab4 */
void callee_00272abc(u8 * a0, u8 * a1); /* 0x00272abc */
u32 callee_00272acc(u8 * a0); /* 0x00272acc */
u32 callee_00272b04(u8 * a0); /* 0x00272b04 */
u32 callee_00272e94(u8 * a0, u32 a1, u32 a2, u32 a3); /* 0x00272e94 */
u32 callee_00272f20(u8 * a0, s32 a1); /* 0x00272f20 */
u32 callee_00272f94(s32 a0, s32 a1); /* 0x00272f94 */
u32 callee_00273148(u8 * a0, u8 * a1, u32 a2); /* 0x00273148 */
u8 * callee_00273444(u8 * a0, u8 * a1); /* 0x00273444 */
u32 callee_00273c54(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4); /* 0x00273c54 */
u32 callee_00273ff8(s32 a0); /* 0x00273ff8 */
u32 callee_002740b0(u8 * a0); /* 0x002740b0 */
s32 callee_002741d4(s32 a0, s32 a1); /* 0x002741d4 */
u32 callee_002742d8(u8 * a0, s32 a1); /* 0x002742d8 */
u32 callee_00275dd4(s32 a0, u8 * a1, u8 * a2, u8 * a3); /* 0x00275dd4 */
u32 callee_002760d8(s32 a0, u8 * a1, u8 * a2); /* 0x002760d8 */
u32 callee_00276d8c(u32 a0, u32 a1); /* 0x00276d8c */
u32 callee_00276dec(s32 a0, s32 a1); /* 0x00276dec */
u8 callee_00276f84(u32 a0, u8 * a1); /* 0x00276f84 */
u32 callee_00277500(u8 * a0, u32 a1, u32 a2); /* 0x00277500 */
u32 callee_00277544(u32 a0, u32 a1, u32 a2); /* 0x00277544 */
s32 callee_00277cc0(s32 a0); /* 0x00277cc0 */
u32 callee_00277d0c(s32 a0, s32 a1); /* 0x00277d0c */
u32 callee_00277db0(s32 a0); /* 0x00277db0 */
u32 callee_00277e18(s32 a0, s32 a1); /* 0x00277e18 */
u32 callee_00277f7c(s32 a0); /* 0x00277f7c */
u8 callee_00277fd0(u8 * a0, u32 a1, u32 a2); /* 0x00277fd0 */
u32 callee_00278194(u32 a0, u32 a1); /* 0x00278194 */
s32 callee_00278230(s32 a0); /* 0x00278230 */
u32 callee_0027828c(u32 a0, u8 * a1); /* 0x0027828c */
u8 callee_002782f8(u32 a0, u8 * a1); /* 0x002782f8 */
u32 callee_002783a4(u32 a0, u32 a1); /* 0x002783a4 */
u32 callee_002785c8(u8 * a0, u8 * a1); /* 0x002785c8 */
u32 callee_00278a54(u32 a0, u32 a1, u32 a2); /* 0x00278a54 */
u32 callee_00278b20(u32 a0, u32 a1, u32 a2); /* 0x00278b20 */
u32 callee_00278ba8(u32 a0, u32 a1, u32 a2); /* 0x00278ba8 */
u32 callee_00278cb8(u32 a0, u8 * a1); /* 0x00278cb8 */
u32 callee_002791f8(s32 a0, u32 a1); /* 0x002791f8 */
u32 callee_0027924c(s32 a0); /* 0x0027924c */
u32 callee_002795fc(s32 a0, u8 * a1, u32 a2); /* 0x002795fc */
u32 callee_00279710(u32 a0, u8 * a1, u8 * a2, u32 a3); /* 0x00279710 */
u32 callee_00279a34(u32 a0, s32 a1, u8 * a2, u32 a3); /* 0x00279a34 */
u8 callee_00279bb0(u8 * a0, u32 a1, u32 a2); /* 0x00279bb0 */
u32 callee_00279e18(s32 a0, u32 a1); /* 0x00279e18 */
u32 callee_0027a6e0(s32 a0, u8 * a1, u8 * a2); /* 0x0027a6e0 */
u32 callee_0027a914(u8 * a0, u32 a1); /* 0x0027a914 */
u32 callee_0027a99c(u32 a0, u8 * a1, u8 * a2, u8 * a3); /* 0x0027a99c */
u8 * callee_0027b5fc(u8 * a0, u32 a1, u32 a2); /* 0x0027b5fc */
u8 * callee_0027b8e8(u8 * a0, u32 a1, s32 a2, u32 a3); /* 0x0027b8e8 */
u32 callee_0027c214(u8 * a0); /* 0x0027c214 */
u32 callee_0027c36c(u8 * a0); /* 0x0027c36c */
u32 callee_0027c3c8(void); /* 0x0027c3c8 */
u32 callee_0027c40c(s32 a0, s32 a1); /* 0x0027c40c */
u32 callee_0027c608(u8 * a0, u32 a1, u32 a2); /* 0x0027c608 */
u32 callee_0027cbac(u32 a0, u32 a1); /* 0x0027cbac */
u32 callee_0027ced0(void); /* 0x0027ced0 */
u32 callee_0027cf28(s32 a0, s32 a1); /* 0x0027cf28 */
u8 callee_0027d048(u32 a0, u8 * a1); /* 0x0027d048 */
u32 callee_0027d0f4(u32 a0, u32 a1); /* 0x0027d0f4 */
u32 callee_0027d2d4(u32 a0); /* 0x0027d2d4 */
u32 callee_0027d380(u8 * a0); /* 0x0027d380 */
u32 callee_0027d6c4(s32 a0, u8 * a1); /* 0x0027d6c4 */
u32 callee_0027d8a0(u32 a0, s32 a1, u8 * a2); /* 0x0027d8a0 */
u32 callee_0027dc60(u8 * a0, u8 * a1); /* 0x0027dc60 */
u32 callee_0027deb4(s32 a0); /* 0x0027deb4 */
u32 callee_0027df80(s32 a0, u32 a1); /* 0x0027df80 */
u8 * callee_0027e07c(u8 * a0, s32 a1, u32 a2); /* 0x0027e07c */
u32 callee_0027ea5c(u32 a0, u32 a1); /* 0x0027ea5c */
void callee_0027eaf0(u8 * a0, u64 a1); /* 0x0027eaf0 */
u32 callee_0027ec24(s32 a0, u32 a1, u32 a2, u32 a3); /* 0x0027ec24 */
u32 callee_0027edec(s32 a0, s32 a1); /* 0x0027edec */
u8 callee_0027eec0(u32 a0, u8 * a1); /* 0x0027eec0 */
u32 callee_0027ef70(u32 a0, u32 a1); /* 0x0027ef70 */
u32 callee_0027f160(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x0027f160 */
u32 callee_002811cc(u32 a0, u32 a1); /* 0x002811cc */
u32 callee_00281b1c(u32 a0, u32 a1); /* 0x00281b1c */
u32 callee_00282bdc(u8 * a0, u32 a1); /* 0x00282bdc */
u32 callee_00282d24(u8 * a0); /* 0x00282d24 */
u32 callee_00282fa8(u8 * a0, u32 a1); /* 0x00282fa8 */
u32 callee_00287098(u32 a0); /* 0x00287098 */
u32 callee_00288174(s32 a0); /* 0x00288174 */
u8 * callee_00288e2c(u8 * a0, s32 a1, u8 * a2); /* 0x00288e2c */
u32 callee_00289b8c(s32 a0, u32 a1); /* 0x00289b8c */
u32 callee_00289c28(u32 a0, u32 a1); /* 0x00289c28 */
u32 callee_0028c32c(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x0028c32c */
u32 callee_0028da38(u32 a0, u32 a1, u32 a2); /* 0x0028da38 */
u32 callee_0028e114(u8 * a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5); /* 0x0028e114 */
u32 callee_0028e12c(void); /* 0x0028e12c */
u8 * callee_0028e3f4(u8 * a0, s32 a1); /* 0x0028e3f4 */
u32 callee_0028e548(u32 a0, u32 a1); /* 0x0028e548 */
u32 callee_0029011c(u32 a0, u32 a1); /* 0x0029011c */
u32 callee_002901cc(u32 a0); /* 0x002901cc */
u32 callee_00290ce8(u32 a0); /* 0x00290ce8 */
u32 callee_002910d0(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x002910d0 */
u32 callee_002920c0(u32 a0, s8 a1); /* 0x002920c0 */
u32 callee_00293a6c(u32 a0, u8 a1); /* 0x00293a6c */
u32 callee_00294220(u8 * a0); /* 0x00294220 */
u32 callee_002942d4(u8 * a0); /* 0x002942d4 */
u32 callee_00294c1c(u32 a0, u32 a1); /* 0x00294c1c */
s32 callee_00297c30(s32 a0); /* 0x00297c30 */
u32 callee_00299890(u32 a0, u32 a1, u32 a2); /* 0x00299890 */
u32 callee_0029993c(u32 a0, u32 a1, u8 * a2); /* 0x0029993c */
u32 callee_00299d14(u32 a0); /* 0x00299d14 */
u32 callee_0029e3a8(u32 a0, u8 * a1); /* 0x0029e3a8 */
u32 callee_002a56b4(u8 * a0); /* 0x002a56b4 */
u32 callee_002a5960(u8 * a0, u32 a1); /* 0x002a5960 */
u32 callee_002a6dc8(s32 a0, u32 a1); /* 0x002a6dc8 */
u32 callee_002a70b4(s32 a0, u32 a1); /* 0x002a70b4 */
u32 callee_002a7540(u32 a0); /* 0x002a7540 */
u32 callee_002a75dc(u8 * a0); /* 0x002a75dc */
u32 callee_002a7604(u32 a0, u32 a1); /* 0x002a7604 */
u32 callee_002a7710(u32 a0, u32 a1); /* 0x002a7710 */
u32 callee_002a7800(u32 a0, s16 a1); /* 0x002a7800 */
u32 callee_002a78f0(u32 a0, u32 a1); /* 0x002a78f0 */
u32 callee_002a7a8c(u32 a0, u32 a1); /* 0x002a7a8c */
u32 callee_002a9700(s32 a0, s32 a1, u8 * a2); /* 0x002a9700 */
u32 callee_002a97a0(u8 * a0); /* 0x002a97a0 */
u32 callee_002a98bc(s32 a0, u8 * a1, s32 a2, u8 * a3); /* 0x002a98bc */
u32 callee_002a993c(s32 a0, s32 a1, u8 * a2, u8 * a3); /* 0x002a993c */
u32 callee_002ac22c(u32 a0, u16 a1); /* 0x002ac22c */
u32 callee_002ad9b0(u32 a0, u8 a1); /* 0x002ad9b0 */
u32 callee_003304e0(u32 a0); /* 0x003304e0 */
void callee_0033057c(u32 a0); /* 0x0033057c */
u32 callee_00331254(s32 a0, u32 a1, u32 a2); /* 0x00331254 */
s32 callee_00331f60(u8 * a0); /* 0x00331f60 */
u32 callee_003333ec(u32 a0, u32 a1, u32 a2); /* 0x003333ec */
u32 callee_0033367c(u32 a0, u32 a1); /* 0x0033367c */
u32 callee_00358078(u8 * a0, s32 a1); /* 0x00358078 */
u32 callee_00358094(u8 * a0); /* 0x00358094 */
s32 callee_0035b100(s32 a0); /* 0x0035b100 */
u8 * callee_0035b444(u8 * a0, s32 a1); /* 0x0035b444 */
s32 callee_0035c804(u8 * a0, s32 a1, u32 a2, u32 a3); /* 0x0035c804 */
u32 callee_0035e344(s32 a0); /* 0x0035e344 */
u64 callee_0036283c(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x0036283c */
u32 callee_0036ae80(s32 a0, u32 a1); /* 0x0036ae80 */
u32 callee_0036af68(u32 a0, s32 a1); /* 0x0036af68 */
u32 callee_0036b300(u32 a0, u32 a1); /* 0x0036b300 */
u64 callee_0036b518(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x0036b518 */
u64 callee_0036bba4(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x0036bba4 */
u8 * callee_00375a88(u8 * a0, u8 * a1, u32 a2); /* 0x00375a88 */
u32 callee_0038142c(s32 a0, u32 a1); /* 0x0038142c */
u8 * callee_003815e0(u8 * a0, u8 * a1); /* 0x003815e0 */
u32 callee_003816b0(s32 a0, s32 a1, u32 a2); /* 0x003816b0 */
u32 callee_00381af4(s32 a0, s32 a1, u32 a2, u32 a3); /* 0x00381af4 */
u32 callee_00381eb8(u8 * a0, s32 a1, u32 a2); /* 0x00381eb8 */
u32 callee_003824ec(u8 * a0, u32 a1); /* 0x003824ec */
u32 callee_00384f44(u8 * a0, u8 * a1); /* 0x00384f44 */
u32 callee_00384ff8(u8 * a0); /* 0x00384ff8 */
u8 * callee_00385054(u8 * a0, u8 * a1); /* 0x00385054 */
u32 callee_0038996c(u8 * a0, u8 * a1, u32 a2, u32 a3); /* 0x0038996c */
u8 * callee_003ead1c(u8 * a0, u8 * a1, u32 a2); /* 0x003ead1c */
s32 callee_003fa7d0(s32 a0, u8 * a1); /* 0x003fa7d0 */
s32 callee_003fabac(s32 a0, s32 a1, u8 * a2); /* 0x003fabac */
u32 callee_003fc860(u32 a0, s32 a1); /* 0x003fc860 */
u32 callee_0041c45c(u32 a0, u32 a1, u32 a2); /* 0x0041c45c */
u32 callee_00420f04(s32 a0, s32 a1, u32 a2); /* 0x00420f04 */
s32 callee_00420fdc(s32 a0, s32 a1, s32 a2); /* 0x00420fdc */
s32 callee_004210a0(s32 a0, s32 a1, s32 a2, u32 a3); /* 0x004210a0 */
u32 callee_004211d0(s32 a0, s32 a1, u32 a2, u32 a3); /* 0x004211d0 */
u8 * callee_004212fc(u8 * a0, u8 * a1); /* 0x004212fc */
u32 callee_004214a8(u8 * a0, s32 a1, u32 a2, u32 a3); /* 0x004214a8 */
u32 callee_00421730(u8 * a0, s32 a1, u32 a2); /* 0x00421730 */
s32 callee_00421af4(s32 a0, u8 * a1); /* 0x00421af4 */
u32 callee_00421bfc(u32 a0, s32 a1); /* 0x00421bfc */
s32 callee_00421c78(s32 a0, u8 * a1); /* 0x00421c78 */
s32 callee_00421e64(s32 a0, s32 a1, u8 * a2); /* 0x00421e64 */
u8 * callee_0042205c(u32 a0, u8 * a1, u32 a2); /* 0x0042205c */
s32 callee_00423d1c(s32 a0, u8 * a1); /* 0x00423d1c */
s32 callee_00423d74(s32 a0, u8 * a1); /* 0x00423d74 */
u32 callee_00423dc8(s32 a0, s32 a1, s32 a2); /* 0x00423dc8 */
u8 * callee_00423f70(u32 a0, u8 * a1, u32 a2); /* 0x00423f70 */
s32 callee_004240a0(s32 a0, s32 a1); /* 0x004240a0 */
u32 callee_00424648(u32 a0, s32 a1); /* 0x00424648 */
u8 * callee_004247ac(u8 * a0, u8 * a1); /* 0x004247ac */
u8 * callee_00424d70(u8 * a0, u8 * a1, u8 * a2); /* 0x00424d70 */
u8 * callee_00425370(u8 * a0, u8 * a1); /* 0x00425370 */
s32 callee_0042573c(u32 a0, u32 a1); /* 0x0042573c */

#endif /* R5_27_H */
