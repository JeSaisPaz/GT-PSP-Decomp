#ifndef R5_2A_H
#define R5_2A_H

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

typedef struct R5Obj_002a0294_self {
    u32 field_00;
    u32 field_04;
} R5Obj_002a0294_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a0294_self, field_00) == 0x0, "R5Obj_002a0294_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a0294_self, field_04) == 0x4, "R5Obj_002a0294_self field_04");
#endif

typedef struct R5Obj_002a0330_self {
    u32 field_00;
    u32 field_04;
} R5Obj_002a0330_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a0330_self, field_00) == 0x0, "R5Obj_002a0330_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a0330_self, field_04) == 0x4, "R5Obj_002a0330_self field_04");
#endif

typedef struct R5Obj_002a03cc_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002a03cc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a03cc_self, field_00) == 0x0, "R5Obj_002a03cc_self field_00");
#endif

typedef struct R5Obj_002a0468_self {
    s32 field_00;
} R5Obj_002a0468_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a0468_self, field_00) == 0x0, "R5Obj_002a0468_self field_00");
#endif

typedef struct R5Obj_002a062c_other {
    s32 field_00;
} R5Obj_002a062c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a062c_other, field_00) == 0x0, "R5Obj_002a062c_other field_00");
#endif

typedef struct R5Obj_002a06c4_other {
    s32 field_00;
} R5Obj_002a06c4_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a06c4_other, field_00) == 0x0, "R5Obj_002a06c4_other field_00");
#endif

typedef struct R5Obj_002a0748_other {
    s32 field_00;
} R5Obj_002a0748_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a0748_other, field_00) == 0x0, "R5Obj_002a0748_other field_00");
#endif

typedef struct R5Obj_002a0850_other {
    s32 field_00;
} R5Obj_002a0850_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a0850_other, field_00) == 0x0, "R5Obj_002a0850_other field_00");
#endif

typedef struct R5Obj_002a08e0_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002a08e0_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a08e0_third, field_00) == 0x0, "R5Obj_002a08e0_third field_00");
#endif

typedef struct R5Obj_002a0a54_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002a0a54_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a0a54_third, field_00) == 0x0, "R5Obj_002a0a54_third field_00");
#endif

typedef struct R5Obj_002a0b5c_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002a0b5c_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a0b5c_third, field_00) == 0x0, "R5Obj_002a0b5c_third field_00");
#endif

typedef struct R5Obj_002a0c64_other {
    s8 field_00;
    s8 field_01;
} R5Obj_002a0c64_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a0c64_other, field_00) == 0x0, "R5Obj_002a0c64_other field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a0c64_other, field_01) == 0x1, "R5Obj_002a0c64_other field_01");
#endif

typedef struct R5Obj_002a0c64_self {
    s8 field_00;
    s8 field_01;
} R5Obj_002a0c64_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a0c64_self, field_00) == 0x0, "R5Obj_002a0c64_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a0c64_self, field_01) == 0x1, "R5Obj_002a0c64_self field_01");
#endif

typedef struct R5Obj_002a11e0_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002a11e0_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a11e0_other, field_00) == 0x0, "R5Obj_002a11e0_other field_00");
#endif

typedef struct R5Obj_002a11e0_third {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002a11e0_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a11e0_third, field_00) == 0x0, "R5Obj_002a11e0_third field_00");
#endif

typedef struct R5Obj_002a13c4_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u32 m_u32;
        void * m_ptr;
    } field_04;
} R5Obj_002a13c4_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a13c4_third, field_00) == 0x0, "R5Obj_002a13c4_third field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a13c4_third, field_04) == 0x4, "R5Obj_002a13c4_third field_04");
#endif

typedef struct R5Obj_002a153c_other {
    u32 field_00;
} R5Obj_002a153c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a153c_other, field_00) == 0x0, "R5Obj_002a153c_other field_00");
#endif

typedef struct R5Obj_002a153c_third {
    s32 field_00;
} R5Obj_002a153c_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a153c_third, field_00) == 0x0, "R5Obj_002a153c_third field_00");
#endif

typedef struct R5Obj_002a175c_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u32 m_u32;
        void * m_ptr;
    } field_04;
} R5Obj_002a175c_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a175c_third, field_00) == 0x0, "R5Obj_002a175c_third field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a175c_third, field_04) == 0x4, "R5Obj_002a175c_third field_04");
#endif

typedef struct R5Obj_002a18d4_other {
    s32 field_00;
} R5Obj_002a18d4_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a18d4_other, field_00) == 0x0, "R5Obj_002a18d4_other field_00");
#endif

typedef struct R5Obj_002a1944_self {
    s32 field_00;
} R5Obj_002a1944_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a1944_self, field_00) == 0x0, "R5Obj_002a1944_self field_00");
#endif

typedef struct R5Obj_002a2a4c_value {
    u8 pad_10[0x10];
    s32 field_10;
    u8 pad_18[0x4];
    u32 field_18;
    s32 field_1c;
    union {
        u32 m_u32;
        s32 m_s32;
    } field_20;
} R5Obj_002a2a4c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a2a4c_value, field_10) == 0x10, "R5Obj_002a2a4c_value field_10");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a2a4c_value, field_18) == 0x18, "R5Obj_002a2a4c_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a2a4c_value, field_1c) == 0x1c, "R5Obj_002a2a4c_value field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a2a4c_value, field_20) == 0x20, "R5Obj_002a2a4c_value field_20");
#endif

typedef struct R5Obj_002a2cbc_self {
    s32 field_00;
} R5Obj_002a2cbc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a2cbc_self, field_00) == 0x0, "R5Obj_002a2cbc_self field_00");
#endif

typedef struct R5Obj_002a2cbc_third {
    s32 field_00;
} R5Obj_002a2cbc_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a2cbc_third, field_00) == 0x0, "R5Obj_002a2cbc_third field_00");
#endif

typedef struct R5Obj_002a2d68_self {
    s32 field_00;
} R5Obj_002a2d68_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a2d68_self, field_00) == 0x0, "R5Obj_002a2d68_self field_00");
#endif

typedef struct R5Obj_002a31cc_fourth {
    s32 field_00;
} R5Obj_002a31cc_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a31cc_fourth, field_00) == 0x0, "R5Obj_002a31cc_fourth field_00");
#endif

typedef struct R5Obj_002a31cc_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002a31cc_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a31cc_other, field_00) == 0x0, "R5Obj_002a31cc_other field_00");
#endif

typedef struct R5Obj_002a3464_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002a3464_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a3464_other, field_00) == 0x0, "R5Obj_002a3464_other field_00");
#endif

typedef struct R5Obj_002a3464_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002a3464_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a3464_third, field_00) == 0x0, "R5Obj_002a3464_third field_00");
#endif

typedef struct R5Obj_002a4088_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002a4088_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a4088_third, field_00) == 0x0, "R5Obj_002a4088_third field_00");
#endif

typedef struct R5Obj_002a4168_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002a4168_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a4168_other, field_00) == 0x0, "R5Obj_002a4168_other field_00");
#endif

typedef struct R5Obj_002a4168_self {
    s32 field_00;
} R5Obj_002a4168_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a4168_self, field_00) == 0x0, "R5Obj_002a4168_self field_00");
#endif

typedef struct R5Obj_002a4168_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002a4168_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a4168_third, field_00) == 0x0, "R5Obj_002a4168_third field_00");
#endif

typedef struct R5Obj_002a4d20_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002a4d20_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a4d20_third, field_00) == 0x0, "R5Obj_002a4d20_third field_00");
#endif

typedef struct R5Obj_002a4f38_value {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002a4f38_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a4f38_value, field_04) == 0x4, "R5Obj_002a4f38_value field_04");
#endif

typedef struct R5Obj_002a4f88_value {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002a4f88_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a4f88_value, field_04) == 0x4, "R5Obj_002a4f88_value field_04");
#endif

typedef struct R5Obj_002a4fd0_value {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002a4fd0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a4fd0_value, field_04) == 0x4, "R5Obj_002a4fd0_value field_04");
#endif

typedef struct R5Obj_002a5028_value {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002a5028_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5028_value, field_04) == 0x4, "R5Obj_002a5028_value field_04");
#endif

typedef struct R5Obj_002a5070_extra {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002a5070_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5070_extra, field_04) == 0x4, "R5Obj_002a5070_extra field_04");
#endif

typedef struct R5Obj_002a50b8_value {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002a50b8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a50b8_value, field_04) == 0x4, "R5Obj_002a50b8_value field_04");
#endif

typedef struct R5Obj_002a5100_value {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002a5100_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5100_value, field_04) == 0x4, "R5Obj_002a5100_value field_04");
#endif

typedef struct R5Obj_002a5158_value {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002a5158_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5158_value, field_04) == 0x4, "R5Obj_002a5158_value field_04");
#endif

typedef struct R5Obj_002a51a0_value {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002a51a0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a51a0_value, field_04) == 0x4, "R5Obj_002a51a0_value field_04");
#endif

typedef struct R5Obj_002a51f8_value {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002a51f8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a51f8_value, field_04) == 0x4, "R5Obj_002a51f8_value field_04");
#endif

typedef struct R5Obj_002a5240_value {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002a5240_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5240_value, field_04) == 0x4, "R5Obj_002a5240_value field_04");
#endif

typedef struct R5Obj_002a5288_value {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002a5288_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5288_value, field_04) == 0x4, "R5Obj_002a5288_value field_04");
#endif

typedef struct R5Obj_002a52d0_value {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002a52d0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a52d0_value, field_04) == 0x4, "R5Obj_002a52d0_value field_04");
#endif

typedef struct R5Obj_002a5318_value {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002a5318_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5318_value, field_04) == 0x4, "R5Obj_002a5318_value field_04");
#endif

typedef struct R5Obj_002a5360_value {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002a5360_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5360_value, field_04) == 0x4, "R5Obj_002a5360_value field_04");
#endif

typedef struct R5Obj_002a53a8_value {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002a53a8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a53a8_value, field_04) == 0x4, "R5Obj_002a53a8_value field_04");
#endif

typedef struct R5Obj_002a53f0_value {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002a53f0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a53f0_value, field_04) == 0x4, "R5Obj_002a53f0_value field_04");
#endif

typedef struct R5Obj_002a5438_value {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002a5438_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5438_value, field_04) == 0x4, "R5Obj_002a5438_value field_04");
#endif

typedef struct R5Obj_002a5480_value {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002a5480_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5480_value, field_04) == 0x4, "R5Obj_002a5480_value field_04");
#endif

typedef struct R5Obj_002a54c8_value {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002a54c8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a54c8_value, field_04) == 0x4, "R5Obj_002a54c8_value field_04");
#endif

typedef struct R5Obj_002a5510_value {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002a5510_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5510_value, field_04) == 0x4, "R5Obj_002a5510_value field_04");
#endif

typedef struct R5Obj_002a5558_value {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002a5558_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5558_value, field_04) == 0x4, "R5Obj_002a5558_value field_04");
#endif

typedef struct R5Obj_002a55a0_value {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002a55a0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a55a0_value, field_04) == 0x4, "R5Obj_002a55a0_value field_04");
#endif

typedef struct R5Obj_002a55e8_extra {
    u8 pad_38[0x38];
    s32 field_38;
} R5Obj_002a55e8_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a55e8_extra, field_38) == 0x38, "R5Obj_002a55e8_extra field_38");
#endif

typedef struct R5Obj_002a561c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_10[0xc];
    u32 field_10;
    u8 pad_28[0x14];
    u32 field_28;
    u8 pad_38[0xc];
    u32 field_38;
    u32 field_3c;
    u32 field_40;
} R5Obj_002a561c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a561c_self, field_00) == 0x0, "R5Obj_002a561c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a561c_self, field_10) == 0x10, "R5Obj_002a561c_self field_10");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a561c_self, field_28) == 0x28, "R5Obj_002a561c_self field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a561c_self, field_38) == 0x38, "R5Obj_002a561c_self field_38");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a561c_self, field_3c) == 0x3c, "R5Obj_002a561c_self field_3c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a561c_self, field_40) == 0x40, "R5Obj_002a561c_self field_40");
#endif

typedef struct R5Obj_002a56b4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_10[0xc];
    u32 field_10;
    u8 pad_28[0x14];
    u32 field_28;
    u8 pad_38[0xc];
    u32 field_38;
    u32 field_3c;
    u32 field_40;
} R5Obj_002a56b4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a56b4_self, field_00) == 0x0, "R5Obj_002a56b4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a56b4_self, field_10) == 0x10, "R5Obj_002a56b4_self field_10");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a56b4_self, field_28) == 0x28, "R5Obj_002a56b4_self field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a56b4_self, field_38) == 0x38, "R5Obj_002a56b4_self field_38");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a56b4_self, field_3c) == 0x3c, "R5Obj_002a56b4_self field_3c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a56b4_self, field_40) == 0x40, "R5Obj_002a56b4_self field_40");
#endif

typedef struct R5Obj_002a5744_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_10[0xc];
    u32 field_10;
    u8 pad_28[0x14];
    u32 field_28;
    u8 pad_38[0xc];
    u32 field_38;
    u32 field_3c;
    u32 field_40;
} R5Obj_002a5744_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5744_self, field_00) == 0x0, "R5Obj_002a5744_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5744_self, field_10) == 0x10, "R5Obj_002a5744_self field_10");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5744_self, field_28) == 0x28, "R5Obj_002a5744_self field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5744_self, field_38) == 0x38, "R5Obj_002a5744_self field_38");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5744_self, field_3c) == 0x3c, "R5Obj_002a5744_self field_3c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5744_self, field_40) == 0x40, "R5Obj_002a5744_self field_40");
#endif

typedef struct R5Obj_002a57d4_value {
    u8 pad_10[0x10];
    u32 field_10;
    s32 field_14;
    s32 field_18;
    u32 field_1c;
    u8 pad_28[0x8];
    u32 field_28;
    union {
        s32 m_s32;
        void * m_ptr;
    } field_2c;
    union {
        s32 m_s32;
        void * m_ptr;
    } field_30;
    u32 field_34;
    union {
        u32 m_u32;
        s32 m_s32;
    } field_38;
    u32 field_3c;
    union {
        u32 m_u32;
        s32 m_s32;
    } field_40;
} R5Obj_002a57d4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a57d4_value, field_10) == 0x10, "R5Obj_002a57d4_value field_10");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a57d4_value, field_14) == 0x14, "R5Obj_002a57d4_value field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a57d4_value, field_18) == 0x18, "R5Obj_002a57d4_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a57d4_value, field_1c) == 0x1c, "R5Obj_002a57d4_value field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a57d4_value, field_28) == 0x28, "R5Obj_002a57d4_value field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a57d4_value, field_2c) == 0x2c, "R5Obj_002a57d4_value field_2c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a57d4_value, field_30) == 0x30, "R5Obj_002a57d4_value field_30");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a57d4_value, field_34) == 0x34, "R5Obj_002a57d4_value field_34");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a57d4_value, field_38) == 0x38, "R5Obj_002a57d4_value field_38");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a57d4_value, field_3c) == 0x3c, "R5Obj_002a57d4_value field_3c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a57d4_value, field_40) == 0x40, "R5Obj_002a57d4_value field_40");
#endif

typedef struct R5Obj_002a58e4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_0c[0x8];
    u32 field_0c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u8 pad_24[0x4];
    u32 field_24;
    u32 field_28;
    u32 field_2c;
    u32 field_30;
    u32 field_34;
    u32 field_38;
    u32 field_3c;
    u32 field_40;
} R5Obj_002a58e4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a58e4_self, field_00) == 0x0, "R5Obj_002a58e4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a58e4_self, field_0c) == 0xc, "R5Obj_002a58e4_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a58e4_self, field_10) == 0x10, "R5Obj_002a58e4_self field_10");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a58e4_self, field_14) == 0x14, "R5Obj_002a58e4_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a58e4_self, field_18) == 0x18, "R5Obj_002a58e4_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a58e4_self, field_1c) == 0x1c, "R5Obj_002a58e4_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a58e4_self, field_24) == 0x24, "R5Obj_002a58e4_self field_24");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a58e4_self, field_28) == 0x28, "R5Obj_002a58e4_self field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a58e4_self, field_2c) == 0x2c, "R5Obj_002a58e4_self field_2c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a58e4_self, field_30) == 0x30, "R5Obj_002a58e4_self field_30");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a58e4_self, field_34) == 0x34, "R5Obj_002a58e4_self field_34");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a58e4_self, field_38) == 0x38, "R5Obj_002a58e4_self field_38");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a58e4_self, field_3c) == 0x3c, "R5Obj_002a58e4_self field_3c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a58e4_self, field_40) == 0x40, "R5Obj_002a58e4_self field_40");
#endif

typedef struct R5Obj_002a5960_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_0c[0x8];
    u32 field_0c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u8 pad_24[0x4];
    u32 field_24;
    u32 field_28;
    u32 field_2c;
    u32 field_30;
    u32 field_34;
    u32 field_38;
    u32 field_3c;
    u32 field_40;
} R5Obj_002a5960_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5960_self, field_00) == 0x0, "R5Obj_002a5960_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5960_self, field_0c) == 0xc, "R5Obj_002a5960_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5960_self, field_10) == 0x10, "R5Obj_002a5960_self field_10");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5960_self, field_14) == 0x14, "R5Obj_002a5960_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5960_self, field_18) == 0x18, "R5Obj_002a5960_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5960_self, field_1c) == 0x1c, "R5Obj_002a5960_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5960_self, field_24) == 0x24, "R5Obj_002a5960_self field_24");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5960_self, field_28) == 0x28, "R5Obj_002a5960_self field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5960_self, field_2c) == 0x2c, "R5Obj_002a5960_self field_2c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5960_self, field_30) == 0x30, "R5Obj_002a5960_self field_30");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5960_self, field_34) == 0x34, "R5Obj_002a5960_self field_34");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5960_self, field_38) == 0x38, "R5Obj_002a5960_self field_38");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5960_self, field_3c) == 0x3c, "R5Obj_002a5960_self field_3c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5960_self, field_40) == 0x40, "R5Obj_002a5960_self field_40");
#endif

typedef struct R5Obj_002a59dc_value {
    u8 pad_04[0x4];
    s32 field_04;
    u8 pad_44[0x3c];
    u32 field_44;
} R5Obj_002a59dc_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a59dc_value, field_04) == 0x4, "R5Obj_002a59dc_value field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a59dc_value, field_44) == 0x44, "R5Obj_002a59dc_value field_44");
#endif

typedef struct R5Obj_002a5bec_other {
    s32 field_00;
} R5Obj_002a5bec_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5bec_other, field_00) == 0x0, "R5Obj_002a5bec_other field_00");
#endif

typedef struct R5Obj_002a5bec_value {
    u8 pad_34[0x34];
    u32 field_34;
} R5Obj_002a5bec_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5bec_value, field_34) == 0x34, "R5Obj_002a5bec_value field_34");
#endif

typedef struct R5Obj_002a5d34_value {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002a5d34_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a5d34_value, field_04) == 0x4, "R5Obj_002a5d34_value field_04");
#endif

typedef struct R5Obj_002a6b6c_value {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002a6b6c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a6b6c_value, field_04) == 0x4, "R5Obj_002a6b6c_value field_04");
#endif

typedef struct R5Obj_002a6cf4_other {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002a6cf4_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a6cf4_other, field_00) == 0x0, "R5Obj_002a6cf4_other field_00");
#endif

typedef struct R5Obj_002a6dc8_value {
    u8 pad_04[0x4];
    union {
        s32 m_s32;
        void * m_ptr;
    } field_04;
    u8 pad_2c[0x24];
    s32 field_2c;
    u8 pad_34[0x4];
    u32 field_34;
    s32 field_38;
    union {
        u32 m_u32;
        s32 m_s32;
    } field_3c;
} R5Obj_002a6dc8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a6dc8_value, field_04) == 0x4, "R5Obj_002a6dc8_value field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a6dc8_value, field_2c) == 0x2c, "R5Obj_002a6dc8_value field_2c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a6dc8_value, field_34) == 0x34, "R5Obj_002a6dc8_value field_34");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a6dc8_value, field_38) == 0x38, "R5Obj_002a6dc8_value field_38");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a6dc8_value, field_3c) == 0x3c, "R5Obj_002a6dc8_value field_3c");
#endif

typedef struct R5Obj_002a70b4_value {
    u8 pad_04[0x4];
    union {
        s32 m_s32;
        void * m_ptr;
    } field_04;
    u8 pad_38[0x30];
    s32 field_38;
    union {
        u32 m_u32;
        s32 m_s32;
    } field_3c;
    u8 pad_44[0x4];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_44;
} R5Obj_002a70b4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a70b4_value, field_04) == 0x4, "R5Obj_002a70b4_value field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a70b4_value, field_38) == 0x38, "R5Obj_002a70b4_value field_38");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a70b4_value, field_3c) == 0x3c, "R5Obj_002a70b4_value field_3c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a70b4_value, field_44) == 0x44, "R5Obj_002a70b4_value field_44");
#endif

typedef struct R5Obj_002a7548_self {
    s32 field_00;
    s32 field_04;
} R5Obj_002a7548_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a7548_self, field_00) == 0x0, "R5Obj_002a7548_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a7548_self, field_04) == 0x4, "R5Obj_002a7548_self field_04");
#endif

typedef struct R5Obj_002a75b4_value {
    u8 pad_04[0x4];
    u32 field_04;
} R5Obj_002a75b4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a75b4_value, field_04) == 0x4, "R5Obj_002a75b4_value field_04");
#endif

typedef struct R5Obj_002a767c_self {
    s32 field_00;
} R5Obj_002a767c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a767c_self, field_00) == 0x0, "R5Obj_002a767c_self field_00");
#endif

typedef struct R5Obj_002a7738_value {
    u8 pad_04[0x4];
    u32 field_04;
} R5Obj_002a7738_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a7738_value, field_04) == 0x4, "R5Obj_002a7738_value field_04");
#endif

typedef struct R5Obj_002a7be0_other {
    s32 field_00;
} R5Obj_002a7be0_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a7be0_other, field_00) == 0x0, "R5Obj_002a7be0_other field_00");
#endif

typedef struct R5Obj_002a7d2c_count {
    u8 pad_18[0x18];
    s32 field_18;
    void * field_1c;
} R5Obj_002a7d2c_count;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a7d2c_count, field_18) == 0x18, "R5Obj_002a7d2c_count field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a7d2c_count, field_1c) == 0x1c, "R5Obj_002a7d2c_count field_1c");
#endif

typedef struct R5Obj_002a7da4_extra {
    u8 pad_18[0x18];
    s32 field_18;
    void * field_1c;
} R5Obj_002a7da4_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a7da4_extra, field_18) == 0x18, "R5Obj_002a7da4_extra field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a7da4_extra, field_1c) == 0x1c, "R5Obj_002a7da4_extra field_1c");
#endif

typedef struct R5Obj_002a7da4_third {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002a7da4_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a7da4_third, field_00) == 0x0, "R5Obj_002a7da4_third field_00");
#endif

typedef struct R5Obj_002a80a8_other {
    s32 field_00;
} R5Obj_002a80a8_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a80a8_other, field_00) == 0x0, "R5Obj_002a80a8_other field_00");
#endif

typedef struct R5Obj_002a81f4_count {
    u8 pad_18[0x18];
    s32 field_18;
    void * field_1c;
} R5Obj_002a81f4_count;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a81f4_count, field_18) == 0x18, "R5Obj_002a81f4_count field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a81f4_count, field_1c) == 0x1c, "R5Obj_002a81f4_count field_1c");
#endif

typedef struct R5Obj_002a826c_extra {
    u8 pad_18[0x18];
    s32 field_18;
    void * field_1c;
} R5Obj_002a826c_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a826c_extra, field_18) == 0x18, "R5Obj_002a826c_extra field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a826c_extra, field_1c) == 0x1c, "R5Obj_002a826c_extra field_1c");
#endif

typedef struct R5Obj_002a826c_third {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002a826c_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a826c_third, field_00) == 0x0, "R5Obj_002a826c_third field_00");
#endif

typedef struct R5Obj_002a8570_other {
    s32 field_00;
} R5Obj_002a8570_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a8570_other, field_00) == 0x0, "R5Obj_002a8570_other field_00");
#endif

typedef struct R5Obj_002a86bc_count {
    u8 pad_18[0x18];
    s32 field_18;
    void * field_1c;
} R5Obj_002a86bc_count;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a86bc_count, field_18) == 0x18, "R5Obj_002a86bc_count field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a86bc_count, field_1c) == 0x1c, "R5Obj_002a86bc_count field_1c");
#endif

typedef struct R5Obj_002a8738_extra {
    u8 pad_18[0x18];
    s32 field_18;
    void * field_1c;
} R5Obj_002a8738_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a8738_extra, field_18) == 0x18, "R5Obj_002a8738_extra field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a8738_extra, field_1c) == 0x1c, "R5Obj_002a8738_extra field_1c");
#endif

typedef struct R5Obj_002a8738_third {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002a8738_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a8738_third, field_00) == 0x0, "R5Obj_002a8738_third field_00");
#endif

typedef struct R5Obj_002a896c_other {
    s32 field_00;
} R5Obj_002a896c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a896c_other, field_00) == 0x0, "R5Obj_002a896c_other field_00");
#endif

typedef struct R5Obj_002a8af8_other {
    s32 field_00;
} R5Obj_002a8af8_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a8af8_other, field_00) == 0x0, "R5Obj_002a8af8_other field_00");
#endif

typedef struct R5Obj_002a8af8_value {
    u8 pad_80[0x80];
    void * field_80;
} R5Obj_002a8af8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a8af8_value, field_80) == 0x80, "R5Obj_002a8af8_value field_80");
#endif

typedef struct R5Obj_002a8d84_extra {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002a8d84_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a8d84_extra, field_04) == 0x4, "R5Obj_002a8d84_extra field_04");
#endif

typedef struct R5Obj_002a8e40_value {
    u8 pad_80[0x80];
    union {
        u32 m_u32;
        void * m_ptr;
    } field_80;
} R5Obj_002a8e40_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a8e40_value, field_80) == 0x80, "R5Obj_002a8e40_value field_80");
#endif

typedef struct R5Obj_002a95f0_value {
    u8 pad_6c[0x6c];
    u32 field_6c;
    u32 field_70;
    union {
        s32 m_s32;
        void * m_ptr;
    } field_74;
    union {
        s32 m_s32;
        void * m_ptr;
    } field_78;
    u32 field_7c;
    u32 field_80;
} R5Obj_002a95f0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a95f0_value, field_6c) == 0x6c, "R5Obj_002a95f0_value field_6c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a95f0_value, field_70) == 0x70, "R5Obj_002a95f0_value field_70");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a95f0_value, field_74) == 0x74, "R5Obj_002a95f0_value field_74");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a95f0_value, field_78) == 0x78, "R5Obj_002a95f0_value field_78");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a95f0_value, field_7c) == 0x7c, "R5Obj_002a95f0_value field_7c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a95f0_value, field_80) == 0x80, "R5Obj_002a95f0_value field_80");
#endif

typedef struct R5Obj_002a9678_value {
    u8 pad_6c[0x6c];
    u32 field_6c;
    u32 field_70;
    union {
        s32 m_s32;
        void * m_ptr;
    } field_74;
    union {
        s32 m_s32;
        void * m_ptr;
    } field_78;
    u32 field_7c;
    u32 field_80;
} R5Obj_002a9678_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a9678_value, field_6c) == 0x6c, "R5Obj_002a9678_value field_6c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a9678_value, field_70) == 0x70, "R5Obj_002a9678_value field_70");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a9678_value, field_74) == 0x74, "R5Obj_002a9678_value field_74");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a9678_value, field_78) == 0x78, "R5Obj_002a9678_value field_78");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a9678_value, field_7c) == 0x7c, "R5Obj_002a9678_value field_7c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a9678_value, field_80) == 0x80, "R5Obj_002a9678_value field_80");
#endif

typedef struct R5Obj_002a9700_third {
    u32 field_00;
} R5Obj_002a9700_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a9700_third, field_00) == 0x0, "R5Obj_002a9700_third field_00");
#endif

typedef struct R5Obj_002a98bc_fourth {
    u32 field_00;
} R5Obj_002a98bc_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a98bc_fourth, field_00) == 0x0, "R5Obj_002a98bc_fourth field_00");
#endif

typedef struct R5Obj_002a993c_fourth {
    s32 field_00;
} R5Obj_002a993c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a993c_fourth, field_00) == 0x0, "R5Obj_002a993c_fourth field_00");
#endif

typedef struct R5Obj_002a993c_third {
    u32 field_00;
} R5Obj_002a993c_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a993c_third, field_00) == 0x0, "R5Obj_002a993c_third field_00");
#endif

typedef struct R5Obj_002a99c4_self {
    u8 pad_8000[0x8000];
    u32 field_8000;
} R5Obj_002a99c4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a99c4_self, field_8000) == 0x8000, "R5Obj_002a99c4_self field_8000");
#endif

typedef struct R5Obj_002a9a98_self {
    u8 pad_8000[0x8000];
    u32 field_8000;
} R5Obj_002a9a98_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a9a98_self, field_8000) == 0x8000, "R5Obj_002a9a98_self field_8000");
#endif

typedef struct R5Obj_002aa224_extra {
    u8 pad_10[0x10];
    u32 field_10;
} R5Obj_002aa224_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aa224_extra, field_10) == 0x10, "R5Obj_002aa224_extra field_10");
#endif

typedef struct R5Obj_002aa250_value {
    u8 pad_0c[0xc];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_0c;
} R5Obj_002aa250_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aa250_value, field_0c) == 0xc, "R5Obj_002aa250_value field_0c");
#endif

typedef struct R5Obj_002aa288_value {
    u8 pad_2c[0x2c];
    u32 field_2c;
    union {
        s32 m_s32;
        void * m_ptr;
    } field_30;
    union {
        s32 m_s32;
        void * m_ptr;
    } field_34;
    u32 field_38;
} R5Obj_002aa288_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aa288_value, field_2c) == 0x2c, "R5Obj_002aa288_value field_2c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aa288_value, field_30) == 0x30, "R5Obj_002aa288_value field_30");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aa288_value, field_34) == 0x34, "R5Obj_002aa288_value field_34");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aa288_value, field_38) == 0x38, "R5Obj_002aa288_value field_38");
#endif

typedef struct R5Obj_002aa2d4_extra {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_002aa2d4_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aa2d4_extra, field_14) == 0x14, "R5Obj_002aa2d4_extra field_14");
#endif

typedef struct R5Obj_002aa358_extra {
    u8 pad_0c[0xc];
    s32 field_0c;
} R5Obj_002aa358_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aa358_extra, field_0c) == 0xc, "R5Obj_002aa358_extra field_0c");
#endif

typedef struct R5Obj_002aa3e0_self {
    s32 field_00;
} R5Obj_002aa3e0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aa3e0_self, field_00) == 0x0, "R5Obj_002aa3e0_self field_00");
#endif

typedef struct R5Obj_002aa4b4_value {
    u8 pad_10[0x10];
    s32 field_10;
    s32 field_14;
} R5Obj_002aa4b4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aa4b4_value, field_10) == 0x10, "R5Obj_002aa4b4_value field_10");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aa4b4_value, field_14) == 0x14, "R5Obj_002aa4b4_value field_14");
#endif

typedef struct R5Obj_002aa4e4_extra {
    u8 pad_04[0x4];
    s32 field_04;
    s32 field_08;
} R5Obj_002aa4e4_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aa4e4_extra, field_04) == 0x4, "R5Obj_002aa4e4_extra field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aa4e4_extra, field_08) == 0x8, "R5Obj_002aa4e4_extra field_08");
#endif

typedef struct R5Obj_002aa5f0_value {
    u8 pad_38[0x38];
    s32 field_38;
} R5Obj_002aa5f0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aa5f0_value, field_38) == 0x38, "R5Obj_002aa5f0_value field_38");
#endif

typedef struct R5Obj_002aa700_extra {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_002aa700_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aa700_extra, field_14) == 0x14, "R5Obj_002aa700_extra field_14");
#endif

typedef struct R5Obj_002aa7d4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_0c[0x8];
    u32 field_0c;
    u8 pad_18[0x8];
    u32 field_18;
} R5Obj_002aa7d4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aa7d4_self, field_00) == 0x0, "R5Obj_002aa7d4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aa7d4_self, field_0c) == 0xc, "R5Obj_002aa7d4_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aa7d4_self, field_18) == 0x18, "R5Obj_002aa7d4_self field_18");
#endif

typedef struct R5Obj_002aa874_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_0c[0x8];
    u32 field_0c;
    u8 pad_18[0x8];
    u32 field_18;
} R5Obj_002aa874_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aa874_self, field_00) == 0x0, "R5Obj_002aa874_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aa874_self, field_0c) == 0xc, "R5Obj_002aa874_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aa874_self, field_18) == 0x18, "R5Obj_002aa874_self field_18");
#endif

typedef struct R5Obj_002aa904_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_0c[0x8];
    u32 field_0c;
    u8 pad_18[0x8];
    u32 field_18;
} R5Obj_002aa904_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aa904_self, field_00) == 0x0, "R5Obj_002aa904_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aa904_self, field_0c) == 0xc, "R5Obj_002aa904_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aa904_self, field_18) == 0x18, "R5Obj_002aa904_self field_18");
#endif

typedef struct R5Obj_002aa994_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_2c[0x28];
    u32 field_2c;
    u8 pad_3c[0xc];
    u32 field_3c;
    u32 field_40;
    u32 field_44;
} R5Obj_002aa994_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aa994_self, field_00) == 0x0, "R5Obj_002aa994_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aa994_self, field_2c) == 0x2c, "R5Obj_002aa994_self field_2c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aa994_self, field_3c) == 0x3c, "R5Obj_002aa994_self field_3c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aa994_self, field_40) == 0x40, "R5Obj_002aa994_self field_40");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aa994_self, field_44) == 0x44, "R5Obj_002aa994_self field_44");
#endif

typedef struct R5Obj_002aaa28_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_2c[0x28];
    u32 field_2c;
    u8 pad_3c[0xc];
    u32 field_3c;
    u32 field_40;
    u32 field_44;
} R5Obj_002aaa28_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aaa28_self, field_00) == 0x0, "R5Obj_002aaa28_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aaa28_self, field_2c) == 0x2c, "R5Obj_002aaa28_self field_2c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aaa28_self, field_3c) == 0x3c, "R5Obj_002aaa28_self field_3c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aaa28_self, field_40) == 0x40, "R5Obj_002aaa28_self field_40");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aaa28_self, field_44) == 0x44, "R5Obj_002aaa28_self field_44");
#endif

typedef struct R5Obj_002aaaac_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_2c[0x28];
    u32 field_2c;
    u8 pad_3c[0xc];
    u32 field_3c;
    u32 field_40;
    u32 field_44;
} R5Obj_002aaaac_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aaaac_self, field_00) == 0x0, "R5Obj_002aaaac_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aaaac_self, field_2c) == 0x2c, "R5Obj_002aaaac_self field_2c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aaaac_self, field_3c) == 0x3c, "R5Obj_002aaaac_self field_3c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aaaac_self, field_40) == 0x40, "R5Obj_002aaaac_self field_40");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aaaac_self, field_44) == 0x44, "R5Obj_002aaaac_self field_44");
#endif

typedef struct R5Obj_002aab30_other {
    s32 field_00;
} R5Obj_002aab30_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aab30_other, field_00) == 0x0, "R5Obj_002aab30_other field_00");
#endif

typedef struct R5Obj_002aab30_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_0c[0x8];
    u32 field_0c;
    u8 pad_14[0x4];
    u32 field_14;
    u8 pad_1c[0x4];
    u32 field_1c;
    u8 field_20;
} R5Obj_002aab30_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aab30_self, field_00) == 0x0, "R5Obj_002aab30_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aab30_self, field_0c) == 0xc, "R5Obj_002aab30_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aab30_self, field_14) == 0x14, "R5Obj_002aab30_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aab30_self, field_1c) == 0x1c, "R5Obj_002aab30_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aab30_self, field_20) == 0x20, "R5Obj_002aab30_self field_20");
#endif

typedef struct R5Obj_002aabf0_other {
    s32 field_00;
} R5Obj_002aabf0_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aabf0_other, field_00) == 0x0, "R5Obj_002aabf0_other field_00");
#endif

typedef struct R5Obj_002aabf0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_0c[0x8];
    u32 field_0c;
    u8 pad_14[0x4];
    u32 field_14;
    u8 pad_1c[0x4];
    u32 field_1c;
    u8 field_20;
} R5Obj_002aabf0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aabf0_self, field_00) == 0x0, "R5Obj_002aabf0_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aabf0_self, field_0c) == 0xc, "R5Obj_002aabf0_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aabf0_self, field_14) == 0x14, "R5Obj_002aabf0_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aabf0_self, field_1c) == 0x1c, "R5Obj_002aabf0_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aabf0_self, field_20) == 0x20, "R5Obj_002aabf0_self field_20");
#endif

typedef struct R5Obj_002aacb0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002aacb0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aacb0_self, field_00) == 0x0, "R5Obj_002aacb0_self field_00");
#endif

typedef struct R5Obj_002aae04_extra {
    u8 pad_14[0x14];
    s32 field_14;
    u8 pad_30[0x18];
    s32 field_30;
    u8 pad_38[0x4];
    s32 field_38;
    s32 field_3c;
    union {
        u32 m_u32;
        s32 m_s32;
        void * m_ptr;
    } field_40;
    void * field_44;
} R5Obj_002aae04_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aae04_extra, field_14) == 0x14, "R5Obj_002aae04_extra field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aae04_extra, field_30) == 0x30, "R5Obj_002aae04_extra field_30");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aae04_extra, field_38) == 0x38, "R5Obj_002aae04_extra field_38");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aae04_extra, field_3c) == 0x3c, "R5Obj_002aae04_extra field_3c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aae04_extra, field_40) == 0x40, "R5Obj_002aae04_extra field_40");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aae04_extra, field_44) == 0x44, "R5Obj_002aae04_extra field_44");
#endif

typedef struct R5Obj_002aae04_third {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
    s32 field_04;
} R5Obj_002aae04_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aae04_third, field_00) == 0x0, "R5Obj_002aae04_third field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aae04_third, field_04) == 0x4, "R5Obj_002aae04_third field_04");
#endif

typedef struct R5Obj_002ab588_other {
    s32 field_00;
} R5Obj_002ab588_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ab588_other, field_00) == 0x0, "R5Obj_002ab588_other field_00");
#endif

typedef struct R5Obj_002ab6b4_other {
    s32 field_00;
} R5Obj_002ab6b4_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ab6b4_other, field_00) == 0x0, "R5Obj_002ab6b4_other field_00");
#endif

typedef struct R5Obj_002ab720_other {
    s32 field_00;
    u8 pad_18[0x14];
    s32 field_18;
} R5Obj_002ab720_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ab720_other, field_00) == 0x0, "R5Obj_002ab720_other field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ab720_other, field_18) == 0x18, "R5Obj_002ab720_other field_18");
#endif

typedef struct R5Obj_002ab838_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_18[0x14];
    u32 field_18;
} R5Obj_002ab838_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ab838_self, field_00) == 0x0, "R5Obj_002ab838_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ab838_self, field_18) == 0x18, "R5Obj_002ab838_self field_18");
#endif

typedef struct R5Obj_002ab970_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_18[0x14];
    u32 field_18;
} R5Obj_002ab970_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ab970_self, field_00) == 0x0, "R5Obj_002ab970_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ab970_self, field_18) == 0x18, "R5Obj_002ab970_self field_18");
#endif

typedef struct R5Obj_002abbb8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u16 field_14;
} R5Obj_002abbb8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002abbb8_self, field_00) == 0x0, "R5Obj_002abbb8_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002abbb8_self, field_14) == 0x14, "R5Obj_002abbb8_self field_14");
#endif

typedef struct R5Obj_002abbf8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u16 field_14;
} R5Obj_002abbf8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002abbf8_self, field_00) == 0x0, "R5Obj_002abbf8_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002abbf8_self, field_14) == 0x14, "R5Obj_002abbf8_self field_14");
#endif

typedef struct R5Obj_002abc38_extra {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002abc38_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002abc38_extra, field_14) == 0x14, "R5Obj_002abc38_extra field_14");
#endif

typedef struct R5Obj_002abc38_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u16 field_14;
} R5Obj_002abc38_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002abc38_self, field_00) == 0x0, "R5Obj_002abc38_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002abc38_self, field_14) == 0x14, "R5Obj_002abc38_self field_14");
#endif

typedef struct R5Obj_002abc7c_extra {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002abc7c_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002abc7c_extra, field_14) == 0x14, "R5Obj_002abc7c_extra field_14");
#endif

typedef struct R5Obj_002abc7c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u16 field_14;
} R5Obj_002abc7c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002abc7c_self, field_00) == 0x0, "R5Obj_002abc7c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002abc7c_self, field_14) == 0x14, "R5Obj_002abc7c_self field_14");
#endif

typedef struct R5Obj_002abcc0_extra {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002abcc0_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002abcc0_extra, field_14) == 0x14, "R5Obj_002abcc0_extra field_14");
#endif

typedef struct R5Obj_002abcc0_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002abcc0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002abcc0_value, field_14) == 0x14, "R5Obj_002abcc0_value field_14");
#endif

typedef struct R5Obj_002abd70_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002abd70_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002abd70_value, field_14) == 0x14, "R5Obj_002abd70_value field_14");
#endif

typedef struct R5Obj_002abd80_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_002abd80_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002abd80_value, field_14) == 0x14, "R5Obj_002abd80_value field_14");
#endif

typedef struct R5Obj_002abdc4_self {
    s32 field_00;
} R5Obj_002abdc4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002abdc4_self, field_00) == 0x0, "R5Obj_002abdc4_self field_00");
#endif

typedef struct R5Obj_002abe14_self {
    s32 field_00;
} R5Obj_002abe14_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002abe14_self, field_00) == 0x0, "R5Obj_002abe14_self field_00");
#endif

typedef struct R5Obj_002ac0e8_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002ac0e8_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ac0e8_fourth, field_00) == 0x0, "R5Obj_002ac0e8_fourth field_00");
#endif

typedef struct R5Obj_002ac178_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002ac178_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ac178_other, field_00) == 0x0, "R5Obj_002ac178_other field_00");
#endif

typedef struct R5Obj_002ac178_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002ac178_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ac178_value, field_14) == 0x14, "R5Obj_002ac178_value field_14");
#endif

typedef struct R5Obj_002ac28c_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002ac28c_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ac28c_third, field_00) == 0x0, "R5Obj_002ac28c_third field_00");
#endif

typedef struct R5Obj_002ac300_extra {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002ac300_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ac300_extra, field_14) == 0x14, "R5Obj_002ac300_extra field_14");
#endif

typedef struct R5Obj_002ac43c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002ac43c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ac43c_self, field_00) == 0x0, "R5Obj_002ac43c_self field_00");
#endif

typedef struct R5Obj_002ac488_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002ac488_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ac488_fourth, field_00) == 0x0, "R5Obj_002ac488_fourth field_00");
#endif

typedef struct R5Obj_002ac488_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002ac488_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ac488_value, field_14) == 0x14, "R5Obj_002ac488_value field_14");
#endif

typedef struct R5Obj_002ac508_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002ac508_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ac508_fourth, field_00) == 0x0, "R5Obj_002ac508_fourth field_00");
#endif

typedef struct R5Obj_002ac508_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002ac508_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ac508_value, field_14) == 0x14, "R5Obj_002ac508_value field_14");
#endif

typedef struct R5Obj_002ac588_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002ac588_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ac588_fourth, field_00) == 0x0, "R5Obj_002ac588_fourth field_00");
#endif

typedef struct R5Obj_002ac588_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002ac588_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ac588_value, field_14) == 0x14, "R5Obj_002ac588_value field_14");
#endif

typedef struct R5Obj_002ac60c_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002ac60c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ac60c_fourth, field_00) == 0x0, "R5Obj_002ac60c_fourth field_00");
#endif

typedef struct R5Obj_002ac60c_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002ac60c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ac60c_value, field_14) == 0x14, "R5Obj_002ac60c_value field_14");
#endif

typedef struct R5Obj_002ac6cc_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002ac6cc_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ac6cc_fourth, field_00) == 0x0, "R5Obj_002ac6cc_fourth field_00");
#endif

typedef struct R5Obj_002ac6cc_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002ac6cc_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ac6cc_value, field_14) == 0x14, "R5Obj_002ac6cc_value field_14");
#endif

typedef struct R5Obj_002ac788_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002ac788_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ac788_fourth, field_00) == 0x0, "R5Obj_002ac788_fourth field_00");
#endif

typedef struct R5Obj_002ac788_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002ac788_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ac788_value, field_14) == 0x14, "R5Obj_002ac788_value field_14");
#endif

typedef struct R5Obj_002ac824_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002ac824_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ac824_fourth, field_00) == 0x0, "R5Obj_002ac824_fourth field_00");
#endif

typedef struct R5Obj_002ac824_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002ac824_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ac824_value, field_14) == 0x14, "R5Obj_002ac824_value field_14");
#endif

typedef struct R5Obj_002ac8a8_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002ac8a8_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ac8a8_fourth, field_00) == 0x0, "R5Obj_002ac8a8_fourth field_00");
#endif

typedef struct R5Obj_002ac8a8_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002ac8a8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ac8a8_value, field_14) == 0x14, "R5Obj_002ac8a8_value field_14");
#endif

typedef struct R5Obj_002ac92c_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002ac92c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ac92c_fourth, field_00) == 0x0, "R5Obj_002ac92c_fourth field_00");
#endif

typedef struct R5Obj_002ac92c_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002ac92c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ac92c_value, field_14) == 0x14, "R5Obj_002ac92c_value field_14");
#endif

typedef struct R5Obj_002ac9ac_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002ac9ac_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ac9ac_fourth, field_00) == 0x0, "R5Obj_002ac9ac_fourth field_00");
#endif

typedef struct R5Obj_002ac9ac_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002ac9ac_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ac9ac_value, field_14) == 0x14, "R5Obj_002ac9ac_value field_14");
#endif

typedef struct R5Obj_002aca30_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002aca30_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aca30_fourth, field_00) == 0x0, "R5Obj_002aca30_fourth field_00");
#endif

typedef struct R5Obj_002aca30_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002aca30_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aca30_value, field_14) == 0x14, "R5Obj_002aca30_value field_14");
#endif

typedef struct R5Obj_002acab0_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002acab0_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002acab0_fourth, field_00) == 0x0, "R5Obj_002acab0_fourth field_00");
#endif

typedef struct R5Obj_002acab0_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002acab0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002acab0_value, field_14) == 0x14, "R5Obj_002acab0_value field_14");
#endif

typedef struct R5Obj_002acb34_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_002acb34_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002acb34_value, field_14) == 0x14, "R5Obj_002acb34_value field_14");
#endif

typedef struct R5Obj_002acb7c_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002acb7c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002acb7c_value, field_14) == 0x14, "R5Obj_002acb7c_value field_14");
#endif

typedef struct R5Obj_002acbc4_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002acbc4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002acbc4_value, field_14) == 0x14, "R5Obj_002acbc4_value field_14");
#endif

typedef struct R5Obj_002acc0c_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_002acc0c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002acc0c_value, field_14) == 0x14, "R5Obj_002acc0c_value field_14");
#endif

typedef struct R5Obj_002acc64_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_002acc64_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002acc64_value, field_14) == 0x14, "R5Obj_002acc64_value field_14");
#endif

typedef struct R5Obj_002accbc_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_002accbc_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002accbc_value, field_14) == 0x14, "R5Obj_002accbc_value field_14");
#endif

typedef struct R5Obj_002acd10_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_002acd10_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002acd10_value, field_14) == 0x14, "R5Obj_002acd10_value field_14");
#endif

typedef struct R5Obj_002acd64_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002acd64_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002acd64_fourth, field_00) == 0x0, "R5Obj_002acd64_fourth field_00");
#endif

typedef struct R5Obj_002acd64_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002acd64_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002acd64_value, field_14) == 0x14, "R5Obj_002acd64_value field_14");
#endif

typedef struct R5Obj_002acde4_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002acde4_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002acde4_fourth, field_00) == 0x0, "R5Obj_002acde4_fourth field_00");
#endif

typedef struct R5Obj_002acde4_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002acde4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002acde4_value, field_14) == 0x14, "R5Obj_002acde4_value field_14");
#endif

typedef struct R5Obj_002ace64_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002ace64_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ace64_fourth, field_00) == 0x0, "R5Obj_002ace64_fourth field_00");
#endif

typedef struct R5Obj_002ace64_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002ace64_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ace64_value, field_14) == 0x14, "R5Obj_002ace64_value field_14");
#endif

typedef struct R5Obj_002acee4_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002acee4_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002acee4_fourth, field_00) == 0x0, "R5Obj_002acee4_fourth field_00");
#endif

typedef struct R5Obj_002acee4_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002acee4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002acee4_value, field_14) == 0x14, "R5Obj_002acee4_value field_14");
#endif

typedef struct R5Obj_002acf64_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002acf64_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002acf64_fourth, field_00) == 0x0, "R5Obj_002acf64_fourth field_00");
#endif

typedef struct R5Obj_002acf64_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002acf64_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002acf64_value, field_14) == 0x14, "R5Obj_002acf64_value field_14");
#endif

typedef struct R5Obj_002acfe4_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002acfe4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002acfe4_value, field_14) == 0x14, "R5Obj_002acfe4_value field_14");
#endif

typedef struct R5Obj_002ad1d8_extra {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002ad1d8_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ad1d8_extra, field_14) == 0x14, "R5Obj_002ad1d8_extra field_14");
#endif

typedef struct R5Obj_002ad274_other {
    s32 field_00;
} R5Obj_002ad274_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ad274_other, field_00) == 0x0, "R5Obj_002ad274_other field_00");
#endif

typedef struct R5Obj_002ad33c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u8 field_14;
} R5Obj_002ad33c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ad33c_self, field_00) == 0x0, "R5Obj_002ad33c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ad33c_self, field_14) == 0x14, "R5Obj_002ad33c_self field_14");
#endif

typedef struct R5Obj_002ad37c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u8 field_14;
} R5Obj_002ad37c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ad37c_self, field_00) == 0x0, "R5Obj_002ad37c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ad37c_self, field_14) == 0x14, "R5Obj_002ad37c_self field_14");
#endif

typedef struct R5Obj_002ad3bc_extra {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002ad3bc_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ad3bc_extra, field_14) == 0x14, "R5Obj_002ad3bc_extra field_14");
#endif

typedef struct R5Obj_002ad3bc_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u8 field_14;
} R5Obj_002ad3bc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ad3bc_self, field_00) == 0x0, "R5Obj_002ad3bc_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ad3bc_self, field_14) == 0x14, "R5Obj_002ad3bc_self field_14");
#endif

typedef struct R5Obj_002ad400_extra {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002ad400_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ad400_extra, field_14) == 0x14, "R5Obj_002ad400_extra field_14");
#endif

typedef struct R5Obj_002ad400_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u8 field_14;
} R5Obj_002ad400_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ad400_self, field_00) == 0x0, "R5Obj_002ad400_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ad400_self, field_14) == 0x14, "R5Obj_002ad400_self field_14");
#endif

typedef struct R5Obj_002ad444_extra {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002ad444_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ad444_extra, field_14) == 0x14, "R5Obj_002ad444_extra field_14");
#endif

typedef struct R5Obj_002ad444_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002ad444_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ad444_value, field_14) == 0x14, "R5Obj_002ad444_value field_14");
#endif

typedef struct R5Obj_002ad4f4_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002ad4f4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ad4f4_value, field_14) == 0x14, "R5Obj_002ad4f4_value field_14");
#endif

typedef struct R5Obj_002ad504_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_002ad504_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ad504_value, field_14) == 0x14, "R5Obj_002ad504_value field_14");
#endif

typedef struct R5Obj_002ad548_self {
    s32 field_00;
} R5Obj_002ad548_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ad548_self, field_00) == 0x0, "R5Obj_002ad548_self field_00");
#endif

typedef struct R5Obj_002ad598_self {
    s32 field_00;
} R5Obj_002ad598_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ad598_self, field_00) == 0x0, "R5Obj_002ad598_self field_00");
#endif

typedef struct R5Obj_002ad73c_other {
    s32 field_00;
} R5Obj_002ad73c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ad73c_other, field_00) == 0x0, "R5Obj_002ad73c_other field_00");
#endif

typedef struct R5Obj_002ad86c_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002ad86c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ad86c_fourth, field_00) == 0x0, "R5Obj_002ad86c_fourth field_00");
#endif

typedef struct R5Obj_002ad8fc_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002ad8fc_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ad8fc_other, field_00) == 0x0, "R5Obj_002ad8fc_other field_00");
#endif

typedef struct R5Obj_002ad8fc_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002ad8fc_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ad8fc_value, field_14) == 0x14, "R5Obj_002ad8fc_value field_14");
#endif

typedef struct R5Obj_002ada10_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002ada10_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ada10_third, field_00) == 0x0, "R5Obj_002ada10_third field_00");
#endif

typedef struct R5Obj_002ada84_extra {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002ada84_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ada84_extra, field_14) == 0x14, "R5Obj_002ada84_extra field_14");
#endif

typedef struct R5Obj_002adbc0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002adbc0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002adbc0_self, field_00) == 0x0, "R5Obj_002adbc0_self field_00");
#endif

typedef struct R5Obj_002adc0c_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002adc0c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002adc0c_fourth, field_00) == 0x0, "R5Obj_002adc0c_fourth field_00");
#endif

typedef struct R5Obj_002adc0c_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002adc0c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002adc0c_value, field_14) == 0x14, "R5Obj_002adc0c_value field_14");
#endif

typedef struct R5Obj_002adc8c_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002adc8c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002adc8c_fourth, field_00) == 0x0, "R5Obj_002adc8c_fourth field_00");
#endif

typedef struct R5Obj_002adc8c_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002adc8c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002adc8c_value, field_14) == 0x14, "R5Obj_002adc8c_value field_14");
#endif

typedef struct R5Obj_002add0c_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002add0c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002add0c_fourth, field_00) == 0x0, "R5Obj_002add0c_fourth field_00");
#endif

typedef struct R5Obj_002add0c_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002add0c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002add0c_value, field_14) == 0x14, "R5Obj_002add0c_value field_14");
#endif

typedef struct R5Obj_002add90_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002add90_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002add90_fourth, field_00) == 0x0, "R5Obj_002add90_fourth field_00");
#endif

typedef struct R5Obj_002add90_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002add90_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002add90_value, field_14) == 0x14, "R5Obj_002add90_value field_14");
#endif

typedef struct R5Obj_002ade50_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002ade50_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ade50_fourth, field_00) == 0x0, "R5Obj_002ade50_fourth field_00");
#endif

typedef struct R5Obj_002ade50_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002ade50_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ade50_value, field_14) == 0x14, "R5Obj_002ade50_value field_14");
#endif

typedef struct R5Obj_002adf0c_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002adf0c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002adf0c_fourth, field_00) == 0x0, "R5Obj_002adf0c_fourth field_00");
#endif

typedef struct R5Obj_002adf0c_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002adf0c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002adf0c_value, field_14) == 0x14, "R5Obj_002adf0c_value field_14");
#endif

typedef struct R5Obj_002adfd0_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002adfd0_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002adfd0_fourth, field_00) == 0x0, "R5Obj_002adfd0_fourth field_00");
#endif

typedef struct R5Obj_002adfd0_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002adfd0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002adfd0_value, field_14) == 0x14, "R5Obj_002adfd0_value field_14");
#endif

typedef struct R5Obj_002ae054_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002ae054_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ae054_fourth, field_00) == 0x0, "R5Obj_002ae054_fourth field_00");
#endif

typedef struct R5Obj_002ae054_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002ae054_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ae054_value, field_14) == 0x14, "R5Obj_002ae054_value field_14");
#endif

typedef struct R5Obj_002ae0d8_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002ae0d8_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ae0d8_fourth, field_00) == 0x0, "R5Obj_002ae0d8_fourth field_00");
#endif

typedef struct R5Obj_002ae0d8_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002ae0d8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ae0d8_value, field_14) == 0x14, "R5Obj_002ae0d8_value field_14");
#endif

typedef struct R5Obj_002ae158_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002ae158_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ae158_fourth, field_00) == 0x0, "R5Obj_002ae158_fourth field_00");
#endif

typedef struct R5Obj_002ae158_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002ae158_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ae158_value, field_14) == 0x14, "R5Obj_002ae158_value field_14");
#endif

typedef struct R5Obj_002ae1dc_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002ae1dc_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ae1dc_fourth, field_00) == 0x0, "R5Obj_002ae1dc_fourth field_00");
#endif

typedef struct R5Obj_002ae1dc_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002ae1dc_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ae1dc_value, field_14) == 0x14, "R5Obj_002ae1dc_value field_14");
#endif

typedef struct R5Obj_002ae25c_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002ae25c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ae25c_fourth, field_00) == 0x0, "R5Obj_002ae25c_fourth field_00");
#endif

typedef struct R5Obj_002ae25c_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002ae25c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ae25c_value, field_14) == 0x14, "R5Obj_002ae25c_value field_14");
#endif

typedef struct R5Obj_002ae2e0_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_002ae2e0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ae2e0_value, field_14) == 0x14, "R5Obj_002ae2e0_value field_14");
#endif

typedef struct R5Obj_002ae328_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002ae328_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ae328_value, field_14) == 0x14, "R5Obj_002ae328_value field_14");
#endif

typedef struct R5Obj_002ae370_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002ae370_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ae370_value, field_14) == 0x14, "R5Obj_002ae370_value field_14");
#endif

typedef struct R5Obj_002ae3b8_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_002ae3b8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ae3b8_value, field_14) == 0x14, "R5Obj_002ae3b8_value field_14");
#endif

typedef struct R5Obj_002ae410_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_002ae410_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ae410_value, field_14) == 0x14, "R5Obj_002ae410_value field_14");
#endif

typedef struct R5Obj_002ae468_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_002ae468_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ae468_value, field_14) == 0x14, "R5Obj_002ae468_value field_14");
#endif

typedef struct R5Obj_002ae4bc_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_002ae4bc_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ae4bc_value, field_14) == 0x14, "R5Obj_002ae4bc_value field_14");
#endif

typedef struct R5Obj_002ae510_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002ae510_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ae510_fourth, field_00) == 0x0, "R5Obj_002ae510_fourth field_00");
#endif

typedef struct R5Obj_002ae510_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002ae510_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ae510_value, field_14) == 0x14, "R5Obj_002ae510_value field_14");
#endif

typedef struct R5Obj_002ae590_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002ae590_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ae590_fourth, field_00) == 0x0, "R5Obj_002ae590_fourth field_00");
#endif

typedef struct R5Obj_002ae590_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002ae590_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ae590_value, field_14) == 0x14, "R5Obj_002ae590_value field_14");
#endif

typedef struct R5Obj_002ae610_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002ae610_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ae610_fourth, field_00) == 0x0, "R5Obj_002ae610_fourth field_00");
#endif

typedef struct R5Obj_002ae610_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002ae610_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ae610_value, field_14) == 0x14, "R5Obj_002ae610_value field_14");
#endif

typedef struct R5Obj_002ae690_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002ae690_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ae690_fourth, field_00) == 0x0, "R5Obj_002ae690_fourth field_00");
#endif

typedef struct R5Obj_002ae690_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002ae690_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ae690_value, field_14) == 0x14, "R5Obj_002ae690_value field_14");
#endif

typedef struct R5Obj_002ae710_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002ae710_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ae710_fourth, field_00) == 0x0, "R5Obj_002ae710_fourth field_00");
#endif

typedef struct R5Obj_002ae710_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002ae710_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ae710_value, field_14) == 0x14, "R5Obj_002ae710_value field_14");
#endif

typedef struct R5Obj_002ae790_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002ae790_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ae790_value, field_14) == 0x14, "R5Obj_002ae790_value field_14");
#endif

typedef struct R5Obj_002ae984_extra {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002ae984_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ae984_extra, field_14) == 0x14, "R5Obj_002ae984_extra field_14");
#endif

typedef struct R5Obj_002aea20_other {
    s32 field_00;
} R5Obj_002aea20_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aea20_other, field_00) == 0x0, "R5Obj_002aea20_other field_00");
#endif

typedef struct R5Obj_002aeae8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_24[0x20];
    u32 field_24;
} R5Obj_002aeae8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aeae8_self, field_00) == 0x0, "R5Obj_002aeae8_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aeae8_self, field_24) == 0x24, "R5Obj_002aeae8_self field_24");
#endif

typedef struct R5Obj_002aeb1c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_24[0x20];
    u32 field_24;
} R5Obj_002aeb1c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aeb1c_self, field_00) == 0x0, "R5Obj_002aeb1c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aeb1c_self, field_24) == 0x24, "R5Obj_002aeb1c_self field_24");
#endif

typedef struct R5Obj_002aeb50_value {
    u8 pad_24[0x24];
    s32 field_24;
} R5Obj_002aeb50_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aeb50_value, field_24) == 0x24, "R5Obj_002aeb50_value field_24");
#endif

typedef struct R5Obj_002aefe8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002aefe8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002aefe8_self, field_00) == 0x0, "R5Obj_002aefe8_self field_00");
#endif

typedef struct R5Obj_002af258_self {
    s32 field_00;
} R5Obj_002af258_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002af258_self, field_00) == 0x0, "R5Obj_002af258_self field_00");
#endif

typedef struct R5Obj_002af330_self {
    s32 field_00;
} R5Obj_002af330_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002af330_self, field_00) == 0x0, "R5Obj_002af330_self field_00");
#endif

typedef struct R5Obj_002af4fc_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_20[0x1c];
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u32 field_2c;
} R5Obj_002af4fc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002af4fc_self, field_00) == 0x0, "R5Obj_002af4fc_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002af4fc_self, field_20) == 0x20, "R5Obj_002af4fc_self field_20");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002af4fc_self, field_24) == 0x24, "R5Obj_002af4fc_self field_24");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002af4fc_self, field_28) == 0x28, "R5Obj_002af4fc_self field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002af4fc_self, field_2c) == 0x2c, "R5Obj_002af4fc_self field_2c");
#endif

typedef struct R5Obj_002af560_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_20[0x1c];
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u32 field_2c;
} R5Obj_002af560_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002af560_self, field_00) == 0x0, "R5Obj_002af560_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002af560_self, field_20) == 0x20, "R5Obj_002af560_self field_20");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002af560_self, field_24) == 0x24, "R5Obj_002af560_self field_24");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002af560_self, field_28) == 0x28, "R5Obj_002af560_self field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002af560_self, field_2c) == 0x2c, "R5Obj_002af560_self field_2c");
#endif

typedef struct R5Obj_002af620_value {
    u8 pad_24[0x24];
    s32 field_24;
    s32 field_28;
    s32 field_2c;
} R5Obj_002af620_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002af620_value, field_24) == 0x24, "R5Obj_002af620_value field_24");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002af620_value, field_28) == 0x28, "R5Obj_002af620_value field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002af620_value, field_2c) == 0x2c, "R5Obj_002af620_value field_2c");
#endif

typedef struct R5Obj_002af690_value {
    u8 pad_24[0x24];
    s32 field_24;
    s32 field_28;
    s32 field_2c;
} R5Obj_002af690_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002af690_value, field_24) == 0x24, "R5Obj_002af690_value field_24");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002af690_value, field_28) == 0x28, "R5Obj_002af690_value field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002af690_value, field_2c) == 0x2c, "R5Obj_002af690_value field_2c");
#endif

typedef struct R5Obj_002af70c_value {
    u8 pad_24[0x24];
    s32 field_24;
    s32 field_28;
    s32 field_2c;
} R5Obj_002af70c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002af70c_value, field_24) == 0x24, "R5Obj_002af70c_value field_24");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002af70c_value, field_28) == 0x28, "R5Obj_002af70c_value field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002af70c_value, field_2c) == 0x2c, "R5Obj_002af70c_value field_2c");
#endif

typedef struct R5Obj_002af774_value {
    u8 pad_24[0x24];
    s32 field_24;
    s32 field_28;
    s32 field_2c;
} R5Obj_002af774_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002af774_value, field_24) == 0x24, "R5Obj_002af774_value field_24");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002af774_value, field_28) == 0x28, "R5Obj_002af774_value field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002af774_value, field_2c) == 0x2c, "R5Obj_002af774_value field_2c");
#endif

typedef struct R5Obj_002af7f0_extra {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_002af7f0_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002af7f0_extra, field_14) == 0x14, "R5Obj_002af7f0_extra field_14");
#endif

typedef struct R5Obj_002af8ac_extra {
    u8 pad_24[0x24];
    s32 field_24;
    s32 field_28;
    s32 field_2c;
} R5Obj_002af8ac_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002af8ac_extra, field_24) == 0x24, "R5Obj_002af8ac_extra field_24");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002af8ac_extra, field_28) == 0x28, "R5Obj_002af8ac_extra field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002af8ac_extra, field_2c) == 0x2c, "R5Obj_002af8ac_extra field_2c");
#endif

typedef struct R5Obj_002af8ac_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002af8ac_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002af8ac_self, field_00) == 0x0, "R5Obj_002af8ac_self field_00");
#endif

typedef struct R5Obj_002af98c_third {
    s32 field_00;
} R5Obj_002af98c_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002af98c_third, field_00) == 0x0, "R5Obj_002af98c_third field_00");
#endif

typedef struct R5Obj_002afd1c_value {
    u8 pad_20[0x20];
    u32 field_20;
} R5Obj_002afd1c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002afd1c_value, field_20) == 0x20, "R5Obj_002afd1c_value field_20");
#endif

typedef struct R5Obj_002afdf8_other {
    u32 field_00;
} R5Obj_002afdf8_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002afdf8_other, field_00) == 0x0, "R5Obj_002afdf8_other field_00");
#endif

typedef struct R5Obj_002afe04_other {
    u32 field_00;
} R5Obj_002afe04_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002afe04_other, field_00) == 0x0, "R5Obj_002afe04_other field_00");
#endif

typedef struct R5Obj_002afe48_other {
    s32 field_00;
} R5Obj_002afe48_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002afe48_other, field_00) == 0x0, "R5Obj_002afe48_other field_00");
#endif

extern u8 r5_sym_004aecdc[];
extern u8 r5_sym_004aed80[];
extern u8 r5_sym_004aed9c[];
extern u8 r5_sym_004aed9d[];
extern u8 r5_sym_004aedfc[];
extern u8 r5_sym_004aee2c[];
extern u8 r5_sym_004aee38[];
extern u8 r5_sym_004aee50[];
extern u8 r5_sym_004aee58[];
extern u8 r5_sym_004aee5c[];
extern u8 r5_sym_004aee64[];
extern u8 r5_sym_004aef70[];
extern u8 r5_sym_004af18c[];
extern u8 r5_sym_004af190[];
extern u8 r5_sym_004af194[];
extern u8 r5_sym_004af198[];
extern u8 r5_sym_004af1a0[];
extern u8 r5_sym_004af1a8[];
extern u8 r5_sym_004af374[];
extern u8 r5_sym_004af9c8[];
extern u8 r5_sym_004afa44[];
extern u8 r5_sym_004afa58[];
extern u8 r5_sym_004afa5c[];
extern u8 r5_sym_004afcf4[];
extern u8 r5_sym_004afd00[];
extern u8 r5_sym_004b3430[];
extern u8 r5_sym_004db7c0[];
extern u8 r5_sym_004db808[];
extern u8 r5_sym_004db80c[];
extern u8 r5_sym_004f2ed8[];
extern u8 r5_sym_004f2fdc[];
extern u8 r5_sym_004fb7d8[];
extern u8 r5_sym_004fb7dc[];
extern u8 r5_sym_004fb7e0[];
extern u8 r5_sym_004fb7e4[];
extern u8 r5_sym_004fb7e8[];
extern u8 r5_sym_004fb7ec[];
extern u8 r5_sym_004fb7f0[];
extern u8 r5_sym_004fb7f4[];
extern u8 r5_sym_004fb7f8[];
extern u8 r5_sym_004fb7fc[];
extern u8 r5_sym_004fb800[];
extern u8 r5_sym_004fb804[];
extern u8 r5_sym_004fb808[];
extern u8 r5_sym_004fb80c[];
extern u8 r5_sym_004fb810[];
extern u8 r5_sym_004fb814[];
extern u8 r5_sym_004fb818[];
extern u8 r5_sym_004fb820[];
extern u8 r5_sym_004fb83c[];
extern u8 r5_sym_004fb858[];
extern u8 r5_sym_004fb884[];
extern u8 r5_sym_004fb8a0[];
extern u8 r5_sym_004fb8bc[];
extern u8 r5_sym_004fb8d8[];
extern u8 r5_sym_004fb8f8[];
extern u8 r5_sym_00570fd0[];
extern u8 r5_sym_00570fdc[];
extern u8 r5_sym_002a08e0[];
extern u8 r5_sym_002a09b8[];
extern u8 r5_sym_002a0a54[];
extern u8 r5_sym_002a0b5c[];
extern u8 r5_sym_002a13c4[];
extern u8 r5_sym_002a175c[];
extern u8 r5_sym_002a4088[];
extern u8 r5_sym_002a4d20[];
extern u8 r5_sym_002a193c[];
extern u8 r5_sym_002a7ae8[];
extern u8 r5_sym_002a7b0c[];
extern u8 r5_sym_002a7ef4[];
extern u8 r5_sym_002a7fb0[];
extern u8 r5_sym_002a7fd4[];
extern u8 r5_sym_002a83bc[];
extern u8 r5_sym_002a8478[];
extern u8 r5_sym_002a849c[];
extern u8 r5_sym_002a8888[];
extern u8 r5_sym_002ab4c4[];
extern u8 r5_sym_002ab4e8[];
extern u8 r5_sym_002abb68[];
extern u8 r5_sym_002abb88[];
extern u8 r5_sym_002abbac[];
extern u8 r5_sym_002ad1cc[];
extern u8 r5_sym_002ad30c[];
extern u8 r5_sym_002ad330[];
extern u8 r5_sym_002ae978[];
extern u8 r5_sym_002aeab8[];
extern u8 r5_sym_002aeadc[];
extern u8 r5_sym_002af15c[];
extern u8 r5_sym_002afd5c[];
extern u8 r5_sym_002afd80[];
extern u8 r5_sym_002b03a8[];
extern u8 r5_dataptr_004db7c8[];
extern u8 r5_dataptr_004db7e4[];
extern u8 r5_dataptr_004db7f0[];
extern u8 r5_dataptr_004db7f4[];
extern u8 r5_dataptr_004db7fc[];
extern u8 r5_dataptr_004db800[];
extern u8 r5_dataptr_004db804[];
extern u8 r5_dataptr_004cf150[];
extern u8 r5_dataptr_004cf728[];
extern u8 r5_dataptr_004cf838[];
extern u8 r5_dataptr_004d1010[];
extern u8 r5_dataptr_004d1358[];
extern u8 r5_dataptr_004d1368[];
extern u8 r5_dataptr_004d13a8[];
extern u8 r5_dataptr_004d13c8[];
extern u8 r5_dataptr_004d13e8[];
extern u8 r5_dataptr_004d1408[];
extern u8 r5_dataptr_004d1428[];
extern u8 r5_dataptr_004d1448[];
extern u8 r5_dataptr_004d1468[];
extern u8 r5_dataptr_004d1488[];
extern u8 r5_dataptr_004d14a8[];
extern u8 r5_dataptr_004d14c8[];
extern u8 r5_dataptr_004d14e8[];
extern u8 r5_dataptr_004d1508[];
extern u8 r5_dataptr_004d1528[];
extern u8 r5_dataptr_004d1548[];
extern u8 r5_dataptr_004d1568[];
extern u8 r5_dataptr_004d1588[];
extern u8 r5_dataptr_004d15a8[];
extern u8 r5_dataptr_004d15c8[];
extern u8 r5_dataptr_004d15e8[];
extern u8 r5_dataptr_004d1618[];
extern u8 r5_dataptr_004d1768[];
extern u8 r5_dataptr_004d1e30[];
extern u8 r5_dataptr_004d1e58[];
extern u8 r5_dataptr_004d1e80[];
extern u8 r5_strptr_004db7cc[];
extern u8 r5_strptr_004db7d4[];
extern u8 r5_strptr_004db7d8[];
extern u8 r5_strptr_004db7dc[];
extern u8 r5_strptr_004db7c4[];
extern u8 r5_strptr_004db7f8[];
extern u8 r5_strptr_004db7d0[];
extern u8 r5_strptr_004db7ec[];
extern u8 r5_strptr_004db7e0[];
extern u8 r5_strptr_004db7e8[];
extern u8 r5_strptr_004db810[];
extern u8 r5_strptr_004dba60[];
extern u8 r5_sym_00000000[];
extern u8 r5_str_004aee48[];
extern u8 r5_str_004aef60[];
extern u8 r5_str_004aee68[];
extern u8 r5_str_004aecf8[];
extern u8 r5_str_004aed04[];
extern u8 r5_str_004aed1c[];
extern u8 r5_str_004aed10[];
extern u8 r5_str_004aecec[];
extern u8 r5_str_004aef98[];
extern u8 r5_str_004afd04[];
extern u8 r5_str_004aece4[];
extern u8 r5_str_004aee30[];
extern u8 r5_str_004aef68[];
extern u8 r5_str_004aecd4[];
extern u8 r5_str_004aef34[];
extern u8 r5_str_004af0b8[];
extern u8 r5_str_004afa78[];
extern u8 r5_str_004afaf0[];
extern u8 r5_str_004afc64[];
extern u8 r5_str_004af0b0[];
extern u8 r5_str_004afcf8[];
extern u8 r5_str_004afba0[];
extern u8 r5_str_004afb24[];
extern u8 r5_str_004afaac[];
extern u8 r5_str_004aed2c[];
extern u8 r5_str_004af9a4[];
extern u8 r5_str_004af9cc[];
extern u8 r5_str_004af9d8[];
extern u8 r5_str_004af974[];
extern u8 r5_str_004af1e0[];
extern u8 r5_str_004af25c[];
extern u8 r5_str_004af2d4[];
extern u8 r5_str_004aef78[];
extern u8 r5_str_004aee40[];
extern u8 r5_str_004af1b0[];
extern u8 r5_str_004afa48[];
extern u8 r5_str_004af980[];
extern u8 r5_str_004aeffc[];
extern u8 r5_str_004aed84[];
extern u8 r5_str_004afd14[];
extern u8 r5_str_004afb68[];
extern u8 r5_str_004afaf8[];
extern u8 r5_str_004afa80[];
extern u8 r5_str_004af9f0[];
extern u8 r5_str_004af2b8[];
extern u8 r5_str_004af240[];
extern u8 r5_str_004af1c0[];

void r5_fn_002a0294(u8 *self);
void r5_fn_002a0330(u8 *self);
u32 r5_fn_002a03cc(u8 *self);
u8 * r5_fn_002a0468(u8 *self, u32 extra2);
u32 r5_fn_002a05f8(u8 *value);
u32 r5_fn_002a062c(u8 *value, u8 *other, u32 extra3, u32 extra4);
u32 r5_fn_002a06c4(u8 *value, u8 *other, u32 count, s32 flags);
u32 r5_fn_002a0748(u8 *value, u8 *other, u32 extra3, u32 extra4);
u32 r5_fn_002a0850(u8 *value, u8 *other, u32 extra3, u32 extra4);
void r5_fn_002a08e0(u8 *self, s32 extra, u8 *third);
void r5_fn_002a09b8(u8 *self);
void r5_fn_002a0a54(u8 *self, s32 extra, u8 *third);
void r5_fn_002a0b5c(u8 *self, s32 extra, u8 *third);
void r5_getter_002a0c64(u8 *self, u8 *other, u32 extra3, u32 extra4);
u32 r5_fn_002a11e0(u8 *value, u8 *other, u8 *third, u32 extra4);
void r5_fn_002a13c4(u8 *self, s32 extra, u8 *third);
u32 r5_fn_002a153c(u8 *value, u8 *other, u8 *third, u32 extra4);
void r5_fn_002a175c(u8 *self, s32 extra, u8 *third);
u32 r5_fn_002a18d4(u8 *value, u8 *other, u32 extra3, u32 extra4);
u8 * r5_fn_002a1944(u8 *self, u32 extra2);
void r5_getter_002a2a4c(u8 *value);
u8 * r5_getter_002a2cbc(u8 *self, s8 extra, u8 *third, s32 flags, u32 kind);
u8 * r5_fn_002a2d68(u8 *self, u32 extra2);
void r5_getter_002a31cc(s8 value, u8 *other, u8 *count, u8 *fourth);
u32 r5_getter_002a3464(u32 value, u8 *other, u8 *third);
void r5_fn_002a4088(u8 *self, s32 extra, u8 *third);
u8 * r5_getter_002a4168(u8 *self, u8 *other, u8 *third);
void r5_fn_002a4d20(u8 *self, s32 extra, u8 *third);
void r5_fn_002a4e00(s32 value, s32 extra);
void r5_fn_002a4f10(void);
u32 r5_fn_002a4f38(u8 *value, u32 extra2);
void r5_fn_002a4f88(u8 *value, u8 *extra);
void r5_fn_002a4fd0(u8 *value, u32 extra, u32 count, u32 flags);
void r5_fn_002a5028(u8 *value, u8 *extra);
void r5_fn_002a5070(u32 value, u8 *extra);
void r5_fn_002a50b8(u8 *value, u8 *extra);
void r5_fn_002a5100(u8 *value, u32 extra, u32 count, u32 flags);
void r5_fn_002a5158(u8 *value, u8 *extra);
void r5_fn_002a51a0(u8 *value, u32 extra, u32 count, u32 flags);
void r5_fn_002a51f8(u8 *value, u8 *extra);
void r5_fn_002a5240(u8 *value, u32 extra);
void r5_fn_002a5288(u8 *value, u8 *extra);
void r5_fn_002a52d0(u8 *value, u32 extra);
void r5_fn_002a5318(u8 *value, u8 *extra);
void r5_fn_002a5360(u8 *value, u16 extra);
void r5_fn_002a53a8(u8 *value, u8 *extra);
void r5_fn_002a53f0(u8 *value, s16 extra);
void r5_fn_002a5438(u8 *value, u32 extra);
void r5_fn_002a5480(u8 *value, u8 extra);
void r5_fn_002a54c8(u8 *value, u32 extra);
void r5_fn_002a5510(u8 *value, s8 extra);
void r5_fn_002a5558(u8 *value, u32 extra);
void r5_fn_002a55a0(u8 *value, u8 extra);
u32 r5_fn_002a55e8(u8 *value, u8 *extra, s32 count, u32 extra4);
void r5_vtable_init_002a561c(u8 *self);
void r5_vtable_init_002a56b4(u8 *self);
void r5_vtable_init_002a5744(u8 *self);
void r5_getter_002a57d4(u8 *value);
void r5_vtable_init_002a58e4(u8 *self, u32 extra2);
void r5_vtable_init_002a5960(u8 *self, u32 extra2);
void r5_fn_002a59dc(u8 *value, u8 *extra);
u32 r5_getter_002a5ac8(s32 value, u32 extra);
void r5_fn_002a5b68(u8 *value, u8 *other);
u32 r5_getter_002a5bec(u8 *value, u8 *other, u32 extra3, u32 extra4);
void r5_fn_002a5d34(u8 *value, u32 extra2);
void r5_vtable_init_002a5d84(u8 *value);
void r5_vtable_init_002a62c0(u8 *value);
void r5_getter_002a6b6c(u8 *value, u32 extra, u32 extra3, u32 extra4);
void r5_fn_002a6cf4(u8 *value, u8 *other);
void r5_getter_002a6dc8(u8 *value, u8 *extra, u32 extra3, u32 extra4);
void r5_vtable_init_002a70b4(u8 *value, u32 extra, u32 extra3, u32 extra4);
s32 r5_getter_002a7548(u8 *self);
void r5_getter_002a75b4(u8 *value, u32 extra2, u32 extra3, u32 extra4);
u32 r5_fn_002a7604(u8 *value, u32 extra, u32 extra3, u32 extra4, u32 extra5, u32 extra6, u32 extra7, u32 extra8);
u32 r5_fn_002a7654(u32 value, u32 extra2, u32 extra3);
u8 * r5_getter_002a767c(u8 *self, u8 extra);
void r5_getter_002a7738(u8 *value, u32 extra2, u32 extra3, u32 extra4);
u32 r5_fn_002a7760(u8 *value, s8 extra, u32 extra3, u32 extra4, u32 extra5, u32 extra6, u32 extra7, u32 extra8);
u32 r5_fn_002a77b0(u8 *value, u8 extra, u32 extra3, u32 extra4, u32 extra5, u32 extra6, u32 extra7, u32 extra8);
u32 r5_fn_002a7800(u8 *value, s16 extra, u32 extra3, u32 extra4, u32 extra5, u32 extra6, u32 extra7, u32 extra8);
u32 r5_fn_002a7850(u8 *value, u16 extra, u32 extra3, u32 extra4, u32 extra5, u32 extra6, u32 extra7, u32 extra8);
u32 r5_fn_002a78a0(u8 *value, u32 extra, u32 extra3, u32 extra4, u32 extra5, u32 extra6, u32 extra7, u32 extra8);
u32 r5_fn_002a78f0(u8 *value, u32 extra, u32 extra3, u32 extra4, u32 extra5, u32 extra6, u32 extra7, u32 extra8);
u32 r5_fn_002a7940(u8 *value, u32 extra2, u32 extra3, u32 extra4, u32 extra5, u32 extra6, u32 extra7, u32 extra8);
u32 r5_fn_002a798c(u8 *value, u32 extra2, u32 extra3, u32 extra4, u32 extra5, u32 extra6, u32 extra7, u32 extra8);
u32 r5_fn_002a79d8(u8 *value, u32 extra, u32 count, u32 flags);
u32 r5_fn_002a7a34(u8 *value, u32 extra, u32 count, u32 flags);
u32 r5_fn_002a7a8c(u8 *value, u8 *extra);
void r5_fn_002a7b18(s32 value, s32 extra);
void r5_fn_002a7b68(void);
u8 r5_fn_002a7be0(u8 *value, u8 *other, u32 extra3);
void r5_fn_002a7c8c(u8 *value, u8 *extra);
void r5_fn_002a7ccc(u8 *value, u8 *extra);
u32 r5_getter_002a7d2c(u8 *value, u32 extra, u8 *count);
void r5_getter_002a7da4(u32 value, u8 *extra, u8 *third);
void r5_fn_002a7fe0(s32 value, s32 extra);
void r5_fn_002a8030(void);
u8 r5_fn_002a80a8(u8 *value, u8 *other, u32 extra3);
void r5_fn_002a8154(u8 *value, u8 *extra);
void r5_fn_002a8194(u8 *value, u8 *extra);
u32 r5_getter_002a81f4(u8 *value, u32 extra, u8 *count);
void r5_getter_002a826c(u32 value, u8 *extra, u8 *third);
void r5_fn_002a84a8(s32 value, s32 extra);
void r5_fn_002a84f8(void);
u8 r5_fn_002a8570(u8 *value, u8 *other, u32 extra3);
void r5_fn_002a867c(u8 *value, u8 *extra);
u32 r5_getter_002a86bc(u8 *value, u32 extra, u8 *count);
void r5_getter_002a8738(u32 value, u8 *extra, u8 *third);
u8 r5_getter_002a896c(s32 value, u8 *other, u32 extra3, u32 extra4);
u8 * r5_getter_002a8af8(u8 *value, u8 *other, u32 extra3, u32 extra4);
void r5_getter_002a8d84(s32 value, u8 *extra, u32 extra3, u32 extra4);
void r5_getter_002a8e40(u8 *value, u32 extra_word, u32 extra3, u32 extra4);
void r5_getter_002a95f0(u8 *value);
void r5_getter_002a9678(u8 *value);
void r5_fn_002a9700(u8 *value, s32 extra, u8 *third);
void r5_fn_002a97a0(u8 *self);
void r5_fn_002a9860(s32 value);
u32 r5_fn_002a98bc(u8 *value, u8 *other, s32 count, u8 *fourth);
void r5_fn_002a993c(u8 *value, s32 extra, u8 *third, u8 *fourth);
void r5_fn_002a99c4(u8 *self);
void r5_fn_002a9a3c(s32 value);
void r5_fn_002a9a98(u8 *self);
u32 r5_getter_002aa224(u32 value, u8 *extra);
void r5_getter_002aa250(u8 *value);
void r5_getter_002aa288(u8 *value);
u32 r5_fn_002aa2d4(u8 *value, u8 *extra);
u32 r5_fn_002aa328(u8 *value, u32 extra);
u32 r5_fn_002aa358(u8 *value, u8 *extra);
u32 r5_fn_002aa3b0(u8 *value);
void r5_fn_002aa3e0(u8 *self, u32 extra);
void r5_getter_002aa4b4(u8 *value, u8 *extra, u32 extra3, u32 extra4, u32 extra5, u32 extra6, u32 extra7, u32 extra8);
void r5_fn_002aa4e4(u32 value, u8 *extra);
void r5_fn_002aa5f0(u8 *value, u32 extra2);
void r5_fn_002aa678(s32 value, u32 extra, u8 *count);
u8 * r5_vtable_init_002aa700(u8 *self, u8 *extra);
void r5_vtable_init_002aa7d4(u8 *self);
void r5_vtable_init_002aa874(u8 *self);
void r5_vtable_init_002aa904(u8 *self);
void r5_vtable_init_002aa994(u8 *self);
void r5_vtable_init_002aaa28(u8 *self);
void r5_vtable_init_002aaaac(u8 *self);
void r5_vtable_init_002aab30(u8 *self, u8 *other, u8 *count, u32 flags, u8 *kind, u32 index);
void r5_vtable_init_002aabf0(u8 *self, u8 *other, u8 *count, u32 flags, u8 *kind, u32 index);
u8 * r5_fn_002aacb0(u8 *self, u32 extra);
u8 * r5_vtable_init_002aae04(u8 *self, u8 *extra, u8 *third, u32 extra4);
void r5_fn_002ab50c(s32 value, s32 extra);
void r5_fn_002ab55c(void);
u8 r5_fn_002ab588(u8 *value, u8 *other, u32 extra3);
void r5_fn_002ab634(u8 *value, u8 *extra);
void r5_fn_002ab674(u8 *value, u8 *extra);
u32 r5_fn_002ab6b4(u8 *value, u8 *other);
u32 r5_fn_002ab720(u8 *value, u8 *other, u32 extra3, u32 extra4);
void r5_vtable_init_002ab838(u8 *self, u8 *extra, u32 count, u32 extra4);
void r5_fn_002ab890(u8 *value, u32 extra, u32 count);
void r5_fn_002ab900(u8 *value, u32 extra, u32 count);
void r5_vtable_init_002ab970(u8 *self, u8 *extra, u32 count, u32 extra4);
void r5_vtable_init_002abbb8(u8 *self, u16 extra);
void r5_vtable_init_002abbf8(u8 *self, u16 extra);
void r5_vtable_init_002abc38(u8 *self, u8 *extra);
void r5_vtable_init_002abc7c(u8 *self, u8 *extra);
s32 r5_getter_002abcc0(u8 *value, u8 *extra);
float r5_ret_002abd70(u8 *value);
void r5_getter_002abd80(u8 *value);
s32 r5_fn_002abdc4(u8 *self, u32 extra);
void r5_fn_002abe14(u8 *self, u32 extra, u8 *count, u32 flags);
void r5_fn_002abed0(s32 value, s32 extra);
void r5_fn_002abf20(void);
void r5_fn_002ac0a8(u8 *value, u8 *extra);
void r5_fn_002ac0e8(u32 value, u32 extra, s32 count, u8 *fourth);
void r5_getter_002ac178(u8 *value, u8 *other);
void r5_fn_002ac1cc(u8 *value, u16 extra);
void r5_fn_002ac22c(u8 *value, u16 extra);
u32 r5_fn_002ac28c(u8 *value, u32 extra, u8 *third);
u32 r5_getter_002ac300(u8 *value, u8 *extra);
void r5_fn_002ac344(u8 *value);
void r5_fn_002ac398(u8 *value);
void r5_vtable_init_002ac43c(u8 *self);
void r5_fn_002ac488(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002ac508(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002ac588(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002ac60c(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002ac6cc(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002ac788(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002ac824(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002ac8a8(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002ac92c(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002ac9ac(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002aca30(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002acab0(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_002acb34(u8 *value, u8 *other);
void r5_fn_002acb7c(u8 *value, u8 *other);
void r5_getter_002acbc4(u8 *value, u8 *other);
void r5_getter_002acc0c(u8 *value, u8 *other);
void r5_getter_002acc64(u8 *value, u8 *other);
void r5_getter_002accbc(u8 *value, u8 *other);
void r5_getter_002acd10(u8 *value, u8 *other);
void r5_fn_002acd64(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002acde4(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002ace64(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002acee4(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002acf64(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002acfe4(u8 *value, u8 *other);
u32 r5_getter_002ad1d8(u8 *value, u8 *extra, u32 extra3, u32 extra4);
u32 r5_fn_002ad274(u8 *value, u8 *other);
void r5_vtable_init_002ad33c(u8 *self, u8 extra);
void r5_vtable_init_002ad37c(u8 *self, u8 extra);
void r5_vtable_init_002ad3bc(u8 *self, u8 *extra);
void r5_vtable_init_002ad400(u8 *self, u8 *extra);
s32 r5_getter_002ad444(u8 *value, u8 *extra);
float r5_ret_002ad4f4(u8 *value);
void r5_getter_002ad504(u8 *value);
s32 r5_fn_002ad548(u8 *self, u32 extra);
void r5_fn_002ad598(u8 *self, u32 extra, u8 *count, u32 flags);
void r5_fn_002ad654(s32 value, s32 extra);
void r5_fn_002ad6a4(void);
u8 r5_fn_002ad73c(u8 *value, u8 *other);
void r5_fn_002ad82c(u8 *value, u8 *extra);
void r5_fn_002ad86c(u32 value, u32 extra, s32 count, u8 *fourth);
void r5_getter_002ad8fc(u8 *value, u8 *other);
void r5_fn_002ad950(u8 *value, u8 extra);
void r5_fn_002ad9b0(u8 *value, u8 extra);
u32 r5_fn_002ada10(u8 *value, u32 extra, u8 *third);
u32 r5_getter_002ada84(u8 *value, u8 *extra);
void r5_fn_002adac8(u8 *value);
void r5_fn_002adb1c(u8 *value);
void r5_vtable_init_002adbc0(u8 *self);
void r5_fn_002adc0c(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002adc8c(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002add0c(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002add90(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002ade50(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002adf0c(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002adfd0(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002ae054(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002ae0d8(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002ae158(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002ae1dc(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002ae25c(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_002ae2e0(u8 *value, u8 *other);
void r5_fn_002ae328(u8 *value, u8 *other);
void r5_getter_002ae370(u8 *value, u8 *other);
void r5_getter_002ae3b8(u8 *value, u8 *other);
void r5_getter_002ae410(u8 *value, u8 *other);
void r5_getter_002ae468(u8 *value, u8 *other);
void r5_getter_002ae4bc(u8 *value, u8 *other);
void r5_fn_002ae510(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002ae590(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002ae610(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002ae690(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002ae710(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002ae790(u8 *value, u8 *other);
u32 r5_getter_002ae984(u8 *value, u8 *extra, u32 extra3, u32 extra4);
u32 r5_fn_002aea20(u8 *value, u8 *other);
void r5_vtable_init_002aeae8(u8 *self, u32 extra2);
void r5_vtable_init_002aeb1c(u8 *self, u32 extra2);
s32 r5_fn_002aeb50(u8 *value);
s32 r5_fn_002aebcc(u32 extra1);
void r5_fn_002aec0c(s32 value, s32 extra);
void r5_fn_002aec5c(void);
void r5_fn_002aed80(u8 *value, u8 *extra);
void r5_fn_002aedc0(u8 *value, u8 *extra);
void r5_fn_002aeeb0(u8 *value, u32 extra);
void r5_fn_002aef10(u8 *value, u32 extra);
void r5_fn_002aef70(u8 *self);
void r5_vtable_init_002aefe8(u8 *self);
void r5_fn_002af168(u8 *self, u32 extra2);
u8 * r5_getter_002af258(u8 *self, u32 extra);
u8 * r5_getter_002af330(u8 *self, u32 extra);
void r5_fn_002af420(u8 *self, u32 extra2);
void r5_vtable_init_002af4fc(u8 *self, u32 extra, u32 count, u32 flags);
void r5_vtable_init_002af560(u8 *self, u32 extra, u32 count, u32 flags);
u32 r5_fn_002af620(u8 *value);
u64 r5_fn_002af690(u8 *value);
u32 r5_fn_002af70c(u8 *value);
u64 r5_fn_002af774(u8 *value);
u32 r5_getter_002af7f0(u32 value, u8 *extra, u32 extra3, u32 extra4);
u8 * r5_fn_002af8ac(u8 *self, u8 *extra);
u32 r5_getter_002af98c(u32 value, u32 extra, u8 *third);
u32 r5_getter_002afd1c(u8 *value, u32 extra, u32 count);
void r5_fn_002afd94(s32 value, s32 extra);
void r5_fn_002afde4(void);
void r5_fn_002afdf8(s32 value, u8 *other);
u8 r5_fn_002afe04(s32 value, u8 *other);
u32 r5_fn_002afe48(u8 *value, u8 *other);
void r5_fn_002affc0(u8 *value, u8 *extra);

/* callees */
u32 callee_00257828(u8 * a0); /* 0x00257828 */
u32 callee_00257930(u8 * a0); /* 0x00257930 */
u32 callee_002579ec(u8 * a0); /* 0x002579ec */
u32 callee_00257a08(s32 a0); /* 0x00257a08 */
u32 callee_00257a78(u8 * a0, u8 * a1); /* 0x00257a78 */
u32 callee_00257ab8(u8 * a0, u8 * a1); /* 0x00257ab8 */
u32 callee_00257ad8(u8 * a0, s32 a1); /* 0x00257ad8 */
u32 callee_00257b5c(u8 * a0); /* 0x00257b5c */
u32 callee_00257b7c(u32 a0, u32 a1); /* 0x00257b7c */
u32 callee_00257c20(u32 a0, u32 a1); /* 0x00257c20 */
u32 callee_00259438(u32 a0); /* 0x00259438 */
u32 callee_00264cd4(void); /* 0x00264cd4 */
u32 callee_00265520(u32 a0); /* 0x00265520 */
u32 callee_00265638(u8 * a0); /* 0x00265638 */
u32 callee_00265654(u8 * a0, u32 a1); /* 0x00265654 */
u32 callee_002656e4(u8 * a0); /* 0x002656e4 */
u32 callee_0026572c(u8 * a0, u8 * a1); /* 0x0026572c */
u32 callee_00265798(u8 * a0, s32 a1); /* 0x00265798 */
u32 callee_00265b3c(u8 * a0, u8 * a1); /* 0x00265b3c */
u32 callee_00265d3c(u8 * a0); /* 0x00265d3c */
u32 callee_00265d68(u8 * a0); /* 0x00265d68 */
u8 * callee_0026623c(u8 * a0, u8 * a1); /* 0x0026623c */
u32 callee_0026640c(u32 a0, s32 a1); /* 0x0026640c */
u32 callee_00266ca8(void); /* 0x00266ca8 */
u32 callee_00268410(u32 a0, u32 a1); /* 0x00268410 */
u32 callee_002692d4(u32 a0, u32 a1); /* 0x002692d4 */
u8 * callee_0026b4d8(u8 * a0, u32 a1, u8 * a2); /* 0x0026b4d8 */
u32 callee_0026cd40(s32 a0, u8 a1); /* 0x0026cd40 */
u32 callee_0026d07c(u8 * a0); /* 0x0026d07c */
u32 callee_0026d71c(u8 * a0); /* 0x0026d71c */
u32 callee_0026d7ec(u8 * a0, u32 a1); /* 0x0026d7ec */
u32 callee_0026db00(u8 * a0, u32 a1); /* 0x0026db00 */
u32 callee_0026dc1c(u32 a0); /* 0x0026dc1c */
u32 callee_002727ec(u8 * a0, s32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7); /* 0x002727ec */
u32 callee_00272aa0(u32 a0, u32 a1, u32 a2); /* 0x00272aa0 */
u32 callee_00272acc(u8 * a0); /* 0x00272acc */
u32 callee_00272f20(u8 * a0, s32 a1); /* 0x00272f20 */
u32 callee_002740b0(u8 * a0); /* 0x002740b0 */
s32 callee_002741d4(s32 a0, s32 a1); /* 0x002741d4 */
u32 callee_002742d8(u8 * a0, s32 a1); /* 0x002742d8 */
u32 callee_00277db0(s32 a0); /* 0x00277db0 */
u32 callee_00278c30(u32 a0, u32 a1); /* 0x00278c30 */
u32 callee_00278e50(u32 a0, u8 * a1); /* 0x00278e50 */
u32 callee_0027a914(u8 * a0, u32 a1); /* 0x0027a914 */
u32 callee_00281b1c(u32 a0, u32 a1); /* 0x00281b1c */
u32 callee_00284c04(void); /* 0x00284c04 */
u32 callee_0028e114(u8 * a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5); /* 0x0028e114 */
u32 callee_002910d0(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x002910d0 */
u32 callee_002911b8(u32 a0, u32 a1); /* 0x002911b8 */
u32 callee_00293a6c(u32 a0, u8 a1); /* 0x00293a6c */
u32 callee_00294a70(u32 a0); /* 0x00294a70 */
u32 callee_0029a820(u8 * a0); /* 0x0029a820 */
s32 callee_0029a8e8(u8 * a0, s32 a1); /* 0x0029a8e8 */
u32 callee_0029d91c(u8 * a0, u32 a1); /* 0x0029d91c */
u32 callee_0029d988(u8 * a0, u32 a1); /* 0x0029d988 */
u32 callee_0029d9c8(u8 * a0, u32 a1); /* 0x0029d9c8 */
u32 callee_0029da28(u8 * a0, u8 * a1); /* 0x0029da28 */
u32 callee_0029dad8(u8 * a0, u8 * a1); /* 0x0029dad8 */
u32 callee_0029db3c(u8 * a0, s32 a1); /* 0x0029db3c */
u32 callee_0029db84(u8 * a0, u8 * a1); /* 0x0029db84 */
u32 callee_0029dbe4(u8 * a0, u32 a1); /* 0x0029dbe4 */
u32 callee_0029dc2c(u8 * a0, u8 * a1); /* 0x0029dc2c */
u32 callee_0029dc8c(u8 * a0, u32 a1, u32 a2, s32 a3); /* 0x0029dc8c */
u32 callee_0029dcf8(u8 * a0, u8 * a1); /* 0x0029dcf8 */
u32 callee_0029dd7c(u8 * a0, u32 a1, u32 a2, u32 a3); /* 0x0029dd7c */
u32 callee_0029dde8(u8 * a0, u8 * a1); /* 0x0029dde8 */
u32 callee_0029de6c(u32 a0, u32 a1); /* 0x0029de6c */
u32 callee_0029de74(u32 a0, u8 * a1); /* 0x0029de74 */
u32 callee_0029deac(u32 a0, u8 * a1); /* 0x0029deac */
u32 callee_0029dee4(u8 * a0, u8 * a1); /* 0x0029dee4 */
u32 callee_0029df40(u8 * a0, u8 * a1); /* 0x0029df40 */
u32 callee_0029e5f0(u32 a0, u8 * a1); /* 0x0029e5f0 */
u32 callee_002a03cc(u8 * a0); /* 0x002a03cc */
u8 * callee_002a0468(u8 * a0); /* 0x002a0468 */
u32 callee_002a05f8(u32 a0); /* 0x002a05f8 */
u32 callee_002a0748(u32 a0, u8 * a1); /* 0x002a0748 */
u32 callee_002a0850(u32 a0, u8 * a1); /* 0x002a0850 */
u32 callee_002a0c64(u8 * a0, u8 * a1); /* 0x002a0c64 */
u32 callee_002a11e0(u32 a0, u8 * a1, u8 * a2); /* 0x002a11e0 */
u32 callee_002a153c(u32 a0, u8 * a1, u8 * a2); /* 0x002a153c */
u32 callee_002a1e90(u32 a0, u32 a1); /* 0x002a1e90 */
u32 callee_002a2178(u32 a0, u8 * a1); /* 0x002a2178 */
u8 * callee_002a2cbc(u8 * a0, s8 a1, u8 * a2, s32 a3, u32 a4); /* 0x002a2cbc */
u32 callee_002a2e38(s8 a0, s32 a1, u8 * a2, u8 * a3); /* 0x002a2e38 */
u32 callee_002a31cc(s8 a0, u8 * a1, s32 a2, u8 * a3); /* 0x002a31cc */
u32 callee_002a32cc(s32 a0, u8 * a1, u32 a2); /* 0x002a32cc */
u32 callee_002a3464(u32 a0, u8 * a1, u8 * a2); /* 0x002a3464 */
u8 * callee_002a4168(u8 * a0, u8 * a1, u8 * a2); /* 0x002a4168 */
u32 callee_002a4e00(s32 a0, s32 a1); /* 0x002a4e00 */
u32 callee_002a4f38(s32 a0); /* 0x002a4f38 */
u32 callee_002a55e8(u32 a0, s32 a1, s32 a2); /* 0x002a55e8 */
u32 callee_002a57d4(s32 a0); /* 0x002a57d4 */
u32 callee_002a5ac8(s32 a0, u32 a1); /* 0x002a5ac8 */
u32 callee_002a5b68(u32 a0, u8 * a1); /* 0x002a5b68 */
u32 callee_002a5bec(s32 a0, u8 * a1); /* 0x002a5bec */
u32 callee_002a5d84(s32 a0); /* 0x002a5d84 */
u32 callee_002a62c0(s32 a0); /* 0x002a62c0 */
u32 callee_002a6b6c(s32 a0, u32 a1); /* 0x002a6b6c */
u32 callee_002a7540(u32 a0); /* 0x002a7540 */
u32 callee_002a75dc(u8 * a0); /* 0x002a75dc */
u32 callee_002a7710(u32 a0, u32 a1); /* 0x002a7710 */
u32 callee_002a77b0(u32 a0, u8 a1); /* 0x002a77b0 */
u32 callee_002a7850(u32 a0, u16 a1); /* 0x002a7850 */
u32 callee_002a78f0(u32 a0, u32 a1); /* 0x002a78f0 */
u32 callee_002a7a8c(u32 a0, u32 a1); /* 0x002a7a8c */
u32 callee_002a7ad4(u32 a0, u32 a1); /* 0x002a7ad4 */
u32 callee_002a7b18(s32 a0, s32 a1); /* 0x002a7b18 */
u8 callee_002a7be0(u32 a0, u8 * a1); /* 0x002a7be0 */
u32 callee_002a7f9c(u32 a0, u32 a1); /* 0x002a7f9c */
u32 callee_002a7fe0(s32 a0, s32 a1); /* 0x002a7fe0 */
u8 callee_002a80a8(u32 a0, u8 * a1); /* 0x002a80a8 */
u32 callee_002a8464(u32 a0, u32 a1); /* 0x002a8464 */
u32 callee_002a84a8(s32 a0, s32 a1); /* 0x002a84a8 */
u8 callee_002a8570(u32 a0, u8 * a1); /* 0x002a8570 */
u32 callee_002a8e40(s32 a0, u32 a1_word); /* 0x002a8e40 */
u32 callee_002a97a0(u8 * a0); /* 0x002a97a0 */
u32 callee_002aa224(u32 a0, s32 a1); /* 0x002aa224 */
u32 callee_002aa358(u32 a0, s32 a1); /* 0x002aa358 */
u32 callee_002aa4e4(u32 a0, s32 a1); /* 0x002aa4e4 */
u32 callee_002aa904(u8 * a0); /* 0x002aa904 */
u8 * callee_002aacb0(u8 * a0, u32 a1); /* 0x002aacb0 */
u32 callee_002ab4b0(u32 a0, u32 a1); /* 0x002ab4b0 */
u32 callee_002ab50c(s32 a0, s32 a1); /* 0x002ab50c */
u8 callee_002ab588(u32 a0, u8 * a1); /* 0x002ab588 */
u32 callee_002ab838(u8 * a0, u32 a1, u32 a2); /* 0x002ab838 */
u32 callee_002abbf8(u8 * a0, u16 a1); /* 0x002abbf8 */
u32 callee_002abd04(s32 a0, u16 a1); /* 0x002abd04 */
u32 callee_002abed0(s32 a0, s32 a1); /* 0x002abed0 */
u8 callee_002abfb8(u32 a0, u8 * a1); /* 0x002abfb8 */
u32 callee_002ac068(u32 a0, u32 a1); /* 0x002ac068 */
u32 callee_002ac22c(u32 a0, u16 a1); /* 0x002ac22c */
u32 callee_002ad2f8(u32 a0, u32 a1); /* 0x002ad2f8 */
u32 callee_002ad37c(u8 * a0, u8 a1); /* 0x002ad37c */
u32 callee_002ad488(s32 a0, u8 a1); /* 0x002ad488 */
u32 callee_002ad654(s32 a0, s32 a1); /* 0x002ad654 */
u8 callee_002ad73c(u32 a0, u8 * a1); /* 0x002ad73c */
u32 callee_002ad7ec(u32 a0, u32 a1); /* 0x002ad7ec */
u32 callee_002ad9b0(u32 a0, u8 a1); /* 0x002ad9b0 */
u32 callee_002aeaa4(void); /* 0x002aeaa4 */
u32 callee_002aeb1c(u8 * a0, u32 a1); /* 0x002aeb1c */
s32 callee_002aeb50(s32 a0); /* 0x002aeb50 */
s32 callee_002aebcc(u32 a0); /* 0x002aebcc */
u32 callee_002aec0c(s32 a0, s32 a1); /* 0x002aec0c */
u8 callee_002aecd4(u32 a0, u8 * a1); /* 0x002aecd4 */
u32 callee_002aed80(u32 a0, u32 a1); /* 0x002aed80 */
u32 callee_002aef10(u32 a0, u32 a1); /* 0x002aef10 */
u8 * callee_002af330(u8 * a0, u32 a1); /* 0x002af330 */
u32 callee_002af560(u8 * a0, u32 a1, u32 a2, u32 a3); /* 0x002af560 */
u32 callee_002af5d4(u8 * a0); /* 0x002af5d4 */
u32 callee_002afd48(void); /* 0x002afd48 */
u32 callee_002afd94(s32 a0, s32 a1); /* 0x002afd94 */
u8 callee_002afeb4(u32 a0, u8 * a1); /* 0x002afeb4 */
u32 callee_002b1454(void); /* 0x002b1454 */
u32 callee_002b1e50(void); /* 0x002b1e50 */
u8 * callee_002b2ad0(u8 * a0); /* 0x002b2ad0 */
u32 callee_002b30ec(s32 a0, u8 * a1); /* 0x002b30ec */
u32 callee_0031aa48(u8 * a0, u8 * a1); /* 0x0031aa48 */
u8 callee_0031ab50(u8 * a0, u32 a1); /* 0x0031ab50 */
u32 callee_00325e88(u32 a0, u8 * a1, s32 a2); /* 0x00325e88 */
u32 callee_003304b0(s32 a0); /* 0x003304b0 */
u32 callee_003304e0(u32 a0); /* 0x003304e0 */
u32 callee_0033057c(u32 a0); /* 0x0033057c */
u32 callee_00331254(s32 a0, u32 a1, u32 a2); /* 0x00331254 */
s32 callee_00331f60(u8 * a0); /* 0x00331f60 */
s32 callee_00332170(u8 * a0, u8 * a1, s32 a2); /* 0x00332170 */
u32 callee_00333640(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7); /* 0x00333640 */
u32 callee_0033367c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5); /* 0x0033367c */
u32 callee_00356edc(u32 a0); /* 0x00356edc */
u32 callee_00358078(u8 * a0, s32 a1); /* 0x00358078 */
u32 callee_00358094(u8 * a0); /* 0x00358094 */
s32 callee_0035b100(s32 a0); /* 0x0035b100 */
u8 * callee_0035b444(u8 * a0, s32 a1); /* 0x0035b444 */
s32 callee_0035c804(u8 * a0, s32 a1); /* 0x0035c804 */
u32 callee_0035e344(s32 a0); /* 0x0035e344 */
u32 callee_00360654(s32 a0); /* 0x00360654 */
float callee_00363720(float a0, float a1); /* 0x00363720 */
u32 callee_0036cf28(u32 a0); /* 0x0036cf28 */
u32 callee_0036d328(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x0036d328 */
u32 callee_0036dce0(u32 a0); /* 0x0036dce0 */
u32 callee_00373bfc(u32 a0); /* 0x00373bfc */
u8 * callee_00375a88(u8 * a0, u8 * a1, u32 a2); /* 0x00375a88 */
u8 * callee_003779ac(u8 * a0, u32 a1); /* 0x003779ac */
u8 * callee_00377a50(u8 * a0, u32 a1); /* 0x00377a50 */
u8 * callee_00377b6c(u8 * a0, u8 * a1); /* 0x00377b6c */
s32 callee_003789e4(s32 a0, s32 a1); /* 0x003789e4 */
u32 callee_0038142c(s32 a0, u32 a1); /* 0x0038142c */
u8 * callee_003815e0(u8 * a0, u8 * a1); /* 0x003815e0 */
u32 callee_00381eb8(u8 * a0, s32 a1, u32 a2); /* 0x00381eb8 */
u32 callee_003824ec(u8 * a0, u32 a1); /* 0x003824ec */
u8 * callee_00382598(u8 * a0, u32 a1, s8 a2); /* 0x00382598 */
u32 callee_00382e98(u32 a0, u32 a1, u32 a2); /* 0x00382e98 */
u32 callee_00382fb0(u32 a0, u32 a1, u32 a2); /* 0x00382fb0 */
u32 callee_00384f44(u8 * a0, u8 * a1, u32 a2, u32 a3); /* 0x00384f44 */
u32 callee_00384ff8(u8 * a0); /* 0x00384ff8 */
u8 * callee_00385054(u8 * a0, u8 * a1); /* 0x00385054 */
u32 callee_0038603c(u8 * a0, u8 * a1, u32 a2); /* 0x0038603c */
u32 callee_0038996c(u8 * a0, u8 * a1, u32 a2, u32 a3); /* 0x0038996c */
u32 callee_003e2098(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x003e2098 */
u8 * callee_003ead1c(u8 * a0, u8 * a1, u32 a2); /* 0x003ead1c */
s32 callee_003f9224(u8 * a0, s8 a1, u32 a2); /* 0x003f9224 */
u32 callee_003fcad4(u8 * a0, s32 a1, s32 a2, u32 a3); /* 0x003fcad4 */
u32 callee_00426dcc(s32 a0, s32 a1, u32 a2); /* 0x00426dcc */
u32 callee_00426e10(u32 a0, s32 a1); /* 0x00426e10 */
s32 callee_00427010(s32 a0, u8 * a1); /* 0x00427010 */
u32 callee_0042bbf8(u8 * a0, u8 * a1, u32 a2); /* 0x0042bbf8 */
u32 callee_0042cad0(u8 * a0, s32 a1, u32 a2); /* 0x0042cad0 */
u32 callee_0042cf28(u8 * a0, s32 a1, u32 a2, u32 a3); /* 0x0042cf28 */
s32 callee_0042d1e0(s32 a0, s32 a1, s32 a2); /* 0x0042d1e0 */
u32 callee_0042d2f4(u8 * a0, u8 a1); /* 0x0042d2f4 */
u32 callee_0042d304(u8 * a0, u8 a1); /* 0x0042d304 */
u32 callee_0042d314(u8 * a0, u8 a1); /* 0x0042d314 */
u32 callee_0042d31c(u8 * a0, s16 a1); /* 0x0042d31c */
u32 callee_0042d32c(u8 * a0, u32 a1); /* 0x0042d32c */
u32 callee_0042d354(u32 a0); /* 0x0042d354 */
s32 callee_0042d5c4(s32 a0, u8 * a1); /* 0x0042d5c4 */
s32 callee_0042d6c8(s32 a0, u8 * a1); /* 0x0042d6c8 */
s32 callee_0042dd6c(s32 a0, u8 * a1); /* 0x0042dd6c */
s32 callee_0042de0c(s32 a0, u8 * a1); /* 0x0042de0c */
s32 callee_0042df14(s32 a0, u8 * a1); /* 0x0042df14 */
u32 callee_0042e95c(u32 a0, s32 a1); /* 0x0042e95c */
u32 callee_0042ea04(u32 a0, s32 a1); /* 0x0042ea04 */
u8 * callee_0042f360(u8 * a0, u32 a1); /* 0x0042f360 */
s32 callee_0042f5fc(s32 a0, s32 a1, u8 * a2); /* 0x0042f5fc */
s32 callee_0042f8d4(s32 a0, u8 * a1); /* 0x0042f8d4 */
s32 callee_0042fc44(s32 a0, s32 a1, u8 * a2); /* 0x0042fc44 */
u32 callee_00430248(u32 a0, u32 a1); /* 0x00430248 */
s32 callee_00430770(s32 a0, u8 * a1); /* 0x00430770 */
s32 callee_00430904(u32 a0, u32 a1); /* 0x00430904 */
s32 callee_00430c58(s32 a0, s32 a1, u8 * a2); /* 0x00430c58 */
s32 callee_00430fe8(s32 a0, u8 * a1); /* 0x00430fe8 */
u32 callee_00431220(u8 * a0); /* 0x00431220 */
u64 callee_00431350(s32 a0, u8 * a1); /* 0x00431350 */
u32 callee_0043148c(u8 * a0, u8 * a1, u32 a2); /* 0x0043148c */
u32 callee_004316c8(u8 * a0, u8 * a1, u8 * a2); /* 0x004316c8 */
u32 callee_00431c80(s32 a0, u8 * a1, u32 a2); /* 0x00431c80 */
u32 callee_004326e8(u8 * a0, s32 a1, s32 a2, u32 a3); /* 0x004326e8 */

#endif /* R5_2A_H */
