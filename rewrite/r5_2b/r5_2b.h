#ifndef R5_2B_H
#define R5_2B_H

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

typedef struct R5Obj_002b0090_extra {
    u8 pad_18[0x18];
    s32 field_18;
    s32 field_1c;
    u8 pad_24[0x4];
    s32 field_24;
} R5Obj_002b0090_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b0090_extra, field_18) == 0x18, "R5Obj_002b0090_extra field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b0090_extra, field_1c) == 0x1c, "R5Obj_002b0090_extra field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b0090_extra, field_24) == 0x24, "R5Obj_002b0090_extra field_24");
#endif

typedef struct R5Obj_002b0090_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b0090_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b0090_self, field_00) == 0x0, "R5Obj_002b0090_self field_00");
#endif

typedef struct R5Obj_002b0168_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b0168_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b0168_third, field_00) == 0x0, "R5Obj_002b0168_third field_00");
#endif

typedef struct R5Obj_002b03b4_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b03b4_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b03b4_fourth, field_00) == 0x0, "R5Obj_002b03b4_fourth field_00");
#endif

typedef struct R5Obj_002b04c0_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b04c0_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b04c0_fourth, field_00) == 0x0, "R5Obj_002b04c0_fourth field_00");
#endif

typedef struct R5Obj_002b05b4_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b05b4_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b05b4_fourth, field_00) == 0x0, "R5Obj_002b05b4_fourth field_00");
#endif

typedef struct R5Obj_002b0698_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_24[0x20];
    u32 field_24;
} R5Obj_002b0698_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b0698_self, field_00) == 0x0, "R5Obj_002b0698_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b0698_self, field_24) == 0x24, "R5Obj_002b0698_self field_24");
#endif

typedef struct R5Obj_002b0724_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_24[0x20];
    u32 field_24;
} R5Obj_002b0724_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b0724_self, field_00) == 0x0, "R5Obj_002b0724_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b0724_self, field_24) == 0x24, "R5Obj_002b0724_self field_24");
#endif

typedef struct R5Obj_002b07a0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_24[0x20];
    u32 field_24;
} R5Obj_002b07a0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b07a0_self, field_00) == 0x0, "R5Obj_002b07a0_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b07a0_self, field_24) == 0x24, "R5Obj_002b07a0_self field_24");
#endif

typedef struct R5Obj_002b081c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_24[0x20];
    u32 field_24;
} R5Obj_002b081c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b081c_self, field_00) == 0x0, "R5Obj_002b081c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b081c_self, field_24) == 0x24, "R5Obj_002b081c_self field_24");
#endif

typedef struct R5Obj_002b09fc_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_24[0x20];
    u32 field_24;
} R5Obj_002b09fc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b09fc_self, field_00) == 0x0, "R5Obj_002b09fc_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b09fc_self, field_24) == 0x24, "R5Obj_002b09fc_self field_24");
#endif

typedef struct R5Obj_002b0a88_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b0a88_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b0a88_self, field_00) == 0x0, "R5Obj_002b0a88_self field_00");
#endif

typedef struct R5Obj_002b0ab8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b0ab8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b0ab8_self, field_00) == 0x0, "R5Obj_002b0ab8_self field_00");
#endif

typedef struct R5Obj_002b0ae8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b0ae8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b0ae8_self, field_00) == 0x0, "R5Obj_002b0ae8_self field_00");
#endif

typedef struct R5Obj_002b0b18_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b0b18_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b0b18_self, field_00) == 0x0, "R5Obj_002b0b18_self field_00");
#endif

typedef struct R5Obj_002b0c40_other {
    s32 field_00;
} R5Obj_002b0c40_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b0c40_other, field_00) == 0x0, "R5Obj_002b0c40_other field_00");
#endif

typedef struct R5Obj_002b0cec_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b0cec_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b0cec_other, field_00) == 0x0, "R5Obj_002b0cec_other field_00");
#endif

typedef struct R5Obj_002b0e18_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b0e18_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b0e18_other, field_00) == 0x0, "R5Obj_002b0e18_other field_00");
#endif

typedef struct R5Obj_002b0e9c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b0e9c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b0e9c_self, field_00) == 0x0, "R5Obj_002b0e9c_self field_00");
#endif

typedef struct R5Obj_002b100c_value {
    u8 pad_1c[0x1c];
    void * field_1c;
    void * field_20;
} R5Obj_002b100c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b100c_value, field_1c) == 0x1c, "R5Obj_002b100c_value field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b100c_value, field_20) == 0x20, "R5Obj_002b100c_value field_20");
#endif

typedef struct R5Obj_002b1084_self {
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
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u32 field_2c;
    u32 field_30;
    u32 field_34;
    u8 field_38;
} R5Obj_002b1084_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1084_self, field_00) == 0x0, "R5Obj_002b1084_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1084_self, field_0c) == 0xc, "R5Obj_002b1084_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1084_self, field_10) == 0x10, "R5Obj_002b1084_self field_10");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1084_self, field_14) == 0x14, "R5Obj_002b1084_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1084_self, field_18) == 0x18, "R5Obj_002b1084_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1084_self, field_1c) == 0x1c, "R5Obj_002b1084_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1084_self, field_20) == 0x20, "R5Obj_002b1084_self field_20");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1084_self, field_24) == 0x24, "R5Obj_002b1084_self field_24");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1084_self, field_28) == 0x28, "R5Obj_002b1084_self field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1084_self, field_2c) == 0x2c, "R5Obj_002b1084_self field_2c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1084_self, field_30) == 0x30, "R5Obj_002b1084_self field_30");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1084_self, field_34) == 0x34, "R5Obj_002b1084_self field_34");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1084_self, field_38) == 0x38, "R5Obj_002b1084_self field_38");
#endif

typedef struct R5Obj_002b1174_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_1c[0x18];
    u32 field_1c;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u32 field_2c;
} R5Obj_002b1174_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1174_self, field_00) == 0x0, "R5Obj_002b1174_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1174_self, field_1c) == 0x1c, "R5Obj_002b1174_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1174_self, field_20) == 0x20, "R5Obj_002b1174_self field_20");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1174_self, field_24) == 0x24, "R5Obj_002b1174_self field_24");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1174_self, field_28) == 0x28, "R5Obj_002b1174_self field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1174_self, field_2c) == 0x2c, "R5Obj_002b1174_self field_2c");
#endif

typedef struct R5Obj_002b1264_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_1c[0x18];
    u32 field_1c;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u32 field_2c;
} R5Obj_002b1264_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1264_self, field_00) == 0x0, "R5Obj_002b1264_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1264_self, field_1c) == 0x1c, "R5Obj_002b1264_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1264_self, field_20) == 0x20, "R5Obj_002b1264_self field_20");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1264_self, field_24) == 0x24, "R5Obj_002b1264_self field_24");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1264_self, field_28) == 0x28, "R5Obj_002b1264_self field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1264_self, field_2c) == 0x2c, "R5Obj_002b1264_self field_2c");
#endif

typedef struct R5Obj_002b1354_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_1c[0x18];
    u32 field_1c;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u32 field_2c;
} R5Obj_002b1354_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1354_self, field_00) == 0x0, "R5Obj_002b1354_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1354_self, field_1c) == 0x1c, "R5Obj_002b1354_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1354_self, field_20) == 0x20, "R5Obj_002b1354_self field_20");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1354_self, field_24) == 0x24, "R5Obj_002b1354_self field_24");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1354_self, field_28) == 0x28, "R5Obj_002b1354_self field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1354_self, field_2c) == 0x2c, "R5Obj_002b1354_self field_2c");
#endif

typedef struct R5Obj_002b1498_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_1c[0x18];
    u32 field_1c;
} R5Obj_002b1498_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1498_self, field_00) == 0x0, "R5Obj_002b1498_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1498_self, field_1c) == 0x1c, "R5Obj_002b1498_self field_1c");
#endif

typedef struct R5Obj_002b14cc_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_1c[0x18];
    u32 field_1c;
} R5Obj_002b14cc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b14cc_self, field_00) == 0x0, "R5Obj_002b14cc_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b14cc_self, field_1c) == 0x1c, "R5Obj_002b14cc_self field_1c");
#endif

typedef struct R5Obj_002b17e4_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b17e4_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b17e4_fourth, field_00) == 0x0, "R5Obj_002b17e4_fourth field_00");
#endif

typedef struct R5Obj_002b1ae0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b1ae0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1ae0_self, field_00) == 0x0, "R5Obj_002b1ae0_self field_00");
#endif

typedef struct R5Obj_002b1e94_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_24[0x20];
    u32 field_24;
} R5Obj_002b1e94_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1e94_self, field_00) == 0x0, "R5Obj_002b1e94_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1e94_self, field_24) == 0x24, "R5Obj_002b1e94_self field_24");
#endif

typedef struct R5Obj_002b1ec8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_24[0x20];
    u32 field_24;
} R5Obj_002b1ec8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1ec8_self, field_00) == 0x0, "R5Obj_002b1ec8_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b1ec8_self, field_24) == 0x24, "R5Obj_002b1ec8_self field_24");
#endif

typedef struct R5Obj_002b2044_other {
    s32 field_00;
} R5Obj_002b2044_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b2044_other, field_00) == 0x0, "R5Obj_002b2044_other field_00");
#endif

typedef struct R5Obj_002b2044_self {
    s32 field_00;
} R5Obj_002b2044_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b2044_self, field_00) == 0x0, "R5Obj_002b2044_self field_00");
#endif

typedef struct R5Obj_002b2414_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b2414_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b2414_fourth, field_00) == 0x0, "R5Obj_002b2414_fourth field_00");
#endif

typedef struct R5Obj_002b2518_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b2518_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b2518_self, field_00) == 0x0, "R5Obj_002b2518_self field_00");
#endif

typedef struct R5Obj_002b29b0_self {
    s32 field_00;
} R5Obj_002b29b0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b29b0_self, field_00) == 0x0, "R5Obj_002b29b0_self field_00");
#endif

typedef struct R5Obj_002b2a50_self {
    u32 field_00;
} R5Obj_002b2a50_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b2a50_self, field_00) == 0x0, "R5Obj_002b2a50_self field_00");
#endif

typedef struct R5Obj_002b2ad0_self {
    s32 field_00;
} R5Obj_002b2ad0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b2ad0_self, field_00) == 0x0, "R5Obj_002b2ad0_self field_00");
#endif

typedef struct R5Obj_002b2e80_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b2e80_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b2e80_third, field_00) == 0x0, "R5Obj_002b2e80_third field_00");
#endif

typedef struct R5Obj_002b2f7c_extra {
    u8 pad_0c[0xc];
    s32 field_0c;
} R5Obj_002b2f7c_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b2f7c_extra, field_0c) == 0xc, "R5Obj_002b2f7c_extra field_0c");
#endif

typedef struct R5Obj_002b3004_extra {
    u8 pad_0c[0xc];
    s32 field_0c;
} R5Obj_002b3004_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b3004_extra, field_0c) == 0xc, "R5Obj_002b3004_extra field_0c");
#endif

typedef struct R5Obj_002b3054_extra {
    u8 pad_0c[0xc];
    s32 field_0c;
} R5Obj_002b3054_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b3054_extra, field_0c) == 0xc, "R5Obj_002b3054_extra field_0c");
#endif

typedef struct R5Obj_002b30a4_value {
    u8 pad_0c[0xc];
    s32 field_0c;
} R5Obj_002b30a4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b30a4_value, field_0c) == 0xc, "R5Obj_002b30a4_value field_0c");
#endif

typedef struct R5Obj_002b30ec_other {
    s32 field_00;
} R5Obj_002b30ec_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b30ec_other, field_00) == 0x0, "R5Obj_002b30ec_other field_00");
#endif

typedef struct R5Obj_002b30ec_value {
    u8 pad_18[0x18];
    s32 field_18;
    s32 field_1c;
} R5Obj_002b30ec_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b30ec_value, field_18) == 0x18, "R5Obj_002b30ec_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b30ec_value, field_1c) == 0x1c, "R5Obj_002b30ec_value field_1c");
#endif

typedef struct R5Obj_002b3260_value {
    u8 pad_14[0x14];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_14;
} R5Obj_002b3260_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b3260_value, field_14) == 0x14, "R5Obj_002b3260_value field_14");
#endif

typedef struct R5Obj_002b33cc_value {
    u8 pad_10[0x10];
    s8 field_10;
    u8 pad_14[0x3];
    s32 field_14;
    s32 field_18;
} R5Obj_002b33cc_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b33cc_value, field_10) == 0x10, "R5Obj_002b33cc_value field_10");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b33cc_value, field_14) == 0x14, "R5Obj_002b33cc_value field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b33cc_value, field_18) == 0x18, "R5Obj_002b33cc_value field_18");
#endif

typedef struct R5Obj_002b3924_value {
    u8 pad_1480[0x1480];
    u32 field_1480;
} R5Obj_002b3924_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b3924_value, field_1480) == 0x1480, "R5Obj_002b3924_value field_1480");
#endif

typedef struct R5Obj_002b3988_extra {
    u8 pad_1480[0x1480];
    s32 field_1480;
} R5Obj_002b3988_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b3988_extra, field_1480) == 0x1480, "R5Obj_002b3988_extra field_1480");
#endif

typedef struct R5Obj_002b3988_value {
    u8 pad_1480[0x1480];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_1480;
} R5Obj_002b3988_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b3988_value, field_1480) == 0x1480, "R5Obj_002b3988_value field_1480");
#endif

typedef struct R5Obj_002b3d88_value {
    u8 pad_1480[0x1480];
    u32 field_1480;
} R5Obj_002b3d88_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b3d88_value, field_1480) == 0x1480, "R5Obj_002b3d88_value field_1480");
#endif

typedef struct R5Obj_002b3dec_value {
    u8 pad_1480[0x1480];
    u32 field_1480;
} R5Obj_002b3dec_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b3dec_value, field_1480) == 0x1480, "R5Obj_002b3dec_value field_1480");
#endif

typedef struct R5Obj_002b3e50_value {
    u8 pad_1480[0x1480];
    u32 field_1480;
} R5Obj_002b3e50_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b3e50_value, field_1480) == 0x1480, "R5Obj_002b3e50_value field_1480");
#endif

typedef struct R5Obj_002b3ec4_value {
    u8 pad_1480[0x1480];
    s32 field_1480;
} R5Obj_002b3ec4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b3ec4_value, field_1480) == 0x1480, "R5Obj_002b3ec4_value field_1480");
#endif

typedef struct R5Obj_002b3f5c_value {
    u8 pad_1480[0x1480];
    s32 field_1480;
} R5Obj_002b3f5c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b3f5c_value, field_1480) == 0x1480, "R5Obj_002b3f5c_value field_1480");
#endif

typedef struct R5Obj_002b3ff4_value {
    u8 pad_1480[0x1480];
    s32 field_1480;
} R5Obj_002b3ff4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b3ff4_value, field_1480) == 0x1480, "R5Obj_002b3ff4_value field_1480");
#endif

typedef struct R5Obj_002b4104_fourth {
    u32 field_00;
} R5Obj_002b4104_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4104_fourth, field_00) == 0x0, "R5Obj_002b4104_fourth field_00");
#endif

typedef struct R5Obj_002b4104_value {
    u8 pad_1480[0x1480];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_1480;
} R5Obj_002b4104_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4104_value, field_1480) == 0x1480, "R5Obj_002b4104_value field_1480");
#endif

typedef struct R5Obj_002b436c_value {
    u8 pad_04[0x4];
    void * field_04;
} R5Obj_002b436c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b436c_value, field_04) == 0x4, "R5Obj_002b436c_value field_04");
#endif

typedef struct R5Obj_002b43cc_value {
    u8 pad_04[0x4];
    void * field_04;
} R5Obj_002b43cc_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b43cc_value, field_04) == 0x4, "R5Obj_002b43cc_value field_04");
#endif

typedef struct R5Obj_002b4430_value {
    u8 pad_04[0x4];
    void * field_04;
    s32 field_08;
    union {
        u8 m_u8;
        s8 m_s8;
    } field_0c;
} R5Obj_002b4430_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4430_value, field_04) == 0x4, "R5Obj_002b4430_value field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4430_value, field_08) == 0x8, "R5Obj_002b4430_value field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4430_value, field_0c) == 0xc, "R5Obj_002b4430_value field_0c");
#endif

typedef struct R5Obj_002b459c_self {
    s32 field_00;
    s32 field_04;
    s32 field_08;
} R5Obj_002b459c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b459c_self, field_00) == 0x0, "R5Obj_002b459c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b459c_self, field_04) == 0x4, "R5Obj_002b459c_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b459c_self, field_08) == 0x8, "R5Obj_002b459c_self field_08");
#endif

typedef struct R5Obj_002b45f0_self {
    s32 field_00;
    s32 field_04;
    s32 field_08;
} R5Obj_002b45f0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b45f0_self, field_00) == 0x0, "R5Obj_002b45f0_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b45f0_self, field_04) == 0x4, "R5Obj_002b45f0_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b45f0_self, field_08) == 0x8, "R5Obj_002b45f0_self field_08");
#endif

typedef struct R5Obj_002b4644_self {
    s32 field_00;
} R5Obj_002b4644_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4644_self, field_00) == 0x0, "R5Obj_002b4644_self field_00");
#endif

typedef struct R5Obj_002b46c0_other {
    u32 field_00;
} R5Obj_002b46c0_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b46c0_other, field_00) == 0x0, "R5Obj_002b46c0_other field_00");
#endif

typedef struct R5Obj_002b47c0_other {
    s32 field_00;
} R5Obj_002b47c0_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b47c0_other, field_00) == 0x0, "R5Obj_002b47c0_other field_00");
#endif

typedef struct R5Obj_002b47e0_other {
    s32 field_00;
} R5Obj_002b47e0_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b47e0_other, field_00) == 0x0, "R5Obj_002b47e0_other field_00");
#endif

typedef struct R5Obj_002b47f8_other {
    s32 field_00;
} R5Obj_002b47f8_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b47f8_other, field_00) == 0x0, "R5Obj_002b47f8_other field_00");
#endif

typedef struct R5Obj_002b48dc_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b48dc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b48dc_self, field_00) == 0x0, "R5Obj_002b48dc_self field_00");
#endif

typedef struct R5Obj_002b4930_self {
    s32 field_00;
} R5Obj_002b4930_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4930_self, field_00) == 0x0, "R5Obj_002b4930_self field_00");
#endif

typedef struct R5Obj_002b497c_other {
    s32 field_00;
} R5Obj_002b497c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b497c_other, field_00) == 0x0, "R5Obj_002b497c_other field_00");
#endif

typedef struct R5Obj_002b4990_self {
    s32 field_00;
} R5Obj_002b4990_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4990_self, field_00) == 0x0, "R5Obj_002b4990_self field_00");
#endif

typedef struct R5Obj_002b4990_third {
    u32 field_00;
} R5Obj_002b4990_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4990_third, field_00) == 0x0, "R5Obj_002b4990_third field_00");
#endif

typedef struct R5Obj_002b4a04_self {
    s32 field_00;
} R5Obj_002b4a04_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4a04_self, field_00) == 0x0, "R5Obj_002b4a04_self field_00");
#endif

typedef struct R5Obj_002b4a04_third {
    u32 field_00;
    u32 field_04;
    u32 field_08;
} R5Obj_002b4a04_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4a04_third, field_00) == 0x0, "R5Obj_002b4a04_third field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4a04_third, field_04) == 0x4, "R5Obj_002b4a04_third field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4a04_third, field_08) == 0x8, "R5Obj_002b4a04_third field_08");
#endif

typedef struct R5Obj_002b4a28_self {
    s32 field_00;
} R5Obj_002b4a28_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4a28_self, field_00) == 0x0, "R5Obj_002b4a28_self field_00");
#endif

typedef struct R5Obj_002b4a28_third {
    u32 field_00;
    u32 field_04;
    u32 field_08;
} R5Obj_002b4a28_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4a28_third, field_00) == 0x0, "R5Obj_002b4a28_third field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4a28_third, field_04) == 0x4, "R5Obj_002b4a28_third field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4a28_third, field_08) == 0x8, "R5Obj_002b4a28_third field_08");
#endif

typedef struct R5Obj_002b4aa0_self {
    s32 field_00;
} R5Obj_002b4aa0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4aa0_self, field_00) == 0x0, "R5Obj_002b4aa0_self field_00");
#endif

typedef struct R5Obj_002b4b80_self {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
} R5Obj_002b4b80_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4b80_self, field_00) == 0x0, "R5Obj_002b4b80_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4b80_self, field_04) == 0x4, "R5Obj_002b4b80_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4b80_self, field_08) == 0x8, "R5Obj_002b4b80_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4b80_self, field_0c) == 0xc, "R5Obj_002b4b80_self field_0c");
#endif

typedef struct R5Obj_002b4bdc_other {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
} R5Obj_002b4bdc_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4bdc_other, field_00) == 0x0, "R5Obj_002b4bdc_other field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4bdc_other, field_04) == 0x4, "R5Obj_002b4bdc_other field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4bdc_other, field_08) == 0x8, "R5Obj_002b4bdc_other field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4bdc_other, field_0c) == 0xc, "R5Obj_002b4bdc_other field_0c");
#endif

typedef struct R5Obj_002b4c44_other {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b4c44_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4c44_other, field_00) == 0x0, "R5Obj_002b4c44_other field_00");
#endif

typedef struct R5Obj_002b4c44_self {
    u32 field_00;
} R5Obj_002b4c44_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4c44_self, field_00) == 0x0, "R5Obj_002b4c44_self field_00");
#endif

typedef struct R5Obj_002b4c44_seventh {
    u32 field_00;
} R5Obj_002b4c44_seventh;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4c44_seventh, field_00) == 0x0, "R5Obj_002b4c44_seventh field_00");
#endif

typedef struct R5Obj_002b4c44_sixth {
    u32 field_00;
} R5Obj_002b4c44_sixth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4c44_sixth, field_00) == 0x0, "R5Obj_002b4c44_sixth field_00");
#endif

typedef struct R5Obj_002b4dfc_fifth {
    u32 field_00;
} R5Obj_002b4dfc_fifth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4dfc_fifth, field_00) == 0x0, "R5Obj_002b4dfc_fifth field_00");
#endif

typedef struct R5Obj_002b4dfc_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b4dfc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4dfc_self, field_00) == 0x0, "R5Obj_002b4dfc_self field_00");
#endif

typedef struct R5Obj_002b4dfc_sixth {
    u32 field_00;
} R5Obj_002b4dfc_sixth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4dfc_sixth, field_00) == 0x0, "R5Obj_002b4dfc_sixth field_00");
#endif

typedef struct R5Obj_002b4fd8_fifth {
    u32 field_00;
} R5Obj_002b4fd8_fifth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4fd8_fifth, field_00) == 0x0, "R5Obj_002b4fd8_fifth field_00");
#endif

typedef struct R5Obj_002b4fd8_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b4fd8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4fd8_self, field_00) == 0x0, "R5Obj_002b4fd8_self field_00");
#endif

typedef struct R5Obj_002b4fd8_seventh {
    u32 field_00;
} R5Obj_002b4fd8_seventh;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4fd8_seventh, field_00) == 0x0, "R5Obj_002b4fd8_seventh field_00");
#endif

typedef struct R5Obj_002b4fd8_sixth {
    u32 field_00;
} R5Obj_002b4fd8_sixth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4fd8_sixth, field_00) == 0x0, "R5Obj_002b4fd8_sixth field_00");
#endif

typedef struct R5Obj_002b51d8_extra {
    u8 pad_a8[0xa8];
    s32 field_a8;
    u8 pad_b8[0xc];
    u32 field_b8;
    u8 pad_c8[0xc];
    u32 field_c8;
} R5Obj_002b51d8_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b51d8_extra, field_a8) == 0xa8, "R5Obj_002b51d8_extra field_a8");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b51d8_extra, field_b8) == 0xb8, "R5Obj_002b51d8_extra field_b8");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b51d8_extra, field_c8) == 0xc8, "R5Obj_002b51d8_extra field_c8");
#endif

typedef struct R5Obj_002b51d8_value {
    u8 pad_04[0x4];
    u32 field_04;
    u32 field_08;
    u8 field_0c;
    u8 field_0d;
    u8 pad_1c[0xe];
    void * field_1c;
    u32 field_20;
} R5Obj_002b51d8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b51d8_value, field_04) == 0x4, "R5Obj_002b51d8_value field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b51d8_value, field_08) == 0x8, "R5Obj_002b51d8_value field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b51d8_value, field_0c) == 0xc, "R5Obj_002b51d8_value field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b51d8_value, field_0d) == 0xd, "R5Obj_002b51d8_value field_0d");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b51d8_value, field_1c) == 0x1c, "R5Obj_002b51d8_value field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b51d8_value, field_20) == 0x20, "R5Obj_002b51d8_value field_20");
#endif

typedef struct R5Obj_002b5284_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_10[0xc];
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u32 field_20;
} R5Obj_002b5284_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5284_self, field_00) == 0x0, "R5Obj_002b5284_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5284_self, field_10) == 0x10, "R5Obj_002b5284_self field_10");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5284_self, field_14) == 0x14, "R5Obj_002b5284_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5284_self, field_18) == 0x18, "R5Obj_002b5284_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5284_self, field_1c) == 0x1c, "R5Obj_002b5284_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5284_self, field_20) == 0x20, "R5Obj_002b5284_self field_20");
#endif

typedef struct R5Obj_002b52c8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_10[0xc];
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u32 field_20;
} R5Obj_002b52c8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b52c8_self, field_00) == 0x0, "R5Obj_002b52c8_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b52c8_self, field_10) == 0x10, "R5Obj_002b52c8_self field_10");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b52c8_self, field_14) == 0x14, "R5Obj_002b52c8_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b52c8_self, field_18) == 0x18, "R5Obj_002b52c8_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b52c8_self, field_1c) == 0x1c, "R5Obj_002b52c8_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b52c8_self, field_20) == 0x20, "R5Obj_002b52c8_self field_20");
#endif

typedef struct R5Obj_002b53b4_value {
    u8 pad_04[0x4];
    u32 field_04;
    u32 field_08;
    union {
        u8 m_u8;
        s8 m_s8;
    } field_0c;
    u8 field_0d;
} R5Obj_002b53b4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b53b4_value, field_04) == 0x4, "R5Obj_002b53b4_value field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b53b4_value, field_08) == 0x8, "R5Obj_002b53b4_value field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b53b4_value, field_0c) == 0xc, "R5Obj_002b53b4_value field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b53b4_value, field_0d) == 0xd, "R5Obj_002b53b4_value field_0d");
#endif

typedef struct R5Obj_002b5448_value {
    u8 pad_04[0x4];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_04;
    u32 field_08;
} R5Obj_002b5448_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5448_value, field_04) == 0x4, "R5Obj_002b5448_value field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5448_value, field_08) == 0x8, "R5Obj_002b5448_value field_08");
#endif

typedef struct R5Obj_002b5504_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b5504_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5504_self, field_00) == 0x0, "R5Obj_002b5504_self field_00");
#endif

typedef struct R5Obj_002b5688_self {
    u32 field_00;
    u32 field_04;
} R5Obj_002b5688_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5688_self, field_00) == 0x0, "R5Obj_002b5688_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5688_self, field_04) == 0x4, "R5Obj_002b5688_self field_04");
#endif

typedef struct R5Obj_002b5bf4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u32 field_04;
    u32 field_08;
} R5Obj_002b5bf4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5bf4_self, field_00) == 0x0, "R5Obj_002b5bf4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5bf4_self, field_04) == 0x4, "R5Obj_002b5bf4_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5bf4_self, field_08) == 0x8, "R5Obj_002b5bf4_self field_08");
#endif

typedef struct R5Obj_002b5e50_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b5e50_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5e50_self, field_00) == 0x0, "R5Obj_002b5e50_self field_00");
#endif

typedef struct R5Obj_002b5ed0_fifth {
    u32 field_00;
} R5Obj_002b5ed0_fifth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5ed0_fifth, field_00) == 0x0, "R5Obj_002b5ed0_fifth field_00");
#endif

typedef struct R5Obj_002b5ed0_fourth {
    u32 field_00;
} R5Obj_002b5ed0_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5ed0_fourth, field_00) == 0x0, "R5Obj_002b5ed0_fourth field_00");
#endif

typedef struct R5Obj_002b5ed0_third {
    u8 field_00;
} R5Obj_002b5ed0_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5ed0_third, field_00) == 0x0, "R5Obj_002b5ed0_third field_00");
#endif

typedef struct R5Obj_002b5f60_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u32 field_04;
    u32 field_08;
    u8 pad_18[0xc];
    u32 field_18;
} R5Obj_002b5f60_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5f60_self, field_00) == 0x0, "R5Obj_002b5f60_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5f60_self, field_04) == 0x4, "R5Obj_002b5f60_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5f60_self, field_08) == 0x8, "R5Obj_002b5f60_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5f60_self, field_18) == 0x18, "R5Obj_002b5f60_self field_18");
#endif

typedef struct R5Obj_002b600c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u32 field_04;
    u32 field_08;
    u8 pad_18[0xc];
    u32 field_18;
} R5Obj_002b600c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b600c_self, field_00) == 0x0, "R5Obj_002b600c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b600c_self, field_04) == 0x4, "R5Obj_002b600c_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b600c_self, field_08) == 0x8, "R5Obj_002b600c_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b600c_self, field_18) == 0x18, "R5Obj_002b600c_self field_18");
#endif

typedef struct R5Obj_002b6064_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u32 field_04;
    u32 field_08;
    u8 pad_18[0xc];
    u32 field_18;
} R5Obj_002b6064_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b6064_self, field_00) == 0x0, "R5Obj_002b6064_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b6064_self, field_04) == 0x4, "R5Obj_002b6064_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b6064_self, field_08) == 0x8, "R5Obj_002b6064_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b6064_self, field_18) == 0x18, "R5Obj_002b6064_self field_18");
#endif

typedef struct R5Obj_002b60bc_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u32 field_04;
    u32 field_08;
    u8 pad_18[0xc];
    u32 field_18;
} R5Obj_002b60bc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b60bc_self, field_00) == 0x0, "R5Obj_002b60bc_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b60bc_self, field_04) == 0x4, "R5Obj_002b60bc_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b60bc_self, field_08) == 0x8, "R5Obj_002b60bc_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b60bc_self, field_18) == 0x18, "R5Obj_002b60bc_self field_18");
#endif

typedef struct R5Obj_002b643c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_40[0x3c];
    u32 field_40;
    u32 field_44;
    u32 field_48;
    u8 field_4c;
} R5Obj_002b643c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b643c_self, field_00) == 0x0, "R5Obj_002b643c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b643c_self, field_40) == 0x40, "R5Obj_002b643c_self field_40");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b643c_self, field_44) == 0x44, "R5Obj_002b643c_self field_44");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b643c_self, field_48) == 0x48, "R5Obj_002b643c_self field_48");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b643c_self, field_4c) == 0x4c, "R5Obj_002b643c_self field_4c");
#endif

typedef struct R5Obj_002b6484_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_40[0x3c];
    u32 field_40;
    u32 field_44;
    u32 field_48;
    u8 field_4c;
} R5Obj_002b6484_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b6484_self, field_00) == 0x0, "R5Obj_002b6484_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b6484_self, field_40) == 0x40, "R5Obj_002b6484_self field_40");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b6484_self, field_44) == 0x44, "R5Obj_002b6484_self field_44");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b6484_self, field_48) == 0x48, "R5Obj_002b6484_self field_48");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b6484_self, field_4c) == 0x4c, "R5Obj_002b6484_self field_4c");
#endif

typedef struct R5Obj_002b64cc_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b64cc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b64cc_self, field_00) == 0x0, "R5Obj_002b64cc_self field_00");
#endif

typedef struct R5Obj_002b653c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b653c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b653c_self, field_00) == 0x0, "R5Obj_002b653c_self field_00");
#endif

typedef struct R5Obj_002b6868_value {
    u8 pad_40[0x40];
    u32 field_40;
    u8 pad_4c[0x8];
    u8 field_4c;
} R5Obj_002b6868_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b6868_value, field_40) == 0x40, "R5Obj_002b6868_value field_40");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b6868_value, field_4c) == 0x4c, "R5Obj_002b6868_value field_4c");
#endif

typedef struct R5Obj_002b6964_extra {
    u8 pad_08[0x8];
    void * field_08;
} R5Obj_002b6964_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b6964_extra, field_08) == 0x8, "R5Obj_002b6964_extra field_08");
#endif

typedef struct R5Obj_002b69ac_extra {
    u8 pad_08[0x8];
    void * field_08;
} R5Obj_002b69ac_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b69ac_extra, field_08) == 0x8, "R5Obj_002b69ac_extra field_08");
#endif

typedef struct R5Obj_002b69d8_extra {
    u8 pad_08[0x8];
    void * field_08;
} R5Obj_002b69d8_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b69d8_extra, field_08) == 0x8, "R5Obj_002b69d8_extra field_08");
#endif

typedef struct R5Obj_002b6b44_extra {
    u8 pad_14[0x14];
    u32 field_14;
    u32 field_18;
} R5Obj_002b6b44_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b6b44_extra, field_14) == 0x14, "R5Obj_002b6b44_extra field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b6b44_extra, field_18) == 0x18, "R5Obj_002b6b44_extra field_18");
#endif

typedef struct R5Obj_002b6b9c_extra {
    u8 pad_10[0x10];
    union {
        u8 m_u8;
        s8 m_s8;
    } field_10;
} R5Obj_002b6b9c_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b6b9c_extra, field_10) == 0x10, "R5Obj_002b6b9c_extra field_10");
#endif

typedef struct R5Obj_002b6b9c_value {
    u8 pad_44[0x44];
    union {
        s32 m_s32;
        void * m_ptr;
    } field_44;
    union {
        s32 m_s32;
        void * m_ptr;
    } field_48;
} R5Obj_002b6b9c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b6b9c_value, field_44) == 0x44, "R5Obj_002b6b9c_value field_44");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b6b9c_value, field_48) == 0x48, "R5Obj_002b6b9c_value field_48");
#endif

typedef struct R5Obj_002b6c10_extra {
    u8 pad_08[0x8];
    s32 field_08;
} R5Obj_002b6c10_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b6c10_extra, field_08) == 0x8, "R5Obj_002b6c10_extra field_08");
#endif

typedef struct R5Obj_002b6c2c_extra {
    u8 pad_08[0x8];
    void * field_08;
} R5Obj_002b6c2c_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b6c2c_extra, field_08) == 0x8, "R5Obj_002b6c2c_extra field_08");
#endif

typedef struct R5Obj_002b6de0_flags {
    u8 pad_04[0x4];
    s32 field_04;
    u32 field_08;
    u8 pad_10[0x4];
    u32 field_10;
} R5Obj_002b6de0_flags;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b6de0_flags, field_04) == 0x4, "R5Obj_002b6de0_flags field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b6de0_flags, field_08) == 0x8, "R5Obj_002b6de0_flags field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b6de0_flags, field_10) == 0x10, "R5Obj_002b6de0_flags field_10");
#endif

typedef struct R5Obj_002b6f40_flags {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002b6f40_flags;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b6f40_flags, field_04) == 0x4, "R5Obj_002b6f40_flags field_04");
#endif

typedef struct R5Obj_002b70b8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_0c[0x8];
    u32 field_0c;
    u32 field_10;
} R5Obj_002b70b8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b70b8_self, field_00) == 0x0, "R5Obj_002b70b8_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b70b8_self, field_0c) == 0xc, "R5Obj_002b70b8_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b70b8_self, field_10) == 0x10, "R5Obj_002b70b8_self field_10");
#endif

typedef struct R5Obj_002b7110_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b7110_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b7110_self, field_00) == 0x0, "R5Obj_002b7110_self field_00");
#endif

typedef struct R5Obj_002b7250_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_0c[0x8];
    u32 field_0c;
    u32 field_10;
} R5Obj_002b7250_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b7250_self, field_00) == 0x0, "R5Obj_002b7250_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b7250_self, field_0c) == 0xc, "R5Obj_002b7250_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b7250_self, field_10) == 0x10, "R5Obj_002b7250_self field_10");
#endif

typedef struct R5Obj_002b73b0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b73b0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b73b0_self, field_00) == 0x0, "R5Obj_002b73b0_self field_00");
#endif

typedef struct R5Obj_002b7404_self {
    s32 field_00;
} R5Obj_002b7404_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b7404_self, field_00) == 0x0, "R5Obj_002b7404_self field_00");
#endif

typedef struct R5Obj_002b7550_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b7550_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b7550_self, field_00) == 0x0, "R5Obj_002b7550_self field_00");
#endif

typedef struct R5Obj_002b757c_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b757c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b757c_self, field_00) == 0x0, "R5Obj_002b757c_self field_00");
#endif

typedef struct R5Obj_002b75f0_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b75f0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b75f0_self, field_00) == 0x0, "R5Obj_002b75f0_self field_00");
#endif

typedef struct R5Obj_002b761c_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b761c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b761c_self, field_00) == 0x0, "R5Obj_002b761c_self field_00");
#endif

typedef struct R5Obj_002b7678_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b7678_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b7678_self, field_00) == 0x0, "R5Obj_002b7678_self field_00");
#endif

typedef struct R5Obj_002b76a4_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b76a4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b76a4_self, field_00) == 0x0, "R5Obj_002b76a4_self field_00");
#endif

typedef struct R5Obj_002b7788_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b7788_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b7788_self, field_00) == 0x0, "R5Obj_002b7788_self field_00");
#endif

typedef struct R5Obj_002b77b8_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b77b8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b77b8_self, field_00) == 0x0, "R5Obj_002b77b8_self field_00");
#endif

typedef struct R5Obj_002b7ae0_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b7ae0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b7ae0_self, field_00) == 0x0, "R5Obj_002b7ae0_self field_00");
#endif

typedef struct R5Obj_002b7b20_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b7b20_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b7b20_self, field_00) == 0x0, "R5Obj_002b7b20_self field_00");
#endif

typedef struct R5Obj_002b7b60_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b7b60_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b7b60_self, field_00) == 0x0, "R5Obj_002b7b60_self field_00");
#endif

typedef struct R5Obj_002b7cf8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b7cf8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b7cf8_self, field_00) == 0x0, "R5Obj_002b7cf8_self field_00");
#endif

typedef struct R5Obj_002b7e00_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b7e00_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b7e00_self, field_00) == 0x0, "R5Obj_002b7e00_self field_00");
#endif

typedef struct R5Obj_002b7e30_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b7e30_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b7e30_self, field_00) == 0x0, "R5Obj_002b7e30_self field_00");
#endif

typedef struct R5Obj_002b7e60_self {
    u8 field_00;
} R5Obj_002b7e60_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b7e60_self, field_00) == 0x0, "R5Obj_002b7e60_self field_00");
#endif

typedef struct R5Obj_002b7ef8_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b7ef8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b7ef8_self, field_00) == 0x0, "R5Obj_002b7ef8_self field_00");
#endif

typedef struct R5Obj_002b7fd8_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b7fd8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b7fd8_self, field_00) == 0x0, "R5Obj_002b7fd8_self field_00");
#endif

typedef struct R5Obj_002b8034_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b8034_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b8034_self, field_00) == 0x0, "R5Obj_002b8034_self field_00");
#endif

typedef struct R5Obj_002b8138_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b8138_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b8138_self, field_00) == 0x0, "R5Obj_002b8138_self field_00");
#endif

typedef struct R5Obj_002b8430_other {
    u32 field_00;
} R5Obj_002b8430_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b8430_other, field_00) == 0x0, "R5Obj_002b8430_other field_00");
#endif

typedef struct R5Obj_002b8430_third {
    u32 field_00;
} R5Obj_002b8430_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b8430_third, field_00) == 0x0, "R5Obj_002b8430_third field_00");
#endif

typedef struct R5Obj_002b8608_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b8608_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b8608_self, field_00) == 0x0, "R5Obj_002b8608_self field_00");
#endif

typedef struct R5Obj_002b877c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b877c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b877c_self, field_00) == 0x0, "R5Obj_002b877c_self field_00");
#endif

typedef struct R5Obj_002b88b4_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b88b4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b88b4_self, field_00) == 0x0, "R5Obj_002b88b4_self field_00");
#endif

typedef struct R5Obj_002b88f4_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b88f4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b88f4_self, field_00) == 0x0, "R5Obj_002b88f4_self field_00");
#endif

typedef struct R5Obj_002b8958_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b8958_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b8958_self, field_00) == 0x0, "R5Obj_002b8958_self field_00");
#endif

typedef struct R5Obj_002b8990_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b8990_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b8990_self, field_00) == 0x0, "R5Obj_002b8990_self field_00");
#endif

typedef struct R5Obj_002b89d0_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b89d0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b89d0_self, field_00) == 0x0, "R5Obj_002b89d0_self field_00");
#endif

typedef struct R5Obj_002b8a10_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b8a10_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b8a10_self, field_00) == 0x0, "R5Obj_002b8a10_self field_00");
#endif

typedef struct R5Obj_002b8a74_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b8a74_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b8a74_self, field_00) == 0x0, "R5Obj_002b8a74_self field_00");
#endif

typedef struct R5Obj_002b8aa4_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b8aa4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b8aa4_self, field_00) == 0x0, "R5Obj_002b8aa4_self field_00");
#endif

typedef struct R5Obj_002b8ad4_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b8ad4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b8ad4_self, field_00) == 0x0, "R5Obj_002b8ad4_self field_00");
#endif

typedef struct R5Obj_002b8b0c_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b8b0c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b8b0c_self, field_00) == 0x0, "R5Obj_002b8b0c_self field_00");
#endif

typedef struct R5Obj_002b8b44_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b8b44_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b8b44_self, field_00) == 0x0, "R5Obj_002b8b44_self field_00");
#endif

typedef struct R5Obj_002b8b7c_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b8b7c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b8b7c_self, field_00) == 0x0, "R5Obj_002b8b7c_self field_00");
#endif

typedef struct R5Obj_002b8bb4_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b8bb4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b8bb4_self, field_00) == 0x0, "R5Obj_002b8bb4_self field_00");
#endif

typedef struct R5Obj_002b8bec_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b8bec_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b8bec_self, field_00) == 0x0, "R5Obj_002b8bec_self field_00");
#endif

typedef struct R5Obj_002b8c1c_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002b8c1c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b8c1c_self, field_00) == 0x0, "R5Obj_002b8c1c_self field_00");
#endif

typedef struct R5Obj_002b8eb4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_84[0x80];
    u8 field_84;
} R5Obj_002b8eb4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b8eb4_self, field_00) == 0x0, "R5Obj_002b8eb4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b8eb4_self, field_84) == 0x84, "R5Obj_002b8eb4_self field_84");
#endif

typedef struct R5Obj_002b8ef0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_84[0x80];
    u8 field_84;
} R5Obj_002b8ef0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b8ef0_self, field_00) == 0x0, "R5Obj_002b8ef0_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b8ef0_self, field_84) == 0x84, "R5Obj_002b8ef0_self field_84");
#endif

typedef struct R5Obj_002b8f2c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b8f2c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b8f2c_self, field_00) == 0x0, "R5Obj_002b8f2c_self field_00");
#endif

typedef struct R5Obj_002b8f44_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b8f44_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b8f44_self, field_00) == 0x0, "R5Obj_002b8f44_self field_00");
#endif

typedef struct R5Obj_002b8fb8_value {
    u8 pad_04[0x4];
    u32 field_04;
    u8 pad_14[0xc];
    u8 field_14;
} R5Obj_002b8fb8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b8fb8_value, field_04) == 0x4, "R5Obj_002b8fb8_value field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b8fb8_value, field_14) == 0x14, "R5Obj_002b8fb8_value field_14");
#endif

typedef struct R5Obj_002b901c_value {
    u8 pad_04[0x4];
    u32 field_04;
    u8 pad_14[0xc];
    u8 field_14;
} R5Obj_002b901c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b901c_value, field_04) == 0x4, "R5Obj_002b901c_value field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b901c_value, field_14) == 0x14, "R5Obj_002b901c_value field_14");
#endif

typedef struct R5Obj_002b9034_self {
    s32 field_00;
    u8 pad_10[0xc];
    s32 field_10;
} R5Obj_002b9034_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b9034_self, field_00) == 0x0, "R5Obj_002b9034_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b9034_self, field_10) == 0x10, "R5Obj_002b9034_self field_10");
#endif

typedef struct R5Obj_002b9240_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b9240_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b9240_self, field_00) == 0x0, "R5Obj_002b9240_self field_00");
#endif

typedef struct R5Obj_002b9254_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b9254_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b9254_self, field_00) == 0x0, "R5Obj_002b9254_self field_00");
#endif

typedef struct R5Obj_002b92e4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u8 field_14;
    u8 pad_18[0x3];
    u32 field_18;
    u32 field_1c;
} R5Obj_002b92e4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b92e4_self, field_00) == 0x0, "R5Obj_002b92e4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b92e4_self, field_04) == 0x4, "R5Obj_002b92e4_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b92e4_self, field_08) == 0x8, "R5Obj_002b92e4_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b92e4_self, field_0c) == 0xc, "R5Obj_002b92e4_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b92e4_self, field_10) == 0x10, "R5Obj_002b92e4_self field_10");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b92e4_self, field_14) == 0x14, "R5Obj_002b92e4_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b92e4_self, field_18) == 0x18, "R5Obj_002b92e4_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b92e4_self, field_1c) == 0x1c, "R5Obj_002b92e4_self field_1c");
#endif

typedef struct R5Obj_002b9398_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u8 field_14;
    u8 pad_18[0x3];
    u32 field_18;
    u32 field_1c;
} R5Obj_002b9398_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b9398_self, field_00) == 0x0, "R5Obj_002b9398_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b9398_self, field_04) == 0x4, "R5Obj_002b9398_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b9398_self, field_08) == 0x8, "R5Obj_002b9398_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b9398_self, field_0c) == 0xc, "R5Obj_002b9398_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b9398_self, field_10) == 0x10, "R5Obj_002b9398_self field_10");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b9398_self, field_14) == 0x14, "R5Obj_002b9398_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b9398_self, field_18) == 0x18, "R5Obj_002b9398_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b9398_self, field_1c) == 0x1c, "R5Obj_002b9398_self field_1c");
#endif

typedef struct R5Obj_002b95ec_self {
    u32 field_00;
} R5Obj_002b95ec_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b95ec_self, field_00) == 0x0, "R5Obj_002b95ec_self field_00");
#endif

typedef struct R5Obj_002b9ea0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b9ea0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b9ea0_self, field_00) == 0x0, "R5Obj_002b9ea0_self field_00");
#endif

typedef struct R5Obj_002b9eec_self {
    s32 field_00;
} R5Obj_002b9eec_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b9eec_self, field_00) == 0x0, "R5Obj_002b9eec_self field_00");
#endif

typedef struct R5Obj_002baa10_self {
    s32 field_00;
} R5Obj_002baa10_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002baa10_self, field_00) == 0x0, "R5Obj_002baa10_self field_00");
#endif

typedef struct R5Obj_002baa40_extra {
    u8 pad_06[0x6];
    u16 field_06;
} R5Obj_002baa40_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002baa40_extra, field_06) == 0x6, "R5Obj_002baa40_extra field_06");
#endif

typedef struct R5Obj_002baca0_value {
    u8 pad_0c[0xc];
    u32 field_0c;
} R5Obj_002baca0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002baca0_value, field_0c) == 0xc, "R5Obj_002baca0_value field_0c");
#endif

typedef struct R5Obj_002bb24c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u32 field_04;
    u32 field_08;
    u8 pad_154[0x148];
    u32 field_154;
} R5Obj_002bb24c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bb24c_self, field_00) == 0x0, "R5Obj_002bb24c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bb24c_self, field_04) == 0x4, "R5Obj_002bb24c_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bb24c_self, field_08) == 0x8, "R5Obj_002bb24c_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bb24c_self, field_154) == 0x154, "R5Obj_002bb24c_self field_154");
#endif

typedef struct R5Obj_002bb30c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u32 field_04;
    u32 field_08;
    u8 pad_154[0x148];
    u32 field_154;
} R5Obj_002bb30c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bb30c_self, field_00) == 0x0, "R5Obj_002bb30c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bb30c_self, field_04) == 0x4, "R5Obj_002bb30c_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bb30c_self, field_08) == 0x8, "R5Obj_002bb30c_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bb30c_self, field_154) == 0x154, "R5Obj_002bb30c_self field_154");
#endif

typedef struct R5Obj_002bb6d0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002bb6d0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bb6d0_self, field_00) == 0x0, "R5Obj_002bb6d0_self field_00");
#endif

typedef struct R5Obj_002bb704_value {
    u8 pad_04[0x4];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_04;
    u32 field_08;
    s32 field_0c;
} R5Obj_002bb704_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bb704_value, field_04) == 0x4, "R5Obj_002bb704_value field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bb704_value, field_08) == 0x8, "R5Obj_002bb704_value field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bb704_value, field_0c) == 0xc, "R5Obj_002bb704_value field_0c");
#endif

typedef struct R5Obj_002bb770_value {
    u8 pad_04[0x4];
    union {
        s32 m_s32;
        void * m_ptr;
    } field_04;
    union {
        s32 m_s32;
        void * m_ptr;
    } field_08;
    s32 field_0c;
} R5Obj_002bb770_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bb770_value, field_04) == 0x4, "R5Obj_002bb770_value field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bb770_value, field_08) == 0x8, "R5Obj_002bb770_value field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bb770_value, field_0c) == 0xc, "R5Obj_002bb770_value field_0c");
#endif

typedef struct R5Obj_002bb7ec_value {
    u8 pad_04[0x4];
    u32 field_04;
    u32 field_08;
    s32 field_0c;
} R5Obj_002bb7ec_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bb7ec_value, field_04) == 0x4, "R5Obj_002bb7ec_value field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bb7ec_value, field_08) == 0x8, "R5Obj_002bb7ec_value field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bb7ec_value, field_0c) == 0xc, "R5Obj_002bb7ec_value field_0c");
#endif

typedef struct R5Obj_002bb870_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002bb870_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bb870_self, field_00) == 0x0, "R5Obj_002bb870_self field_00");
#endif

typedef struct R5Obj_002bb8a0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002bb8a0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bb8a0_self, field_00) == 0x0, "R5Obj_002bb8a0_self field_00");
#endif

typedef struct R5Obj_002bb8e0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002bb8e0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bb8e0_self, field_00) == 0x0, "R5Obj_002bb8e0_self field_00");
#endif

typedef struct R5Obj_002bba0c_value {
    u8 pad_0c[0xc];
    u32 field_0c;
} R5Obj_002bba0c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bba0c_value, field_0c) == 0xc, "R5Obj_002bba0c_value field_0c");
#endif

typedef struct R5Obj_002bba18_value {
    u8 pad_58[0x58];
    void * field_58;
} R5Obj_002bba18_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bba18_value, field_58) == 0x58, "R5Obj_002bba18_value field_58");
#endif

typedef struct R5Obj_002bba3c_value {
    u8 pad_58[0x58];
    void * field_58;
} R5Obj_002bba3c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bba3c_value, field_58) == 0x58, "R5Obj_002bba3c_value field_58");
#endif

typedef struct R5Obj_002bba60_other {
    s32 field_00;
} R5Obj_002bba60_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bba60_other, field_00) == 0x0, "R5Obj_002bba60_other field_00");
#endif

typedef struct R5Obj_002bbab8_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_002bbab8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bbab8_self, field_00) == 0x0, "R5Obj_002bbab8_self field_00");
#endif

typedef struct R5Obj_002bbb14_self {
    s32 field_00;
    u8 pad_5c[0x58];
    union {
        u8 m_u8;
        s32 m_s32;
    } field_5c;
} R5Obj_002bbb14_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bbb14_self, field_00) == 0x0, "R5Obj_002bbb14_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bbb14_self, field_5c) == 0x5c, "R5Obj_002bbb14_self field_5c");
#endif

typedef struct R5Obj_002bbc48_value {
    u8 pad_0c[0xc];
    u32 field_0c;
    u32 field_10;
} R5Obj_002bbc48_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bbc48_value, field_0c) == 0xc, "R5Obj_002bbc48_value field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bbc48_value, field_10) == 0x10, "R5Obj_002bbc48_value field_10");
#endif

typedef struct R5Obj_002bbc8c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_58[0x54];
    u32 field_58;
    u8 field_5c;
} R5Obj_002bbc8c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bbc8c_self, field_00) == 0x0, "R5Obj_002bbc8c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bbc8c_self, field_58) == 0x58, "R5Obj_002bbc8c_self field_58");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bbc8c_self, field_5c) == 0x5c, "R5Obj_002bbc8c_self field_5c");
#endif

typedef struct R5Obj_002bbd0c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_58[0x54];
    u32 field_58;
    u8 field_5c;
} R5Obj_002bbd0c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bbd0c_self, field_00) == 0x0, "R5Obj_002bbd0c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bbd0c_self, field_58) == 0x58, "R5Obj_002bbd0c_self field_58");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bbd0c_self, field_5c) == 0x5c, "R5Obj_002bbd0c_self field_5c");
#endif

typedef struct R5Obj_002bbd8c_value {
    u8 pad_0c[0xc];
    u32 field_0c;
    u32 field_10;
} R5Obj_002bbd8c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bbd8c_value, field_0c) == 0xc, "R5Obj_002bbd8c_value field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bbd8c_value, field_10) == 0x10, "R5Obj_002bbd8c_value field_10");
#endif

typedef struct R5Obj_002bbdd0_extra {
    u8 pad_10[0x10];
    s32 field_10;
} R5Obj_002bbdd0_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bbdd0_extra, field_10) == 0x10, "R5Obj_002bbdd0_extra field_10");
#endif

typedef struct R5Obj_002bbdd0_value {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002bbdd0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bbdd0_value, field_04) == 0x4, "R5Obj_002bbdd0_value field_04");
#endif

typedef struct R5Obj_002bbe64_value {
    u8 pad_0c[0xc];
    u32 field_0c;
} R5Obj_002bbe64_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bbe64_value, field_0c) == 0xc, "R5Obj_002bbe64_value field_0c");
#endif

typedef struct R5Obj_002bbf0c_value {
    u8 pad_0c[0xc];
    u32 field_0c;
    u32 field_10;
} R5Obj_002bbf0c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bbf0c_value, field_0c) == 0xc, "R5Obj_002bbf0c_value field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bbf0c_value, field_10) == 0x10, "R5Obj_002bbf0c_value field_10");
#endif

typedef struct R5Obj_002bc030_self {
    s32 field_00;
    u8 pad_5c[0x58];
    union {
        u8 m_u8;
        s32 m_s32;
    } field_5c;
} R5Obj_002bc030_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc030_self, field_00) == 0x0, "R5Obj_002bc030_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc030_self, field_5c) == 0x5c, "R5Obj_002bc030_self field_5c");
#endif

typedef struct R5Obj_002bc090_value {
    u8 pad_5c[0x5c];
    s8 field_5c;
    u8 field_5d;
} R5Obj_002bc090_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc090_value, field_5c) == 0x5c, "R5Obj_002bc090_value field_5c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc090_value, field_5d) == 0x5d, "R5Obj_002bc090_value field_5d");
#endif

typedef struct R5Obj_002bc0d8_value {
    u8 pad_5c[0x5c];
    s8 field_5c;
} R5Obj_002bc0d8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc0d8_value, field_5c) == 0x5c, "R5Obj_002bc0d8_value field_5c");
#endif

typedef struct R5Obj_002bc124_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002bc124_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc124_self, field_00) == 0x0, "R5Obj_002bc124_self field_00");
#endif

typedef struct R5Obj_002bc160_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002bc160_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc160_self, field_00) == 0x0, "R5Obj_002bc160_self field_00");
#endif

typedef struct R5Obj_002bc194_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002bc194_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc194_self, field_00) == 0x0, "R5Obj_002bc194_self field_00");
#endif

typedef struct R5Obj_002bc1c8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002bc1c8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc1c8_self, field_00) == 0x0, "R5Obj_002bc1c8_self field_00");
#endif

typedef struct R5Obj_002bc1f8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002bc1f8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc1f8_self, field_00) == 0x0, "R5Obj_002bc1f8_self field_00");
#endif

typedef struct R5Obj_002bc238_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002bc238_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc238_self, field_00) == 0x0, "R5Obj_002bc238_self field_00");
#endif

typedef struct R5Obj_002bc32c_self {
    s32 field_00;
    u8 pad_08[0x4];
    s32 field_08;
    u8 field_0c;
} R5Obj_002bc32c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc32c_self, field_00) == 0x0, "R5Obj_002bc32c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc32c_self, field_08) == 0x8, "R5Obj_002bc32c_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc32c_self, field_0c) == 0xc, "R5Obj_002bc32c_self field_0c");
#endif

typedef struct R5Obj_002bc388_self {
    s32 field_00;
    u8 pad_08[0x4];
    union {
        s32 m_s32;
        void * m_ptr;
    } field_08;
} R5Obj_002bc388_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc388_self, field_00) == 0x0, "R5Obj_002bc388_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc388_self, field_08) == 0x8, "R5Obj_002bc388_self field_08");
#endif

typedef struct R5Obj_002bc3e0_value {
    u8 pad_08[0x8];
    s32 field_08;
    u8 pad_1c[0x10];
    u32 field_1c;
} R5Obj_002bc3e0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc3e0_value, field_08) == 0x8, "R5Obj_002bc3e0_value field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc3e0_value, field_1c) == 0x1c, "R5Obj_002bc3e0_value field_1c");
#endif

typedef struct R5Obj_002bc448_self {
    s32 field_00;
    u8 pad_08[0x4];
    union {
        s32 m_s32;
        void * m_ptr;
    } field_08;
    s32 field_0c;
    u8 pad_5c[0x4c];
    s32 field_5c;
} R5Obj_002bc448_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc448_self, field_00) == 0x0, "R5Obj_002bc448_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc448_self, field_08) == 0x8, "R5Obj_002bc448_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc448_self, field_0c) == 0xc, "R5Obj_002bc448_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc448_self, field_5c) == 0x5c, "R5Obj_002bc448_self field_5c");
#endif

typedef struct R5Obj_002bc4b4_self {
    s32 field_00;
    u8 pad_08[0x4];
    s32 field_08;
    u8 field_0c;
    u8 pad_70[0x63];
    u8 field_70;
    u8 pad_84[0x13];
    u32 field_84;
} R5Obj_002bc4b4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc4b4_self, field_00) == 0x0, "R5Obj_002bc4b4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc4b4_self, field_08) == 0x8, "R5Obj_002bc4b4_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc4b4_self, field_0c) == 0xc, "R5Obj_002bc4b4_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc4b4_self, field_70) == 0x70, "R5Obj_002bc4b4_self field_70");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc4b4_self, field_84) == 0x84, "R5Obj_002bc4b4_self field_84");
#endif

typedef struct R5Obj_002bc584_value {
    u8 pad_18[0x18];
    void * field_18;
    u32 field_1c;
} R5Obj_002bc584_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc584_value, field_18) == 0x18, "R5Obj_002bc584_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc584_value, field_1c) == 0x1c, "R5Obj_002bc584_value field_1c");
#endif

typedef struct R5Obj_002bc5f4_value {
    u8 pad_08[0x8];
    s32 field_08;
} R5Obj_002bc5f4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc5f4_value, field_08) == 0x8, "R5Obj_002bc5f4_value field_08");
#endif

typedef struct R5Obj_002bc618_value {
    u8 pad_08[0x8];
    u32 field_08;
} R5Obj_002bc618_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc618_value, field_08) == 0x8, "R5Obj_002bc618_value field_08");
#endif

typedef struct R5Obj_002bc764_self {
    s32 field_00;
    u8 pad_08[0x4];
    union {
        s32 m_s32;
        void * m_ptr;
    } field_08;
    u8 field_0c;
    u8 pad_84[0x77];
    u32 field_84;
} R5Obj_002bc764_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc764_self, field_00) == 0x0, "R5Obj_002bc764_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc764_self, field_08) == 0x8, "R5Obj_002bc764_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc764_self, field_0c) == 0xc, "R5Obj_002bc764_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc764_self, field_84) == 0x84, "R5Obj_002bc764_self field_84");
#endif

typedef struct R5Obj_002bc8fc_other {
    u32 field_00;
    u32 field_04;
} R5Obj_002bc8fc_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc8fc_other, field_00) == 0x0, "R5Obj_002bc8fc_other field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc8fc_other, field_04) == 0x4, "R5Obj_002bc8fc_other field_04");
#endif

typedef struct R5Obj_002bc93c_other {
    u32 field_00;
    u32 field_04;
} R5Obj_002bc93c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc93c_other, field_00) == 0x0, "R5Obj_002bc93c_other field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc93c_other, field_04) == 0x4, "R5Obj_002bc93c_other field_04");
#endif

typedef struct R5Obj_002bc9a8_third {
    u32 field_00;
    u32 field_04;
} R5Obj_002bc9a8_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc9a8_third, field_00) == 0x0, "R5Obj_002bc9a8_third field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc9a8_third, field_04) == 0x4, "R5Obj_002bc9a8_third field_04");
#endif

typedef struct R5Obj_002bcbf0_other {
    u32 field_00;
    u32 field_04;
} R5Obj_002bcbf0_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bcbf0_other, field_00) == 0x0, "R5Obj_002bcbf0_other field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bcbf0_other, field_04) == 0x4, "R5Obj_002bcbf0_other field_04");
#endif

typedef struct R5Obj_002bcc38_third {
    u32 field_00;
    u32 field_04;
} R5Obj_002bcc38_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bcc38_third, field_00) == 0x0, "R5Obj_002bcc38_third field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bcc38_third, field_04) == 0x4, "R5Obj_002bcc38_third field_04");
#endif

typedef struct R5Obj_002bcc70_third {
    u32 field_00;
    u32 field_04;
} R5Obj_002bcc70_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bcc70_third, field_00) == 0x0, "R5Obj_002bcc70_third field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bcc70_third, field_04) == 0x4, "R5Obj_002bcc70_third field_04");
#endif

typedef struct R5Obj_002bccb8_other {
    u32 field_00;
    u32 field_04;
} R5Obj_002bccb8_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bccb8_other, field_00) == 0x0, "R5Obj_002bccb8_other field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bccb8_other, field_04) == 0x4, "R5Obj_002bccb8_other field_04");
#endif

typedef struct R5Obj_002bcd00_third {
    u32 field_00;
    u32 field_04;
} R5Obj_002bcd00_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bcd00_third, field_00) == 0x0, "R5Obj_002bcd00_third field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bcd00_third, field_04) == 0x4, "R5Obj_002bcd00_third field_04");
#endif

typedef struct R5Obj_002bcd38_third {
    u32 field_00;
    u32 field_04;
} R5Obj_002bcd38_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bcd38_third, field_00) == 0x0, "R5Obj_002bcd38_third field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bcd38_third, field_04) == 0x4, "R5Obj_002bcd38_third field_04");
#endif

typedef struct R5Obj_002bce34_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002bce34_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bce34_self, field_00) == 0x0, "R5Obj_002bce34_self field_00");
#endif

typedef struct R5Obj_002bcea4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002bcea4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bcea4_self, field_00) == 0x0, "R5Obj_002bcea4_self field_00");
#endif

typedef struct R5Obj_002bcf08_fifth {
    u32 field_00;
    u32 field_04;
    union {
        u32 m_u32;
        void * m_ptr;
    } field_08;
    u32 field_0c;
} R5Obj_002bcf08_fifth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bcf08_fifth, field_00) == 0x0, "R5Obj_002bcf08_fifth field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bcf08_fifth, field_04) == 0x4, "R5Obj_002bcf08_fifth field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bcf08_fifth, field_08) == 0x8, "R5Obj_002bcf08_fifth field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bcf08_fifth, field_0c) == 0xc, "R5Obj_002bcf08_fifth field_0c");
#endif

typedef struct R5Obj_002bcf08_fourth {
    u32 field_00;
    u32 field_04;
} R5Obj_002bcf08_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bcf08_fourth, field_00) == 0x0, "R5Obj_002bcf08_fourth field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bcf08_fourth, field_04) == 0x4, "R5Obj_002bcf08_fourth field_04");
#endif

typedef struct R5Obj_002bd19c_third {
    u32 field_00;
    u32 field_04;
} R5Obj_002bd19c_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bd19c_third, field_00) == 0x0, "R5Obj_002bd19c_third field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bd19c_third, field_04) == 0x4, "R5Obj_002bd19c_third field_04");
#endif

typedef struct R5Obj_002bd264_third {
    u32 field_00;
    u32 field_04;
} R5Obj_002bd264_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bd264_third, field_00) == 0x0, "R5Obj_002bd264_third field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bd264_third, field_04) == 0x4, "R5Obj_002bd264_third field_04");
#endif

typedef struct R5Obj_002bd364_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_38[0x34];
    union {
        u32 m_u32;
        void * m_ptr;
    } field_38;
    u16 field_3c;
} R5Obj_002bd364_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bd364_self, field_00) == 0x0, "R5Obj_002bd364_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bd364_self, field_38) == 0x38, "R5Obj_002bd364_self field_38");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bd364_self, field_3c) == 0x3c, "R5Obj_002bd364_self field_3c");
#endif

typedef struct R5Obj_002bd434_value {
    u8 pad_38[0x38];
    s32 field_38;
} R5Obj_002bd434_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bd434_value, field_38) == 0x38, "R5Obj_002bd434_value field_38");
#endif

typedef struct R5Obj_002bd454_value {
    u8 pad_38[0x38];
    s32 field_38;
} R5Obj_002bd454_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bd454_value, field_38) == 0x38, "R5Obj_002bd454_value field_38");
#endif

typedef struct R5Obj_002bd474_value {
    u8 pad_38[0x38];
    s32 field_38;
    union {
        u16 m_u16;
        s16 m_s16;
    } field_3c;
} R5Obj_002bd474_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bd474_value, field_38) == 0x38, "R5Obj_002bd474_value field_38");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bd474_value, field_3c) == 0x3c, "R5Obj_002bd474_value field_3c");
#endif

typedef struct R5Obj_002bd4e8_other {
    s32 field_00;
} R5Obj_002bd4e8_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bd4e8_other, field_00) == 0x0, "R5Obj_002bd4e8_other field_00");
#endif

typedef struct R5Obj_002bd4e8_value {
    u8 pad_38[0x38];
    s32 field_38;
    union {
        u16 m_u16;
        s16 m_s16;
    } field_3c;
    u16 field_3e;
} R5Obj_002bd4e8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bd4e8_value, field_38) == 0x38, "R5Obj_002bd4e8_value field_38");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bd4e8_value, field_3c) == 0x3c, "R5Obj_002bd4e8_value field_3c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bd4e8_value, field_3e) == 0x3e, "R5Obj_002bd4e8_value field_3e");
#endif

typedef struct R5Obj_002bd5f8_value {
    u8 pad_30[0x30];
    s32 field_30;
} R5Obj_002bd5f8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bd5f8_value, field_30) == 0x30, "R5Obj_002bd5f8_value field_30");
#endif

typedef struct R5Obj_002bd610_value {
    u8 pad_30[0x30];
    s32 field_30;
    s32 field_34;
    u32 field_38;
    u8 pad_3e[0x2];
    u16 field_3e;
} R5Obj_002bd610_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bd610_value, field_30) == 0x30, "R5Obj_002bd610_value field_30");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bd610_value, field_34) == 0x34, "R5Obj_002bd610_value field_34");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bd610_value, field_38) == 0x38, "R5Obj_002bd610_value field_38");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bd610_value, field_3e) == 0x3e, "R5Obj_002bd610_value field_3e");
#endif

typedef struct R5Obj_002bd654_value {
    u8 pad_38[0x38];
    s32 field_38;
    union {
        u16 m_u16;
        s16 m_s16;
    } field_3c;
    u8 pad_40[0x2];
    u32 field_40;
} R5Obj_002bd654_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bd654_value, field_38) == 0x38, "R5Obj_002bd654_value field_38");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bd654_value, field_3c) == 0x3c, "R5Obj_002bd654_value field_3c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bd654_value, field_40) == 0x40, "R5Obj_002bd654_value field_40");
#endif

typedef struct R5Obj_002bd770_value {
    u8 pad_40[0x40];
    s32 field_40;
} R5Obj_002bd770_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bd770_value, field_40) == 0x40, "R5Obj_002bd770_value field_40");
#endif

typedef struct R5Obj_002bd788_other {
    u16 field_00;
    u16 field_02;
} R5Obj_002bd788_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bd788_other, field_00) == 0x0, "R5Obj_002bd788_other field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bd788_other, field_02) == 0x2, "R5Obj_002bd788_other field_02");
#endif

typedef struct R5Obj_002bd87c_value {
    u8 pad_30[0x30];
    s32 field_30;
    s32 field_34;
} R5Obj_002bd87c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bd87c_value, field_30) == 0x30, "R5Obj_002bd87c_value field_30");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bd87c_value, field_34) == 0x34, "R5Obj_002bd87c_value field_34");
#endif

typedef struct R5Obj_002bd934_other {
    u32 field_00;
    u32 field_04;
} R5Obj_002bd934_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bd934_other, field_00) == 0x0, "R5Obj_002bd934_other field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bd934_other, field_04) == 0x4, "R5Obj_002bd934_other field_04");
#endif

typedef struct R5Obj_002bd934_third {
    u16 field_00;
    u16 field_02;
} R5Obj_002bd934_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bd934_third, field_00) == 0x0, "R5Obj_002bd934_third field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bd934_third, field_02) == 0x2, "R5Obj_002bd934_third field_02");
#endif

typedef struct R5Obj_002bdab4_value {
    u8 pad_38[0x38];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_38;
    u16 field_3c;
    u16 field_3e;
} R5Obj_002bdab4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bdab4_value, field_38) == 0x38, "R5Obj_002bdab4_value field_38");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bdab4_value, field_3c) == 0x3c, "R5Obj_002bdab4_value field_3c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bdab4_value, field_3e) == 0x3e, "R5Obj_002bdab4_value field_3e");
#endif

typedef struct R5Obj_002bdb48_value {
    u8 pad_30[0x30];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_30;
    union {
        s32 m_s32;
        void * m_ptr;
    } field_34;
    union {
        u32 m_u32;
        s32 m_s32;
        void * m_ptr;
    } field_38;
    union {
        u16 m_u16;
        s16 m_s16;
        u32 m_u32;
    } field_3c;
} R5Obj_002bdb48_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bdb48_value, field_30) == 0x30, "R5Obj_002bdb48_value field_30");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bdb48_value, field_34) == 0x34, "R5Obj_002bdb48_value field_34");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bdb48_value, field_38) == 0x38, "R5Obj_002bdb48_value field_38");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bdb48_value, field_3c) == 0x3c, "R5Obj_002bdb48_value field_3c");
#endif

typedef struct R5Obj_002bde18_other {
    s32 field_00;
    u8 pad_08[0x4];
    s32 field_08;
    s32 field_0c;
} R5Obj_002bde18_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bde18_other, field_00) == 0x0, "R5Obj_002bde18_other field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bde18_other, field_08) == 0x8, "R5Obj_002bde18_other field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bde18_other, field_0c) == 0xc, "R5Obj_002bde18_other field_0c");
#endif

typedef struct R5Obj_002bde18_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_30[0x2c];
    u32 field_30;
    u32 field_34;
    u32 field_38;
    union {
        u16 m_u16;
        u32 m_u32;
    } field_3c;
    u32 field_40;
} R5Obj_002bde18_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bde18_self, field_00) == 0x0, "R5Obj_002bde18_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bde18_self, field_30) == 0x30, "R5Obj_002bde18_self field_30");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bde18_self, field_34) == 0x34, "R5Obj_002bde18_self field_34");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bde18_self, field_38) == 0x38, "R5Obj_002bde18_self field_38");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bde18_self, field_3c) == 0x3c, "R5Obj_002bde18_self field_3c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bde18_self, field_40) == 0x40, "R5Obj_002bde18_self field_40");
#endif

typedef struct R5Obj_002bdeac_other {
    s32 field_00;
    u8 pad_08[0x4];
    s32 field_08;
    s32 field_0c;
} R5Obj_002bdeac_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bdeac_other, field_00) == 0x0, "R5Obj_002bdeac_other field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bdeac_other, field_08) == 0x8, "R5Obj_002bdeac_other field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bdeac_other, field_0c) == 0xc, "R5Obj_002bdeac_other field_0c");
#endif

typedef struct R5Obj_002bdeac_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_30[0x2c];
    u32 field_30;
    u32 field_34;
    u32 field_38;
    union {
        u16 m_u16;
        u32 m_u32;
    } field_3c;
    u32 field_40;
} R5Obj_002bdeac_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bdeac_self, field_00) == 0x0, "R5Obj_002bdeac_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bdeac_self, field_30) == 0x30, "R5Obj_002bdeac_self field_30");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bdeac_self, field_34) == 0x34, "R5Obj_002bdeac_self field_34");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bdeac_self, field_38) == 0x38, "R5Obj_002bdeac_self field_38");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bdeac_self, field_3c) == 0x3c, "R5Obj_002bdeac_self field_3c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bdeac_self, field_40) == 0x40, "R5Obj_002bdeac_self field_40");
#endif

typedef struct R5Obj_002bdf40_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
    s32 field_04;
} R5Obj_002bdf40_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bdf40_self, field_00) == 0x0, "R5Obj_002bdf40_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bdf40_self, field_04) == 0x4, "R5Obj_002bdf40_self field_04");
#endif

typedef struct R5Obj_002bdfe0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_38[0x34];
    union {
        u32 m_u32;
        void * m_ptr;
    } field_38;
    u16 field_3c;
} R5Obj_002bdfe0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bdfe0_self, field_00) == 0x0, "R5Obj_002bdfe0_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bdfe0_self, field_38) == 0x38, "R5Obj_002bdfe0_self field_38");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bdfe0_self, field_3c) == 0x3c, "R5Obj_002bdfe0_self field_3c");
#endif

typedef struct R5Obj_002be0a4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_38[0x34];
    union {
        u32 m_u32;
        void * m_ptr;
    } field_38;
    u16 field_3c;
} R5Obj_002be0a4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be0a4_self, field_00) == 0x0, "R5Obj_002be0a4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be0a4_self, field_38) == 0x38, "R5Obj_002be0a4_self field_38");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be0a4_self, field_3c) == 0x3c, "R5Obj_002be0a4_self field_3c");
#endif

typedef struct R5Obj_002be168_self {
    u32 field_00;
    u32 field_04;
} R5Obj_002be168_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be168_self, field_00) == 0x0, "R5Obj_002be168_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be168_self, field_04) == 0x4, "R5Obj_002be168_self field_04");
#endif

typedef struct R5Obj_002be1f4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002be1f4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be1f4_self, field_00) == 0x0, "R5Obj_002be1f4_self field_00");
#endif

typedef struct R5Obj_002be23c_value {
    u8 pad_08[0x8];
    union {
        s32 m_s32;
        void * m_ptr;
    } field_08;
    union {
        s32 m_s32;
        void * m_ptr;
    } field_0c;
    u8 pad_20[0x10];
    u32 field_20;
} R5Obj_002be23c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be23c_value, field_08) == 0x8, "R5Obj_002be23c_value field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be23c_value, field_0c) == 0xc, "R5Obj_002be23c_value field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be23c_value, field_20) == 0x20, "R5Obj_002be23c_value field_20");
#endif

typedef struct R5Obj_002be2ec_value {
    u8 pad_08[0x8];
    union {
        u32 m_u32;
        s32 m_s32;
        void * m_ptr;
    } field_08;
    union {
        s32 m_s32;
        void * m_ptr;
    } field_0c;
    u8 pad_20[0x10];
    u32 field_20;
} R5Obj_002be2ec_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be2ec_value, field_08) == 0x8, "R5Obj_002be2ec_value field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be2ec_value, field_0c) == 0xc, "R5Obj_002be2ec_value field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be2ec_value, field_20) == 0x20, "R5Obj_002be2ec_value field_20");
#endif

typedef struct R5Obj_002be2f4_value {
    u8 pad_0c[0xc];
    u32 field_0c;
} R5Obj_002be2f4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be2f4_value, field_0c) == 0xc, "R5Obj_002be2f4_value field_0c");
#endif

typedef struct R5Obj_002be324_value {
    u8 pad_08[0x8];
    union {
        s32 m_s32;
        void * m_ptr;
    } field_08;
    s32 field_0c;
    void * field_10;
    union {
        u32 m_u32;
        void * m_ptr;
    } field_14;
    u8 pad_24[0xc];
    s32 field_24;
    s32 field_28;
} R5Obj_002be324_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be324_value, field_08) == 0x8, "R5Obj_002be324_value field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be324_value, field_0c) == 0xc, "R5Obj_002be324_value field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be324_value, field_10) == 0x10, "R5Obj_002be324_value field_10");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be324_value, field_14) == 0x14, "R5Obj_002be324_value field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be324_value, field_24) == 0x24, "R5Obj_002be324_value field_24");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be324_value, field_28) == 0x28, "R5Obj_002be324_value field_28");
#endif

typedef struct R5Obj_002be43c_value {
    u8 pad_24[0x24];
    s32 field_24;
} R5Obj_002be43c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be43c_value, field_24) == 0x24, "R5Obj_002be43c_value field_24");
#endif

typedef struct R5Obj_002be4a4_value {
    u8 pad_10[0x10];
    u32 field_10;
    u32 field_14;
    u8 pad_24[0xc];
    s32 field_24;
    s32 field_28;
} R5Obj_002be4a4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be4a4_value, field_10) == 0x10, "R5Obj_002be4a4_value field_10");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be4a4_value, field_14) == 0x14, "R5Obj_002be4a4_value field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be4a4_value, field_24) == 0x24, "R5Obj_002be4a4_value field_24");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be4a4_value, field_28) == 0x28, "R5Obj_002be4a4_value field_28");
#endif

typedef struct R5Obj_002be508_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_002be508_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be508_value, field_14) == 0x14, "R5Obj_002be508_value field_14");
#endif

typedef struct R5Obj_002be540_value {
    u8 pad_20[0x20];
    u32 field_20;
} R5Obj_002be540_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be540_value, field_20) == 0x20, "R5Obj_002be540_value field_20");
#endif

typedef struct R5Obj_002be554_self {
    s32 field_00;
} R5Obj_002be554_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be554_self, field_00) == 0x0, "R5Obj_002be554_self field_00");
#endif

typedef struct R5Obj_002be730_other {
    s32 field_00;
} R5Obj_002be730_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be730_other, field_00) == 0x0, "R5Obj_002be730_other field_00");
#endif

typedef struct R5Obj_002be7d8_self {
    s32 field_00;
} R5Obj_002be7d8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be7d8_self, field_00) == 0x0, "R5Obj_002be7d8_self field_00");
#endif

typedef struct R5Obj_002be864_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002be864_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be864_self, field_00) == 0x0, "R5Obj_002be864_self field_00");
#endif

typedef struct R5Obj_002be87c_self {
    s32 field_00;
} R5Obj_002be87c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be87c_self, field_00) == 0x0, "R5Obj_002be87c_self field_00");
#endif

typedef struct R5Obj_002be894_self {
    s32 field_00;
} R5Obj_002be894_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be894_self, field_00) == 0x0, "R5Obj_002be894_self field_00");
#endif

typedef struct R5Obj_002be8b8_self {
    s32 field_00;
} R5Obj_002be8b8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be8b8_self, field_00) == 0x0, "R5Obj_002be8b8_self field_00");
#endif

typedef struct R5Obj_002be8d0_self {
    s32 field_00;
} R5Obj_002be8d0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be8d0_self, field_00) == 0x0, "R5Obj_002be8d0_self field_00");
#endif

typedef struct R5Obj_002be8e8_self {
    s32 field_00;
} R5Obj_002be8e8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be8e8_self, field_00) == 0x0, "R5Obj_002be8e8_self field_00");
#endif

typedef struct R5Obj_002be910_other {
    u8 field_00;
} R5Obj_002be910_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be910_other, field_00) == 0x0, "R5Obj_002be910_other field_00");
#endif

typedef struct R5Obj_002be964_other {
    u32 field_00;
} R5Obj_002be964_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be964_other, field_00) == 0x0, "R5Obj_002be964_other field_00");
#endif

typedef struct R5Obj_002be9dc_other {
    u16 field_00;
} R5Obj_002be9dc_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be9dc_other, field_00) == 0x0, "R5Obj_002be9dc_other field_00");
#endif

typedef struct R5Obj_002bea34_third {
    u32 field_00;
} R5Obj_002bea34_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bea34_third, field_00) == 0x0, "R5Obj_002bea34_third field_00");
#endif

typedef struct R5Obj_002bea8c_other {
    u32 field_00;
} R5Obj_002bea8c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bea8c_other, field_00) == 0x0, "R5Obj_002bea8c_other field_00");
#endif

typedef struct R5Obj_002becb8_self {
    u32 field_00;
    u32 field_04;
    u32 field_08;
} R5Obj_002becb8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002becb8_self, field_00) == 0x0, "R5Obj_002becb8_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002becb8_self, field_04) == 0x4, "R5Obj_002becb8_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002becb8_self, field_08) == 0x8, "R5Obj_002becb8_self field_08");
#endif

typedef struct R5Obj_002bedec_value {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002bedec_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bedec_value, field_04) == 0x4, "R5Obj_002bedec_value field_04");
#endif

typedef struct R5Obj_002bee2c_value {
    u8 pad_1b4[0x1b4];
    u8 field_1b4;
    u8 field_1b5;
} R5Obj_002bee2c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bee2c_value, field_1b4) == 0x1b4, "R5Obj_002bee2c_value field_1b4");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bee2c_value, field_1b5) == 0x1b5, "R5Obj_002bee2c_value field_1b5");
#endif

typedef struct R5Obj_002bee7c_value {
    u8 pad_1b4[0x1b4];
    u8 field_1b4;
    u8 field_1b5;
} R5Obj_002bee7c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bee7c_value, field_1b4) == 0x1b4, "R5Obj_002bee7c_value field_1b4");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bee7c_value, field_1b5) == 0x1b5, "R5Obj_002bee7c_value field_1b5");
#endif

typedef struct R5Obj_002beeec_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u32 field_04;
    u8 field_08;
} R5Obj_002beeec_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002beeec_self, field_00) == 0x0, "R5Obj_002beeec_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002beeec_self, field_04) == 0x4, "R5Obj_002beeec_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002beeec_self, field_08) == 0x8, "R5Obj_002beeec_self field_08");
#endif

typedef struct R5Obj_002bef5c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u32 field_04;
    u8 field_08;
} R5Obj_002bef5c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bef5c_self, field_00) == 0x0, "R5Obj_002bef5c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bef5c_self, field_04) == 0x4, "R5Obj_002bef5c_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bef5c_self, field_08) == 0x8, "R5Obj_002bef5c_self field_08");
#endif

typedef struct R5Obj_002bef90_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u32 field_04;
} R5Obj_002bef90_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bef90_self, field_00) == 0x0, "R5Obj_002bef90_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bef90_self, field_04) == 0x4, "R5Obj_002bef90_self field_04");
#endif

typedef struct R5Obj_002befb8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u32 field_04;
} R5Obj_002befb8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002befb8_self, field_00) == 0x0, "R5Obj_002befb8_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002befb8_self, field_04) == 0x4, "R5Obj_002befb8_self field_04");
#endif

typedef struct R5Obj_002befe0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u32 field_04;
} R5Obj_002befe0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002befe0_self, field_00) == 0x0, "R5Obj_002befe0_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002befe0_self, field_04) == 0x4, "R5Obj_002befe0_self field_04");
#endif

typedef struct R5Obj_002bf030_self {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u8 field_14;
} R5Obj_002bf030_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf030_self, field_00) == 0x0, "R5Obj_002bf030_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf030_self, field_04) == 0x4, "R5Obj_002bf030_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf030_self, field_08) == 0x8, "R5Obj_002bf030_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf030_self, field_0c) == 0xc, "R5Obj_002bf030_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf030_self, field_10) == 0x10, "R5Obj_002bf030_self field_10");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf030_self, field_14) == 0x14, "R5Obj_002bf030_self field_14");
#endif

typedef struct R5Obj_002bf0b4_value {
    u8 pad_c9c[0xc9c];
    s32 field_c9c;
    union {
        u32 m_u32;
        s32 m_s32;
    } field_ca0;
    s32 field_ca4;
} R5Obj_002bf0b4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf0b4_value, field_c9c) == 0xc9c, "R5Obj_002bf0b4_value field_c9c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf0b4_value, field_ca0) == 0xca0, "R5Obj_002bf0b4_value field_ca0");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf0b4_value, field_ca4) == 0xca4, "R5Obj_002bf0b4_value field_ca4");
#endif

typedef struct R5Obj_002bf1b4_self {
    s32 field_00;
    union {
        u8 m_u8;
        s32 m_s32;
    } field_04;
} R5Obj_002bf1b4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf1b4_self, field_00) == 0x0, "R5Obj_002bf1b4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf1b4_self, field_04) == 0x4, "R5Obj_002bf1b4_self field_04");
#endif

typedef struct R5Obj_002bf22c_self {
    u32 field_00;
    union {
        u8 m_u8;
        s8 m_s8;
    } field_04;
} R5Obj_002bf22c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf22c_self, field_00) == 0x0, "R5Obj_002bf22c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf22c_self, field_04) == 0x4, "R5Obj_002bf22c_self field_04");
#endif

typedef struct R5Obj_002bf280_extra {
    u8 pad_0c[0xc];
    u32 field_0c;
} R5Obj_002bf280_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf280_extra, field_0c) == 0xc, "R5Obj_002bf280_extra field_0c");
#endif

typedef struct R5Obj_002bf2c4_self {
    u32 field_00;
    union {
        u32 m_u32;
        void * m_ptr;
    } field_04;
} R5Obj_002bf2c4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf2c4_self, field_00) == 0x0, "R5Obj_002bf2c4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf2c4_self, field_04) == 0x4, "R5Obj_002bf2c4_self field_04");
#endif

typedef struct R5Obj_002bf308_self {
    u32 field_00;
} R5Obj_002bf308_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf308_self, field_00) == 0x0, "R5Obj_002bf308_self field_00");
#endif

typedef struct R5Obj_002bf324_self {
    u32 field_00;
} R5Obj_002bf324_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf324_self, field_00) == 0x0, "R5Obj_002bf324_self field_00");
#endif

typedef struct R5Obj_002bf360_self {
    u32 field_00;
} R5Obj_002bf360_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf360_self, field_00) == 0x0, "R5Obj_002bf360_self field_00");
#endif

typedef struct R5Obj_002bf384_other {
    s32 field_00;
} R5Obj_002bf384_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf384_other, field_00) == 0x0, "R5Obj_002bf384_other field_00");
#endif

typedef struct R5Obj_002bf38c_third {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
    s32 field_04;
    union {
        u8 m_u8;
        s32 m_s32;
    } field_08;
} R5Obj_002bf38c_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf38c_third, field_00) == 0x0, "R5Obj_002bf38c_third field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf38c_third, field_04) == 0x4, "R5Obj_002bf38c_third field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf38c_third, field_08) == 0x8, "R5Obj_002bf38c_third field_08");
#endif

typedef struct R5Obj_002bf554_self {
    u32 field_00;
} R5Obj_002bf554_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf554_self, field_00) == 0x0, "R5Obj_002bf554_self field_00");
#endif

typedef struct R5Obj_002bf784_self {
    u32 field_00;
    union {
        u32 m_u32;
        void * m_ptr;
    } field_04;
} R5Obj_002bf784_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf784_self, field_00) == 0x0, "R5Obj_002bf784_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf784_self, field_04) == 0x4, "R5Obj_002bf784_self field_04");
#endif

typedef struct R5Obj_002bf7c8_value {
    u8 pad_1b4[0x1b4];
    s8 field_1b4;
    u8 field_1b5;
} R5Obj_002bf7c8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf7c8_value, field_1b4) == 0x1b4, "R5Obj_002bf7c8_value field_1b4");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf7c8_value, field_1b5) == 0x1b5, "R5Obj_002bf7c8_value field_1b5");
#endif

typedef struct R5Obj_002bf81c_self {
    s32 field_00;
    u8 pad_1b4[0x1b0];
    s32 field_1b4;
} R5Obj_002bf81c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf81c_self, field_00) == 0x0, "R5Obj_002bf81c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf81c_self, field_1b4) == 0x1b4, "R5Obj_002bf81c_self field_1b4");
#endif

typedef struct R5Obj_002bf8ac_value {
    u8 pad_1b4[0x1b4];
    s8 field_1b4;
} R5Obj_002bf8ac_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf8ac_value, field_1b4) == 0x1b4, "R5Obj_002bf8ac_value field_1b4");
#endif

typedef struct R5Obj_002bf91c_value {
    u8 pad_c98[0xc98];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_c98;
    s32 field_c9c;
    u32 field_ca0;
    u32 field_ca4;
    s8 field_ca8;
} R5Obj_002bf91c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf91c_value, field_c98) == 0xc98, "R5Obj_002bf91c_value field_c98");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf91c_value, field_c9c) == 0xc9c, "R5Obj_002bf91c_value field_c9c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf91c_value, field_ca0) == 0xca0, "R5Obj_002bf91c_value field_ca0");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf91c_value, field_ca4) == 0xca4, "R5Obj_002bf91c_value field_ca4");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf91c_value, field_ca8) == 0xca8, "R5Obj_002bf91c_value field_ca8");
#endif

typedef struct R5Obj_002bf9b0_third {
    u8 field_00;
} R5Obj_002bf9b0_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf9b0_third, field_00) == 0x0, "R5Obj_002bf9b0_third field_00");
#endif

typedef struct R5Obj_002bfa98_value {
    u8 pad_c98[0xc98];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_c98;
} R5Obj_002bfa98_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bfa98_value, field_c98) == 0xc98, "R5Obj_002bfa98_value field_c98");
#endif

typedef struct R5Obj_002bfddc_value {
    u8 pad_1b4[0x1b4];
    u8 field_1b4;
    u8 field_1b5;
    u8 pad_235[0x7f];
    u8 field_235;
    u8 pad_2b5[0x7f];
    u8 field_2b5;
} R5Obj_002bfddc_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bfddc_value, field_1b4) == 0x1b4, "R5Obj_002bfddc_value field_1b4");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bfddc_value, field_1b5) == 0x1b5, "R5Obj_002bfddc_value field_1b5");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bfddc_value, field_235) == 0x235, "R5Obj_002bfddc_value field_235");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bfddc_value, field_2b5) == 0x2b5, "R5Obj_002bfddc_value field_2b5");
#endif

extern u8 r5_sym_0048c2bc[];
extern u8 r5_sym_0048c518[];
extern u8 r5_sym_0048c5f4[];
extern u8 r5_sym_0048c6b8[];
extern u8 r5_sym_0048c6bc[];
extern u8 r5_sym_004b0170[];
extern u8 r5_sym_004b01bc[];
extern u8 r5_sym_004b02bc[];
extern u8 r5_sym_004b02c0[];
extern u8 r5_sym_004b0328[];
extern u8 r5_sym_004b0368[];
extern u8 r5_sym_004b03b8[];
extern u8 r5_sym_004b03e4[];
extern u8 r5_sym_004b04d8[];
extern u8 r5_sym_004b055c[];
extern u8 r5_sym_004b058c[];
extern u8 r5_sym_004b067c[];
extern u8 r5_sym_004b0684[];
extern u8 r5_sym_004b0688[];
extern u8 r5_sym_004b06f8[];
extern u8 r5_sym_004b06fc[];
extern u8 r5_sym_004b0704[];
extern u8 r5_sym_004f2ed8[];
extern u8 r5_sym_004fb914[];
extern u8 r5_sym_004fb934[];
extern u8 r5_sym_004fb950[];
extern u8 r5_sym_004fb980[];
extern u8 r5_sym_004fb988[];
extern u8 r5_sym_004fb9bc[];
extern u8 r5_sym_004fb9f0[];
extern u8 r5_sym_004fba10[];
extern u8 r5_sym_004fba14[];
extern u8 r5_sym_004fba18[];
extern u8 r5_sym_004fba20[];
extern u8 r5_sym_004fba24[];
extern u8 r5_sym_004fba28[];
extern u8 r5_sym_004fba2c[];
extern u8 r5_sym_004fba54[];
extern u8 r5_sym_004fba6c[];
extern u8 r5_sym_004fba70[];
extern u8 r5_sym_004fba8c[];
extern u8 r5_sym_004fba90[];
extern u8 r5_sym_004fba94[];
extern u8 r5_sym_004fbaa8[];
extern u8 r5_sym_004fbaac[];
extern u8 r5_sym_004fbac0[];
extern u8 r5_sym_004fbac4[];
extern u8 r5_sym_004fbadc[];
extern u8 r5_sym_004fbae0[];
extern u8 r5_sym_004fbae4[];
extern u8 r5_sym_004fbae8[];
extern u8 r5_sym_004fbaec[];
extern u8 r5_sym_004fbaf0[];
extern u8 r5_sym_004fbaf4[];
extern u8 r5_sym_004fbaf8[];
extern u8 r5_sym_004fbafc[];
extern u8 r5_sym_004fbb00[];
extern u8 r5_sym_004fbb04[];
extern u8 r5_sym_004fbb08[];
extern u8 r5_sym_004fbb0c[];
extern u8 r5_sym_004fbb10[];
extern u8 r5_sym_004fbb14[];
extern u8 r5_sym_004fbb18[];
extern u8 r5_sym_004fbb1c[];
extern u8 r5_sym_004fbb20[];
extern u8 r5_sym_004fbb24[];
extern u8 r5_sym_004fbb28[];
extern u8 r5_sym_004fbb2c[];
extern u8 r5_sym_004fbb3c[];
extern u8 r5_sym_004fbb40[];
extern u8 r5_sym_004fbb44[];
extern u8 r5_sym_004fbb48[];
extern u8 r5_sym_004fbb4c[];
extern u8 r5_sym_004fbb50[];
extern u8 r5_sym_004fbb54[];
extern u8 r5_sym_004fbb58[];
extern u8 r5_sym_004fbb70[];
extern u8 r5_sym_004fbb80[];
extern u8 r5_sym_004fbca0[];
extern u8 r5_sym_004fbca4[];
extern u8 r5_sym_004fbca8[];
extern u8 r5_sym_004fbcb0[];
extern u8 r5_sym_00564aac[];
extern u8 r5_sym_00565524[];
extern u8 r5_sym_00570fd0[];
extern u8 r5_sym_00570fdc[];
extern u8 r5_sym_0057317c[];
extern u8 r5_sym_00573180[];
extern u8 r5_sym_00573184[];
extern u8 r5_sym_00573188[];
extern u8 r5_sym_0057318c[];
extern u8 r5_sym_00573190[];
extern u8 r5_sym_00573194[];
extern u8 r5_sym_002b2964[];
extern u8 r5_sym_002b2ba0[];
extern u8 r5_sym_002b2e80[];
extern u8 r5_sym_002b7c64[];
extern u8 r5_sym_002bc290[];
extern u8 r5_sym_002b0a58[];
extern u8 r5_sym_002b0a7c[];
extern u8 r5_sym_002b0fe0[];
extern u8 r5_sym_002b1468[];
extern u8 r5_sym_002b148c[];
extern u8 r5_sym_002b1e44[];
extern u8 r5_sym_002b1e64[];
extern u8 r5_sym_002b1e88[];
extern u8 r5_sym_002b2958[];
extern u8 r5_sym_002b6d68[];
extern u8 r5_sym_002b8fa8[];
extern u8 r5_sym_002bbbd8[];
extern u8 r5_sym_002bbbe8[];
extern u8 r5_sym_002bbbf8[];
extern u8 r5_sym_002bbc08[];
extern u8 r5_sym_002bbc18[];
extern u8 r5_sym_002bc248[];
extern u8 r5_sym_002bfdd4[];
extern u8 r5_dataptr_004d0948[];
extern u8 r5_dataptr_004d0a58[];
extern u8 r5_dataptr_004d1128[];
extern u8 r5_dataptr_004d1240[];
extern u8 r5_dataptr_004d1798[];
extern u8 r5_dataptr_004d1ea8[];
extern u8 r5_dataptr_004d1f28[];
extern u8 r5_dataptr_004d1f48[];
extern u8 r5_dataptr_004d1f98[];
extern u8 r5_dataptr_004d1fa8[];
extern u8 r5_dataptr_004d1fb8[];
extern u8 r5_dataptr_004d2018[];
extern u8 r5_dataptr_004d20c8[];
extern u8 r5_dataptr_004d2140[];
extern u8 r5_dataptr_004d21c0[];
extern u8 r5_dataptr_004d2248[];
extern u8 r5_dataptr_004d22b8[];
extern u8 r5_dataptr_004d2308[];
extern u8 r5_dataptr_004d2370[];
extern u8 r5_dataptr_004d2390[];
extern u8 r5_dataptr_004d2420[];
extern u8 r5_dataptr_004d2430[];
extern u8 r5_dataptr_004d2440[];
extern u8 r5_dataptr_004d2450[];
extern u8 r5_dataptr_004d24a8[];
extern u8 r5_dataptr_004d24b8[];
extern u8 r5_dataptr_004d24e8[];
extern u8 r5_dataptr_004d2500[];
extern u8 r5_dataptr_004d2530[];
extern u8 r5_dataptr_004d2578[];
extern u8 r5_dataptr_004d25c0[];
extern u8 r5_dataptr_004d25d8[];
extern u8 r5_dataptr_004d2628[];
extern u8 r5_sym_00000000[];
extern u8 r5_str_004b034c[];
extern u8 r5_str_004b03bc[];
extern u8 r5_str_004b03f0[];
extern u8 r5_str_004b03d0[];
extern u8 r5_str_004b05d4[];
extern u8 r5_str_004b05f8[];
extern u8 r5_str_004b0590[];
extern u8 r5_str_004b05b4[];
extern u8 r5_str_004b057c[];
extern u8 r5_str_004b01d8[];
extern u8 r5_str_004b01cc[];
extern u8 r5_str_004b0180[];
extern u8 r5_str_004b0560[];
extern u8 r5_str_004b0034[];
extern u8 r5_str_004afecc[];
extern u8 r5_str_004b0178[];
extern u8 r5_str_004b01c4[];
extern u8 r5_str_004afd0c[];
extern u8 r5_str_004afe0c[];
extern u8 r5_str_004afec4[];
extern u8 r5_str_004afff8[];
extern u8 r5_str_004b019c[];
extern u8 r5_str_004afd40[];
extern u8 r5_str_004b0250[];
extern u8 r5_str_004b0274[];
extern u8 r5_str_004b054c[];
extern u8 r5_str_004b0528[];
extern u8 r5_str_004b050c[];
extern u8 r5_str_004b0618[];
extern u8 r5_str_004b04dc[];
extern u8 r5_str_004b04c8[];
extern u8 r5_str_004b0394[];
extern u8 r5_str_004b04ec[];
extern u8 r5_str_004b04a4[];
extern u8 r5_str_004b0488[];
extern u8 r5_str_004b0410[];
extern u8 r5_str_004b042c[];
extern u8 r5_str_004b046c[];
extern u8 r5_str_004b0450[];
extern u8 r5_str_004b03fc[];
extern u8 r5_str_004b04f8[];
extern u8 r5_str_004b03ac[];
extern u8 r5_str_004b05a8[];
extern u8 r5_str_004b05ec[];
extern u8 r5_str_004b0518[];
extern u8 r5_str_004b053c[];
extern u8 r5_str_004b05c8[];
extern u8 r5_str_004b060c[];
extern u8 r5_str_004b06a8[];
extern u8 r5_str_004b0670[];
extern u8 r5_str_004b068c[];
extern u8 r5_str_004b0668[];
extern u8 r5_str_004b0638[];
extern u8 r5_str_004b0280[];
extern u8 r5_str_004b02b0[];
extern u8 r5_str_004b02c4[];
extern u8 r5_str_004b0644[];
extern u8 r5_str_004b0658[];
extern u8 r5_str_004b06c4[];
extern u8 r5_str_004b02a0[];
extern u8 r5_str_004b028c[];
extern u8 r5_str_004b035c[];
extern u8 r5_str_004afd90[];
extern u8 r5_str_004b0374[];
extern u8 r5_str_004b0000[];
extern u8 r5_str_004afe90[];
extern u8 r5_str_004afe14[];
extern u8 r5_str_004b0568[];
extern u8 r5_str_004b0630[];
extern u8 r5_str_004b04b8[];
extern u8 r5_str_004b0498[];
extern u8 r5_str_004b0420[];
extern u8 r5_str_004b0440[];
extern u8 r5_str_004b047c[];
extern u8 r5_str_004b0460[];
extern u8 r5_str_004b0408[];
extern u8 r5_str_004b038c[];
extern u8 r5_str_004b0624[];
extern u8 r5_str_004b03e8[];

void r5_fn_002b0000(u8 *self, u32 extra, s32 count);
u8 * r5_fn_002b0090(u8 *self, u8 *extra, s32 count);
u32 r5_fn_002b0168(u8 *value, u32 extra, u8 *third);
void r5_fn_002b03b4(u8 *self, u32 extra, s32 count, u8 *fourth);
void r5_fn_002b04c0(u8 *self, u32 extra, s32 count, u8 *fourth);
void r5_fn_002b05b4(u32 value, u32 extra, s32 count, u8 *fourth);
void r5_vtable_init_002b0698(u8 *self);
void r5_vtable_init_002b0724(u8 *self);
void r5_vtable_init_002b07a0(u8 *self);
void r5_vtable_init_002b081c(u8 *self);
void r5_fn_002b0864(u8 *value);
void r5_fn_002b0950(u8 *value);
void r5_vtable_init_002b09fc(u8 *self);
void r5_vtable_init_002b0a88(u8 *self);
void r5_vtable_init_002b0ab8(u8 *self);
void r5_vtable_init_002b0ae8(u8 *self, u32 extra2);
void r5_vtable_init_002b0b18(u8 *self, u32 extra2);
s32 r5_fn_002b0b48(s32 value, s32 extra);
void r5_fn_002b0b78(s32 value, s32 extra);
void r5_fn_002b0bc8(void);
u8 r5_fn_002b0c40(u8 *value, u8 *other);
void r5_fn_002b0cec(u8 *self, u8 *other);
void r5_fn_002b0dc0(u8 *value, u8 *extra);
void r5_fn_002b0e18(u8 *self, u8 *other);
void r5_vtable_init_002b0e9c(u8 *self);
void r5_getter_002b100c(u8 *value);
void r5_vtable_init_002b1084(u8 *self);
void r5_vtable_init_002b1174(u8 *self);
void r5_vtable_init_002b1264(u8 *self);
void r5_vtable_init_002b1354(u8 *self);
void r5_vtable_init_002b1498(u8 *self, u32 extra2);
void r5_vtable_init_002b14cc(u8 *self, u32 extra2);
void r5_fn_002b1500(u8 *value, u8 extra);
void r5_fn_002b1508(u8 *value, s8 extra);
void r5_fn_002b1510(u8 *value, s16 extra);
void r5_fn_002b1518(u32 extra1, u32 extra2);
void r5_fn_002b1520(u32 extra1, u32 extra2, u32 extra3, u32 extra4);
void r5_fn_002b1528(u8 *value, u8 extra);
void r5_fn_002b1530(u8 *value, u16 extra);
void r5_fn_002b1538(u32 extra1, u32 extra2);
void r5_fn_002b1540(u32 extra1, u32 extra2, u32 extra3, u32 extra4);
void r5_fn_002b1548(u32 value, u8 *extra);
void r5_fn_002b1550(u32 extra1, u32 extra2, u32 extra3, u32 extra4);
void r5_fn_002b1558(s32 value, s32 extra);
void r5_fn_002b15a8(void);
void r5_fn_002b17a4(u8 *value, u8 *extra);
void r5_getter_002b17e4(u8 *self, u32 extra, s32 count, u8 *fourth);
void r5_fn_002b18d8(u32 value, u32 extra, s32 count, u32 flags);
void r5_fn_002b1968(u8 *value, u8 *extra);
void r5_fn_002b19a8(u8 *value, u32 extra);
void r5_fn_002b1a08(u8 *value, u32 extra);
void r5_fn_002b1a68(u8 *self);
void r5_vtable_init_002b1ae0(u8 *self);
void r5_vtable_init_002b1e94(u8 *self, u32 extra2);
void r5_vtable_init_002b1ec8(u8 *self, u32 extra2);
u8 r5_fn_002b1f18(u32 extra1);
void r5_fn_002b1f54(u32 extra1);
void r5_fn_002b1f5c(u32 extra1);
void r5_fn_002b1f64(u32 extra1);
void r5_fn_002b1f9c(u32 extra1);
void r5_fn_002b1fa4(u32 extra1);
u32 r5_fn_002b1fac(u32 extra1);
void r5_fn_002b1fe8(s32 value, s32 extra);
void r5_fn_002b2038(void);
u8 * r5_getter_002b2044(u8 *self, u8 *other, u32 count);
void r5_fn_002b221c(u32 value, u32 extra, s32 count, u32 flags);
void r5_fn_002b22ac(u8 *value, u8 *extra);
void r5_fn_002b22ec(u8 *value, u32 extra);
void r5_fn_002b234c(u8 *value, u32 extra);
void r5_fn_002b23ac(u8 *self);
void r5_getter_002b2414(u8 *self, u32 extra, s32 count, u8 *fourth);
void r5_vtable_init_002b2518(u8 *self);
void r5_fn_002b2564(u8 *self, u32 extra2);
u8 * r5_fn_002b29b0(u8 *self, u32 extra2);
u64 r5_fn_002b2a50(u8 *self);
u8 * r5_fn_002b2ad0(u8 *self, u32 extra2);
void r5_fn_002b2e80(u8 *self, u32 extra, u8 *third);
u32 r5_fn_002b2f7c(u8 *value, u8 *extra);
u32 r5_fn_002b3004(u32 value, u8 *extra);
u32 r5_fn_002b3054(u32 value, u8 *extra);
void r5_fn_002b30a4(u8 *value, u32 extra);
void r5_getter_002b30ec(u8 *value, u8 *other);
void r5_fn_002b3190(u32 value, u8 *extra, u32 extra3, u32 extra4, u32 extra5, u32 extra6, u32 extra7, u32 extra8);
void r5_getter_002b3260(u8 *value, u8 *extra, u32 extra3, u32 extra4, u32 extra5, u32 extra6, u32 extra7, u32 extra8);
void r5_getter_002b33cc(u8 *value, u8 *extra, u32 extra3, u32 extra4, u32 extra5, u32 extra6, u32 extra7, u32 extra8);
void r5_getter_002b3924(u8 *value);
void r5_getter_002b3988(u8 *value, u8 *extra, u32 count, u32 flags, u32 kind, u32 index, u32 size, u32 mode);
void r5_getter_002b3d88(u8 *value);
void r5_getter_002b3dec(u8 *value);
u32 r5_fn_002b3e50(u8 *value, u8 *extra);
s32 r5_fn_002b3ec4(u8 *value, u8 *extra);
s32 r5_fn_002b3f5c(u8 *value, u8 *extra);
u32 r5_fn_002b3ff4(u8 *value, u8 *extra, u8 *count, u32 flags);
u32 r5_getter_002b4104(u8 *value, u32 extra, u32 count, u8 *fourth, u32 kind, u32 index, u32 size);
void r5_getter_002b436c(u8 *value);
void r5_getter_002b43cc(u8 *value);
u8 * r5_getter_002b4430(u8 *value, s8 extra);
u8 * r5_fn_002b456c(u8 *value);
void r5_fn_002b459c(u8 *self, u32 extra);
void r5_fn_002b45f0(u8 *self, u32 extra);
void r5_fn_002b4644(u8 *self);
void r5_noop_002b46b0(void);
u32 r5_fn_002b46c0(u8 *value, u8 *other);
void r5_getter_002b47c0(u32 value, u8 *other, u8 count);
void r5_getter_002b47e0(u32 value, u8 *other);
void r5_getter_002b47f8(u32 value, u8 *other);
void r5_vtable_init_002b48dc(u8 *self);
void r5_fn_002b4930(u8 *self, u32 extra, u32 count);
void r5_getter_002b497c(u32 value, u8 *other, u32 count, u8 flags);
u32 r5_getter_002b4990(u8 *self, u32 extra, u8 *third);
void r5_getter_002b4a04(u8 *self, u32 extra, u8 *third);
void r5_getter_002b4a28(u8 *self, u32 extra, u8 *third);
void r5_fn_002b4aa0(u8 *self);
void r5_fn_002b4b80(u8 *self);
void r5_fn_002b4bdc(float value, u8 *other);
void r5_fn_002b4c44(u8 *self, u8 *other, s32 count, s32 flags, s32 kind, u8 *sixth, u8 *seventh);
void r5_fn_002b4dfc(u8 *self, s32 extra, s32 count, s32 flags, u8 *fifth, u8 *sixth);
void r5_fn_002b4fd8(u8 *self, s32 extra, s32 count, s32 flags, u8 *fifth, u8 *sixth, u8 *seventh);
void r5_fn_002b5144(u8 *value, u32 extra, u32 count);
void r5_getter_002b51d8(u8 *value, u8 *extra);
void r5_vtable_init_002b5284(u8 *self);
void r5_vtable_init_002b52c8(u8 *self);
void r5_getter_002b53b4(u8 *value, u32 extra2, u32 extra3);
u32 r5_getter_002b5448(u8 *value, s32 extra);
void r5_vtable_init_002b5504(u8 *self);
void r5_fn_002b5588(void);
void r5_fn_002b5610(u32 value, u32 extra);
void r5_fn_002b5688(u8 *self, u32 extra, u32 count);
void r5_fn_002b5740(void);
void r5_fn_002b578c(u32 value);
u32 r5_fn_002b57e0(void);
s32 r5_fn_002b583c(void);
void r5_fn_002b5894(u32 value);
u32 r5_fn_002b58e8(u32 value);
void r5_fn_002b594c(void);
s32 r5_fn_002b5998(u32 value, u32 extra);
void r5_fn_002b5a08(u8 value);
void r5_fn_002b5b04(void);
void r5_vtable_init_002b5bf4(u8 *self);
void r5_fn_002b5c28(s32 value);
void r5_fn_002b5c38(s32 value);
void r5_fn_002b5cb0(void);
void r5_fn_002b5cfc(void);
void r5_vtable_init_002b5d48(s32 value, s32 extra);
void r5_fn_002b5e18(void);
void r5_fn_002b5e24(void);
void r5_vtable_init_002b5e50(u8 *self);
void r5_fn_002b5ed0(u32 value, u32 extra, u8 *third, u8 *fourth, u8 *fifth);
u8 * r5_fn_002b5ef0(u32 value);
void r5_vtable_init_002b5f60(u8 *self, u32 extra);
void r5_fn_002b5fc0(void);
void r5_vtable_init_002b600c(u8 *self);
void r5_vtable_init_002b6064(u8 *self);
void r5_vtable_init_002b60bc(u8 *self, u32 extra);
void r5_fn_002b611c(void);
void r5_fn_002b6168(void);
void r5_fn_002b61b4(void);
void r5_fn_002b6264(void);
void r5_fn_002b6314(void);
void r5_fn_002b6360(void);
void r5_fn_002b63ac(void);
void r5_fn_002b6410(u32 value, u32 extra);
void r5_vtable_init_002b643c(u8 *self);
void r5_vtable_init_002b6484(u8 *self);
void r5_vtable_init_002b64cc(u8 *self);
void r5_vtable_init_002b653c(u8 *self);
void r5_fn_002b657c(u32 extra1, u32 extra2, u32 extra3);
u8 * r5_fn_002b65a8(u32 value, u8 *extra);
u32 r5_getter_002b6648(u32 value, u32 extra, u32 count);
u32 r5_getter_002b6674(u32 value, u32 extra, u32 count, u32 flags);
void r5_fn_002b6744(void);
void r5_fn_002b6750(void);
u32 r5_fn_002b675c(u32 value, u32 extra, u8 *count);
u32 r5_getter_002b6788(u32 value, u32 extra, u32 count, u32 flags);
u32 r5_fn_002b67b8(u32 value, u32 extra, u8 *count, u8 *flags);
u32 r5_getter_002b67e8(u32 value, u32 extra, u32 count, u32 flags);
u32 r5_getter_002b6818(u32 value, u32 extra, u32 count, u32 flags);
void r5_getter_002b6868(u8 *value);
void r5_fn_002b6914(u8 *value);
void r5_getter_002b6964(u32 value, u8 *extra);
void r5_getter_002b69ac(u32 value, u8 *extra, u8 count);
void r5_getter_002b69d8(u32 value, u8 *extra);
void r5_getter_002b6b44(s32 value, u8 *extra, u32 count, u32 flags);
void r5_getter_002b6b9c(u8 *value, u8 *extra);
void r5_fn_002b6c10(u32 value, u8 *extra);
void r5_getter_002b6c2c(u32 value, u8 *extra);
s32 r5_fn_002b6d70(void);
u8 * r5_getter_002b6de0(u32 value, u32 extra, u32 count, u8 *flags, u8 kind, u32 extra6, u32 extra7, u32 extra8, u32 extra9);
u32 r5_fn_002b6f40(u32 value, u32 extra, u32 count, u8 *flags, u32 kind, u8 index);
u32 r5_getter_002b6fcc(u32 value, u32 extra, u32 count, u32 flags, u32 kind, u32 index, u8 size);
void r5_vtable_init_002b70b8(u8 *self);
void r5_vtable_init_002b7110(u8 *self);
void r5_fn_002b716c(void);
void r5_fn_002b71b8(void);
void r5_fn_002b7204(void);
void r5_vtable_init_002b7250(u8 *self);
void r5_fn_002b7298(void);
void r5_fn_002b72e4(void);
void r5_vtable_init_002b73b0(u8 *self);
u32 r5_fn_002b7404(u8 *self, u8 *extra);
void r5_fn_002b7504(void);
u32 r5_fn_002b7550(u8 *self);
void r5_fn_002b757c(u8 *self, u32 extra);
void r5_fn_002b75ac(s32 value, s32 extra);
void r5_fn_002b75e4(void);
void r5_fn_002b75f0(u8 *self);
void r5_fn_002b761c(u8 *self, u32 extra);
void r5_fn_002b7678(u8 *self);
void r5_fn_002b76a4(u8 *self, u32 extra);
void r5_fn_002b7788(u8 *self, u32 extra);
void r5_fn_002b77b8(u8 *self, u32 extra, u32 count);
void r5_fn_002b788c(void);
void r5_fn_002b78d8(void);
s32 r5_fn_002b7924(u32 value);
void r5_fn_002b7984(u32 value, u32 extra);
s32 r5_fn_002b79e8(u8 *self);
u32 r5_fn_002b7ae0(u8 *self);
u32 r5_fn_002b7b20(u8 *self);
u8 * r5_fn_002b7b60(u8 *self);
void r5_fn_002b7bb8(void);
void r5_fn_002b7c10(void);
void r5_fn_002b7c64(void);
void r5_vtable_init_002b7cf8(u8 *self);
u32 r5_fn_002b7e00(u8 *self, u32 extra);
void r5_fn_002b7e30(u8 *self, u32 extra);
u32 r5_fn_002b7e60(u8 *self, u32 extra, u32 count, u32 flags);
void r5_fn_002b7ef8(u8 *self, u8 extra);
void r5_fn_002b7fd8(u8 *self, u32 extra);
void r5_fn_002b8034(u8 *self, u32 extra);
u32 r5_fn_002b8138(u8 *self);
void r5_fn_002b81d4(void);
void r5_fn_002b8220(void);
void r5_fn_002b826c(void);
s32 r5_fn_002b82b8(u32 value);
s32 r5_fn_002b8318(u32 value, u8 extra);
s32 r5_fn_002b8388(u8 *value, u32 extra);
u32 r5_fn_002b8430(u32 value, u8 *other, u8 *third);
void r5_fn_002b84c4(u8 *value, u8 *extra, u8 *count, u32 flags, u32 kind);
u32 r5_fn_002b8608(u8 *self, u32 extra);
void r5_fn_002b8650(void);
void r5_fn_002b869c(void);
void r5_fn_002b86e8(void);
void r5_vtable_init_002b877c(u8 *self);
s32 r5_fn_002b8844(u32 value, u32 extra);
void r5_fn_002b88b4(u8 *self, u32 extra, u32 count, u32 flags);
u32 r5_fn_002b88f4(u8 *self, u32 extra, u32 count);
u32 r5_fn_002b8958(u8 *self, u32 extra, u8 count);
u32 r5_fn_002b8990(u8 *self, u32 extra, u32 count, u8 flags);
u32 r5_fn_002b89d0(u8 *self, u32 extra, u32 count, u8 flags);
u32 r5_fn_002b8a10(u8 *self, u32 extra, u8 count);
u32 r5_fn_002b8a74(u8 *self, u32 extra);
u32 r5_fn_002b8aa4(u8 *self, u32 extra);
u32 r5_fn_002b8ad4(u8 *self, u32 extra, u32 count);
u32 r5_fn_002b8b0c(u8 *self, u32 extra, u32 count);
u32 r5_fn_002b8b44(u8 *self, u32 extra, u32 count);
u32 r5_fn_002b8b7c(u8 *self, u32 extra, u32 count);
void r5_fn_002b8bb4(u8 *self, u32 extra, u32 count);
void r5_fn_002b8bec(u8 *self, u8 extra);
void r5_fn_002b8c1c(u8 *self);
void r5_fn_002b8ccc(void);
void r5_fn_002b8d18(void);
void r5_fn_002b8d8c(void);
void r5_fn_002b8de0(void);
void r5_fn_002b8e2c(void);
void r5_fn_002b8e64(void);
void r5_vtable_init_002b8eb4(u8 *self);
void r5_vtable_init_002b8ef0(u8 *self);
void r5_vtable_init_002b8f2c(u8 *self);
void r5_vtable_init_002b8f44(u8 *self);
void r5_getter_002b8fb8(u8 *value);
void r5_getter_002b901c(u8 *value);
void r5_fn_002b9034(u8 *self);
void r5_vtable_init_002b9240(u8 *self);
void r5_vtable_init_002b9254(u8 *self);
void r5_vtable_init_002b92e4(u8 *self);
void r5_vtable_init_002b9398(u8 *self);
void r5_fn_002b95a8(void);
s32 r5_fn_002b95ec(u8 *self, s32 extra);
void r5_fn_002b96bc(s32 value, s32 extra);
void r5_fn_002b970c(void);
void r5_fn_002b9718(void);
u64 r5_fn_002b9724(void);
u32 r5_fn_002b979c(void);
void r5_fn_002b9820(void);
void r5_fn_002b9864(void);
void r5_fn_002b98a8(void);
void r5_fn_002b98ec(void);
void r5_fn_002b9930(void);
void r5_fn_002b9974(void);
void r5_fn_002b99b8(void);
void r5_fn_002b99fc(void);
void r5_fn_002b9a40(void);
u32 r5_fn_002b9a84(void);
void r5_fn_002b9ad4(void);
void r5_fn_002b9b18(void);
void r5_fn_002b9b5c(void);
void r5_fn_002b9ba0(void);
void r5_fn_002b9be4(void);
void r5_fn_002b9c28(void);
void r5_fn_002b9c6c(void);
void r5_fn_002b9cbc(u8 *value);
void r5_fn_002b9cf8(void);
void r5_fn_002b9d54(void);
void r5_fn_002b9db0(void);
void r5_fn_002b9e0c(void);
void r5_vtable_init_002b9ea0(u8 *self);
void r5_fn_002b9eec(u8 *self, u32 extra, u32 count, u32 flags, u32 kind, u32 index, u32 size, u32 mode);
void r5_fn_002b9f48(void);
void r5_fn_002b9f94(s32 value, s32 extra);
void r5_fn_002b9ff0(void);
void r5_fn_002b9ffc(void);
void r5_fn_002ba090(u32 value, u8 *extra, u32 count, u32 extra4, u32 extra5, u32 extra6, u32 extra7, u32 extra8, u32 extra9);
void r5_fn_002ba178(s32 value, u8 *extra, u32 count, u32 extra4, u32 extra5, u32 extra6, u32 extra7, u32 extra8, u32 extra9);
void r5_fn_002ba3a4(u32 value, u32 extra, s32 count, s32 flags, u8 *kind, u32 index, u32 extra7, u32 extra8, u32 extra9);
void r5_fn_002ba514(s32 value, u32 extra, u32 count, u32 flags, u32 kind);
void r5_fn_002ba53c(u32 value, s32 extra, u8 *count, u32 flags);
void r5_fn_002ba760(s32 value, u32 extra, u32 count);
void r5_fn_002ba778(s32 value, s32 extra, u8 *count, u32 flags, u32 extra5, u32 extra6, u32 extra7, u32 extra8, u32 extra9);
void r5_fn_002ba8b8(s32 value, s32 extra, u8 *count, u32 flags);
void r5_fn_002baa10(u8 *self);
void r5_fn_002baa40(s32 value, u8 *extra);
s32 r5_fn_002baaec(u8 *value);
void r5_getter_002baca0(u8 *value);
void r5_getter_002bad84(s32 value);
void r5_fn_002baee0(s32 value);
void r5_vtable_init_002bb24c(u8 *self, u32 extra);
void r5_vtable_init_002bb30c(u8 *self, u32 extra);
u32 r5_fn_002bb3cc(u32 value, u32 extra);
void r5_getter_002bb590(s32 value);
void r5_vtable_init_002bb6d0(u8 *self);
void r5_getter_002bb704(u8 *value);
void r5_fn_002bb770(u8 *value, s32 extra, u8 *count);
void r5_fn_002bb7d4(u32 value, u32 extra);
void r5_getter_002bb7ec(u8 *value, u8 *extra);
void r5_vtable_init_002bb870(u8 *self);
void r5_vtable_init_002bb8a0(u8 *self);
void r5_vtable_init_002bb8e0(u8 *self);
void r5_fn_002bb924(u32 value, u32 extra2, u32 extra3);
void r5_fn_002bb948(u32 value, u32 extra2, u32 extra3);
void r5_fn_002bb96c(u32 value, u32 extra2, u32 extra3);
void r5_fn_002bb990(u32 value);
void r5_fn_002bb9b4(u32 value);
void r5_getter_002bba0c(u8 *value);
void r5_fn_002bba18(u8 *value);
void r5_fn_002bba3c(u8 *value);
void r5_fn_002bba60(u32 value, u8 *other);
void r5_getter_002bbab8(u8 *self);
void r5_getter_002bbb14(u8 *self);
void r5_fn_002bbb74(s32 value);
void r5_getter_002bbc48(u8 *value, u32 extra, u32 count, u32 flags);
void r5_vtable_init_002bbc8c(u8 *self, u32 extra, u32 count);
void r5_vtable_init_002bbd0c(u8 *self, u32 extra, u32 count);
void r5_getter_002bbd8c(u8 *value, u32 extra, u32 count, u32 flags);
void r5_fn_002bbdd0(u8 *value, u8 *extra);
void r5_getter_002bbe64(u8 *value);
void r5_fn_002bbe70(s32 value);
void r5_fn_002bbe9c(s32 value, u32 extra);
void r5_getter_002bbf0c(u8 *value, u32 extra);
void r5_getter_002bc030(u8 *self);
void r5_getter_002bc090(u8 *value);
void r5_getter_002bc0d8(u8 *value);
void r5_vtable_init_002bc124(u8 *self);
void r5_vtable_init_002bc160(u8 *self);
void r5_vtable_init_002bc194(u8 *self);
void r5_vtable_init_002bc1c8(u8 *self);
void r5_vtable_init_002bc1f8(u8 *self);
void r5_vtable_init_002bc238(u8 *self);
u8 r5_getter_002bc32c(u8 *self, u32 extra, u32 count, u32 flags);
void r5_fn_002bc388(u8 *self);
u32 r5_getter_002bc3e0(u8 *value, u32 extra, u32 count, s8 flags);
void r5_getter_002bc448(u8 *self, u32 extra, u32 count, u32 flags);
u32 r5_getter_002bc4b4(u8 *self, u32 extra, u32 count, u8 flags, u8 *kind);
u32 r5_getter_002bc584(u8 *value, u8 *extra, s8 count);
void r5_getter_002bc5f4(u8 *value);
void r5_getter_002bc618(u8 *value);
u8 * r5_vtable_init_002bc674(u32 value, s32 extra, s32 count);
void r5_getter_002bc764(u8 *self, u32 extra, u32 count, u8 flags, u8 *kind, u32 index);
void r5_fn_002bc880(u32 value, u32 extra, u32 count);
void r5_fn_002bc8d4(u32 value, u32 extra);
void r5_fn_002bc8fc(u32 value, u8 *other);
void r5_fn_002bc93c(u32 value, u8 *other);
void r5_fn_002bc97c(u32 value, u32 extra);
void r5_fn_002bc9a8(u32 value, u32 extra, u8 *third);
void r5_fn_002bc9dc(u32 value);
void r5_fn_002bca14(u32 value, u32 extra, u8 *count, u8 *flags, u8 kind);
void r5_fn_002bca7c(u32 value, u32 extra, u32 count, u8 flags);
void r5_fn_002bcaac(u32 value, u32 extra, u32 count, u8 flags);
void r5_fn_002bcac4(s32 value, s32 extra);
void r5_fn_002bcb08(void);
void r5_fn_002bcb14(void);
void r5_fn_002bcb50(void);
void r5_fn_002bcb5c(void);
void r5_fn_002bcb68(void);
void r5_fn_002bcb84(u32 extra1, u32 extra2, u32 extra3, u32 extra4, u32 extra5);
void r5_fn_002bcbb8(u32 extra1, u32 extra2, u32 extra3, u32 extra4, u32 extra5);
void r5_fn_002bcbf0(u32 value, u8 *other, u8 count);
void r5_fn_002bcc38(u32 value, u32 extra, u8 *third, u8 flags);
void r5_fn_002bcc70(u32 value, u32 extra, u8 *third, u8 flags);
void r5_fn_002bccb8(u32 value, u8 *other, u8 count);
void r5_fn_002bcd00(u32 value, u32 extra, u8 *third, u8 flags);
void r5_fn_002bcd38(u32 value, u32 extra, u8 *third, u8 flags);
void r5_fn_002bcd80(u32 value, u8 extra);
void r5_fn_002bcdc0(u32 value, u32 extra, u8 count);
void r5_fn_002bcdf4(u32 value, u32 extra, u8 count);
void r5_vtable_init_002bce34(u8 *self);
void r5_vtable_init_002bcea4(u8 *self);
void r5_getter_002bcf08(u32 value, u32 extra, u8 *count, u8 *fourth, u8 *fifth, u8 index);
void r5_fn_002bd028(u32 extra1, u32 extra2, u32 extra3, u32 extra4, u32 extra5, u32 extra6);
void r5_fn_002bd060(u32 value, u32 extra, u8 *count, u8 *flags, u8 kind);
void r5_fn_002bd0c4(void);
void r5_fn_002bd0fc(u32 extra1, u32 extra2, u32 extra3, u32 extra4, u32 extra5, u32 extra6);
void r5_fn_002bd130(u32 extra1, u32 extra2, u32 extra3, u32 extra4, u32 extra5);
void r5_fn_002bd164(u32 extra1, u32 extra2, u32 extra3, u32 extra4, u32 extra5, u32 extra6);
void r5_fn_002bd19c(u32 value, u32 extra, u8 *third, u8 flags);
void r5_fn_002bd1e4(u32 extra1, u32 extra2, u32 extra3, u32 extra4, u32 extra5);
void r5_fn_002bd21c(u32 extra1, u32 extra2, u32 extra3, u32 extra4, u32 extra5, u32 extra6);
void r5_fn_002bd264(u32 value, u32 extra, u8 *third, u8 flags);
void r5_fn_002bd2ac(u32 extra1, u32 extra2, u32 extra3, u32 extra4, u32 extra5);
void r5_fn_002bd2e4(u32 extra1, u32 extra2, u32 extra3, u32 extra4, u32 extra5, u32 extra6);
void r5_fn_002bd32c(u32 value, u32 extra, u8 count);
void r5_vtable_init_002bd364(u8 *self);
void r5_fn_002bd434(u8 *value, s32 extra);
void r5_fn_002bd454(u8 *value, s32 extra);
u32 r5_getter_002bd474(u8 *value);
u32 r5_getter_002bd4e8(u8 *value, u8 *other);
u16 r5_getter_002bd5f8(u8 *value);
void r5_getter_002bd610(u8 *value, u32 extra);
void r5_getter_002bd654(u8 *value);
float r5_ret_002bd770(u8 *value);
u32 r5_fn_002bd788(u32 value, u8 *other);
s32 r5_getter_002bd87c(u8 *value, u8 *extra);
void r5_fn_002bd934(u32 value, u8 *other, u8 *third);
u32 r5_getter_002bdab4(u8 *value, s32 extra);
void r5_getter_002bdb48(u8 *value, u32 extra, u32 extra3);
void r5_vtable_init_002bde18(u8 *self, u8 *other);
void r5_vtable_init_002bdeac(u8 *self, u8 *other);
u8 * r5_vtable_init_002bdf40(u8 *self, u32 extra, u8 *count, u32 flags);
void r5_vtable_init_002bdfe0(u8 *self);
void r5_vtable_init_002be0a4(u8 *self);
u8 * r5_vtable_init_002be168(u8 *self, u8 *extra);
void r5_vtable_init_002be1f4(u8 *self);
void r5_fn_002be23c(u8 *value);
void r5_getter_002be2ec(u8 *value, u32 extra);
void r5_getter_002be2f4(u8 *value, u32 extra);
void r5_getter_002be324(u8 *value, s32 extra);
float r5_ret_002be43c(u8 *value, s32 extra);
void r5_getter_002be4a4(u8 *value, s32 extra);
void r5_getter_002be508(u8 *value, u32 extra, s32 count);
void r5_fn_002be540(u8 *value);
u32 r5_fn_002be554(u8 *self, u8 *extra);
u32 r5_fn_002be6e4(u8 *value, u32 extra, s32 count);
u32 r5_fn_002be730(u8 *value, u8 *other, u32 count);
u32 r5_fn_002be7d8(u8 *self, u32 extra);
u32 r5_fn_002be864(u8 *self);
u32 r5_fn_002be87c(u8 *self);
u32 r5_fn_002be894(u8 *self);
s32 r5_getter_002be8b8(u8 *self);
u32 r5_getter_002be8d0(u8 *self);
u32 r5_getter_002be8e8(u8 *self);
u8 r5_fn_002be910(u8 *value, u8 *other, u8 count);
u32 r5_fn_002be964(u8 *value, u8 *other, u32 count);
u8 r5_fn_002be9dc(u8 *value, u8 *other, u16 count);
u8 r5_fn_002bea34(u32 value, u8 *extra, u8 *third);
u8 r5_fn_002bea8c(u8 *value, u8 *other, u32 count);
void r5_fn_002bebac(u32 value);
void r5_fn_002bebd8(void);
void r5_fn_002bec50(void);
void r5_fn_002bec8c(u32 value, u32 extra, u8 *count, u8 *flags);
void r5_fn_002becb8(u8 *self);
s32 r5_fn_002bedec(u8 *value);
void r5_getter_002bee2c(u8 *value);
void r5_getter_002bee7c(u8 *value);
void r5_getter_002beeec(u8 *self);
void r5_getter_002bef5c(u8 *self);
void r5_fn_002bef90(u8 *self);
void r5_fn_002befb8(u8 *self);
u8 r5_fn_002befe0(u8 *self);
void r5_getter_002bf030(u8 *self);
u32 r5_getter_002bf0b4(u8 *value);
u32 r5_getter_002bf1b4(u8 *self);
u32 r5_getter_002bf22c(u8 *self);
void r5_getter_002bf280(u32 value, u8 *extra);
void r5_fn_002bf2c4(u8 *self);
void r5_fn_002bf308(u8 *self);
void r5_fn_002bf324(u8 *self);
void r5_fn_002bf340(void);
void r5_fn_002bf360(u8 *self, u32 extra2);
void r5_getter_002bf384(u32 value, u8 *other);
u8 r5_getter_002bf38c(u32 value, u32 extra, u8 *third, u32 flags, u8 kind);
u32 r5_fn_002bf490(u8 *value, u8 *other, s32 count);
void r5_fn_002bf554(u8 *self, u32 extra2, u32 extra3);
void r5_fn_002bf784(u8 *self);
void r5_getter_002bf7c8(u8 *value);
u32 r5_getter_002bf81c(u8 *self);
u32 r5_getter_002bf8ac(u8 *value);
u32 r5_getter_002bf91c(u8 *value);
u32 r5_fn_002bf9b0(u8 *value, s32 extra, u8 *third, s32 flags);
u32 r5_getter_002bfa98(u8 *value, u8 *extra, s32 count);
u8 r5_getter_002bfddc(u8 *value, u8 *extra);
u32 r5_fn_002bffd4(s32 value, u8 *extra);

/* callees */
u32 callee_00257828(u8 * a0); /* 0x00257828 */
u32 callee_002579ec(u8 * a0); /* 0x002579ec */
u32 callee_00257a78(u8 * a0, u8 * a1); /* 0x00257a78 */
u32 callee_00257ab8(u8 * a0, u8 * a1); /* 0x00257ab8 */
u32 callee_00257ad8(u8 * a0, s32 a1); /* 0x00257ad8 */
u32 callee_00257b5c(u8 * a0); /* 0x00257b5c */
u32 callee_00257b7c(u32 a0, u32 a1); /* 0x00257b7c */
u32 callee_00257c20(u32 a0, u32 a1); /* 0x00257c20 */
u32 callee_00265b3c(u8 * a0, u8 * a1); /* 0x00265b3c */
u32 callee_00265d68(u8 * a0); /* 0x00265d68 */
u32 callee_002692d4(u32 a0, u32 a1); /* 0x002692d4 */
u32 callee_0026ca48(u8 * a0); /* 0x0026ca48 */
u32 callee_0026cb1c(u8 * a0, u32 a1); /* 0x0026cb1c */
u32 callee_0026d71c(u8 * a0); /* 0x0026d71c */
u32 callee_0026d7ec(u8 * a0, u32 a1); /* 0x0026d7ec */
u32 callee_0026de70(u32 a0, u32 a1); /* 0x0026de70 */
u32 callee_002727ec(u8 * a0, s32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7); /* 0x002727ec */
u8 * callee_002728cc(u8 * a0); /* 0x002728cc */
u8 * callee_002728e0(u8 * a0); /* 0x002728e0 */
u32 callee_00272aa0(u32 a0); /* 0x00272aa0 */
u32 callee_00272acc(u8 * a0); /* 0x00272acc */
u32 callee_00272f20(u8 * a0, s32 a1); /* 0x00272f20 */
u32 callee_002740b0(u8 * a0); /* 0x002740b0 */
s32 callee_002741d4(s32 a0, s32 a1); /* 0x002741d4 */
u32 callee_002742d8(u8 * a0, s32 a1); /* 0x002742d8 */
u32 callee_0027a914(u8 * a0, u32 a1); /* 0x0027a914 */
u32 callee_0027f160(u32 a0); /* 0x0027f160 */
u32 callee_00281b1c(u32 a0, u32 a1); /* 0x00281b1c */
u32 callee_00283eec(u32 a0, u32 a1); /* 0x00283eec */
u32 callee_0028e114(u8 * a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5); /* 0x0028e114 */
u32 callee_002911b8(u32 a0, u32 a1); /* 0x002911b8 */
u32 callee_00293a6c(u32 a0, u8 a1); /* 0x00293a6c */
u32 callee_002aa224(u32 a0, s32 a1); /* 0x002aa224 */
u32 callee_002aa2d4(u32 a0, s32 a1); /* 0x002aa2d4 */
u32 callee_002aa4e4(u32 a0, s32 a1); /* 0x002aa4e4 */
u8 * callee_002aacb0(u8 * a0, u32 a1); /* 0x002aacb0 */
u32 callee_002afdf0(s32 a0); /* 0x002afdf0 */
u32 callee_002afdf8(s32 a0, u8 * a1); /* 0x002afdf8 */
u8 callee_002afe04(s32 a0, u8 * a1); /* 0x002afe04 */
u32 callee_002affc0(u32 a0, u32 a1); /* 0x002affc0 */
u8 * callee_002b0090(u8 * a0, s32 a1, s32 a2); /* 0x002b0090 */
u32 callee_002b081c(u8 * a0, u32 a1); /* 0x002b081c */
u32 callee_002b0a44(u32 a0, u32 a1); /* 0x002b0a44 */
u32 callee_002b0b78(s32 a0, s32 a1); /* 0x002b0b78 */
u8 callee_002b0c40(u32 a0, u8 * a1); /* 0x002b0c40 */
u32 callee_002b14cc(u8 * a0, u32 a1); /* 0x002b14cc */
u32 callee_002b1558(s32 a0, s32 a1); /* 0x002b1558 */
u8 callee_002b16f8(u32 a0, u8 * a1); /* 0x002b16f8 */
u32 callee_002b17a4(u32 a0, u32 a1); /* 0x002b17a4 */
u32 callee_002b1a08(u32 a0, u32 a1); /* 0x002b1a08 */
u32 callee_002b1ec8(u8 * a0, u32 a1); /* 0x002b1ec8 */
u32 callee_002b1efc(u32 a0); /* 0x002b1efc */
u32 callee_002b1fe8(s32 a0, s32 a1); /* 0x002b1fe8 */
u8 callee_002b2130(u32 a0, u8 * a1); /* 0x002b2130 */
u32 callee_002b21dc(u32 a0, u32 a1); /* 0x002b21dc */
u32 callee_002b234c(u32 a0, u32 a1); /* 0x002b234c */
u64 callee_002b2a50(u8 * a0); /* 0x002b2a50 */
u32 callee_002b2f7c(u32 a0, s32 a1); /* 0x002b2f7c */
u32 callee_002b3004(u32 a0, s32 a1); /* 0x002b3004 */
u32 callee_002b3054(u32 a0, s32 a1); /* 0x002b3054 */
u32 callee_002b30a4(s32 a0, u32 a1); /* 0x002b30a4 */
u32 callee_002b436c(s32 a0); /* 0x002b436c */
u32 callee_002b43cc(s32 a0); /* 0x002b43cc */
u8 * callee_002b4430(s32 a0, s8 a1); /* 0x002b4430 */
u32 callee_002b5120(u8 * a0, u8 * a1); /* 0x002b5120 */
u32 callee_002b54a4(u8 * a0); /* 0x002b54a4 */
u32 callee_002b5688(u8 * a0, u32 a1, u32 a2); /* 0x002b5688 */
u32 callee_002b5c28(s32 a0); /* 0x002b5c28 */
u32 callee_002b5c38(s32 a0); /* 0x002b5c38 */
u32 callee_002b5d48(s32 a0, s32 a1); /* 0x002b5d48 */
u8 * callee_002b5ef0(u32 a0); /* 0x002b5ef0 */
u32 callee_002b6264(void); /* 0x002b6264 */
u32 callee_002b6314(void); /* 0x002b6314 */
u32 callee_002b6360(void); /* 0x002b6360 */
u32 callee_002b63ac(void); /* 0x002b63ac */
u32 callee_002b6404(u8 * a0); /* 0x002b6404 */
u32 callee_002b6410(u32 a0, u32 a1); /* 0x002b6410 */
u32 callee_002b66a4(s32 a0, s32 a1); /* 0x002b66a4 */
u32 callee_002b6848(u8 * a0); /* 0x002b6848 */
u32 callee_002b6914(u32 a0); /* 0x002b6914 */
u32 callee_002b6b9c(s32 a0, s32 a1); /* 0x002b6b9c */
s32 callee_002b6d70(void); /* 0x002b6d70 */
u8 * callee_002b6de0(u32 a0, u32 a1, u32 a2, s32 a3, u8 a4); /* 0x002b6de0 */
u32 callee_002b7100(u8 * a0); /* 0x002b7100 */
u32 callee_002b7250(u8 * a0); /* 0x002b7250 */
u32 callee_002b7298(void); /* 0x002b7298 */
u32 callee_002b72e4(void); /* 0x002b72e4 */
u32 callee_002b75ac(s32 a0, s32 a1); /* 0x002b75ac */
u32 callee_002b7984(u32 a0, u32 a1); /* 0x002b7984 */
u32 callee_002b7bb8(void); /* 0x002b7bb8 */
u32 callee_002b7c10(void); /* 0x002b7c10 */
u32 callee_002b7e00(u8 * a0, u32 a1); /* 0x002b7e00 */
u32 callee_002b7f54(u8 * a0, u32 a1, u32 a2); /* 0x002b7f54 */
u32 callee_002b7f80(u8 * a0, u32 a1); /* 0x002b7f80 */
u32 callee_002b7fac(u8 * a0, u32 a1); /* 0x002b7fac */
u32 callee_002b7fd8(u8 * a0, u32 a1); /* 0x002b7fd8 */
u32 callee_002b8008(u8 * a0); /* 0x002b8008 */
u32 callee_002b817c(u8 * a0); /* 0x002b817c */
s32 callee_002b8318(u32 a0, u8 a1); /* 0x002b8318 */
u32 callee_002b8430(u32 a0, u8 * a1, u8 * a2); /* 0x002b8430 */
u32 callee_002b8584(u8 * a0); /* 0x002b8584 */
u32 callee_002b8650(void); /* 0x002b8650 */
u32 callee_002b869c(void); /* 0x002b869c */
u32 callee_002b875c(u8 * a0); /* 0x002b875c */
u32 callee_002b8d64(u8 * a0); /* 0x002b8d64 */
u32 callee_002b8d8c(void); /* 0x002b8d8c */
u32 callee_002b8de0(void); /* 0x002b8de0 */
u32 callee_002b9254(u8 * a0); /* 0x002b9254 */
u32 callee_002b92e4(u8 * a0); /* 0x002b92e4 */
u32 callee_002b96bc(s32 a0, s32 a1); /* 0x002b96bc */
u64 callee_002b978c(void); /* 0x002b978c */
u32 callee_002b9c28(void); /* 0x002b9c28 */
u32 callee_002b9f94(s32 a0, s32 a1); /* 0x002b9f94 */
u32 callee_002ba3a4(u32 a0, u32 a1, s32 a2, s32 a3, s32 a4, u32 a5); /* 0x002ba3a4 */
u32 callee_002ba53c(u32 a0, s32 a1, u32 a2, u32 a3); /* 0x002ba53c */
u32 callee_002bad84(s32 a0); /* 0x002bad84 */
u32 callee_002bb30c(u8 * a0, u32 a1); /* 0x002bb30c */
u32 callee_002bb694(u8 * a0); /* 0x002bb694 */
u32 callee_002bb6e0(s32 a0, u32 a1); /* 0x002bb6e0 */
u32 callee_002bb6f0(s32 a0, s32 a1); /* 0x002bb6f0 */
u32 callee_002bb770(s32 a0, s32 a1, s32 a2); /* 0x002bb770 */
u32 callee_002bb7d4(u32 a0, u32 a1); /* 0x002bb7d4 */
u32 callee_002bb7ec(s32 a0, s32 a1); /* 0x002bb7ec */
u32 callee_002bb868(s32 a0); /* 0x002bb868 */
u32 callee_002bba0c(s32 a0); /* 0x002bba0c */
u32 callee_002bbc48(s32 a0, u32 a1, u32 a2, u32 a3); /* 0x002bbc48 */
u32 callee_002bbdd0(s32 a0, s32 a1); /* 0x002bbdd0 */
u32 callee_002bbe64(s32 a0); /* 0x002bbe64 */
u32 callee_002bbe9c(s32 a0, u32 a1); /* 0x002bbe9c */
u32 callee_002bbf20(s32 a0, u8 * a1); /* 0x002bbf20 */
u32 callee_002bbfa0(u32 a0, s32 a1, u8 * a2); /* 0x002bbfa0 */
u32 callee_002bc0d8(s32 a0); /* 0x002bc0d8 */
u32 callee_002bc1c8(u8 * a0); /* 0x002bc1c8 */
u32 callee_002bc228(u8 * a0); /* 0x002bc228 */
u32 callee_002bc5f4(s32 a0); /* 0x002bc5f4 */
u8 * callee_002bc674(u32 a0, s32 a1, s32 a2); /* 0x002bc674 */
u32 callee_002bc880(u32 a0, u32 a1, u32 a2); /* 0x002bc880 */
u32 callee_002bca14(u32 a0, u32 a1, u32 a2, u32 a3, u8 a4); /* 0x002bca14 */
u32 callee_002bcaac(u32 a0, u32 a1, u32 a2, u8 a3); /* 0x002bcaac */
u32 callee_002bcac4(s32 a0, s32 a1); /* 0x002bcac4 */
u32 callee_002bcb50(void); /* 0x002bcb50 */
u32 callee_002bcb5c(void); /* 0x002bcb5c */
u32 callee_002bce64(u8 * a0); /* 0x002bce64 */
u32 callee_002bcea4(u8 * a0); /* 0x002bcea4 */
u32 callee_002bcf08(u32 a0, u32 a1, u32 a2, u8 * a3, u8 * a4, u8 a5); /* 0x002bcf08 */
u32 callee_002bd028(void); /* 0x002bd028 */
u32 callee_002bd060(u32 a0, u32 a1, u32 a2, u32 a3, u8 a4); /* 0x002bd060 */
u32 callee_002bd1e4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4); /* 0x002bd1e4 */
u32 callee_002bd788(u32 a0, u8 * a1); /* 0x002bd788 */
u32 callee_002bd934(u32 a0, u8 * a1, u8 * a2); /* 0x002bd934 */
u32 callee_002bdeac(u8 * a0, u8 * a1); /* 0x002bdeac */
u32 callee_002be204(s32 a0, u32 a1); /* 0x002be204 */
u32 callee_002be20c(s32 a0, u32 a1); /* 0x002be20c */
u32 callee_002be214(s32 a0, u32 a1); /* 0x002be214 */
u32 callee_002be21c(s32 a0, s32 a1); /* 0x002be21c */
u32 callee_002be230(s32 a0); /* 0x002be230 */
u32 callee_002be23c(s32 a0); /* 0x002be23c */
u32 callee_002be2ec(s32 a0, u32 a1); /* 0x002be2ec */
u32 callee_002be2f4(s32 a0, u32 a1); /* 0x002be2f4 */
u32 callee_002be42c(s32 a0); /* 0x002be42c */
u32 callee_002be434(s32 a0); /* 0x002be434 */
u32 callee_002be63c(u8 * a0); /* 0x002be63c */
u32 callee_002be680(u8 * a0); /* 0x002be680 */
u32 callee_002be690(u8 * a0); /* 0x002be690 */
u32 callee_002be6a4(u8 * a0, u32 a1); /* 0x002be6a4 */
u32 callee_002be6b4(u32 a0); /* 0x002be6b4 */
u16 callee_002be6bc(u8 * a0); /* 0x002be6bc */
u8 callee_002be6c8(u8 * a0); /* 0x002be6c8 */
u32 callee_002be6d4(u8 * a0, u32 a1); /* 0x002be6d4 */
u32 callee_002be6dc(u32 a0); /* 0x002be6dc */
u32 callee_002be730(u32 a0, u8 * a1, u32 a2); /* 0x002be730 */
u32 callee_002be864(u8 * a0); /* 0x002be864 */
u32 callee_002be87c(u8 * a0); /* 0x002be87c */
u32 callee_002be894(u8 * a0); /* 0x002be894 */
s32 callee_002be8b8(u8 * a0); /* 0x002be8b8 */
u32 callee_002be8d0(u8 * a0); /* 0x002be8d0 */
u32 callee_002be8e8(u8 * a0); /* 0x002be8e8 */
s32 callee_002be900(u8 * a0); /* 0x002be900 */
u32 callee_002bebac(u32 a0); /* 0x002bebac */
u32 callee_002bec8c(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x002bec8c */
u32 callee_002becb8(u8 * a0); /* 0x002becb8 */
u32 callee_002becdc(u8 * a0); /* 0x002becdc */
u32 callee_002bed6c(u8 * a0); /* 0x002bed6c */
s32 callee_002bedec(s32 a0); /* 0x002bedec */
u32 callee_002bf030(u8 * a0); /* 0x002bf030 */
u32 callee_002bf0b4(s32 a0); /* 0x002bf0b4 */
u32 callee_002bf1b4(u8 * a0); /* 0x002bf1b4 */
u32 callee_002bf22c(u8 * a0); /* 0x002bf22c */
u32 callee_002bf270(s32 a0, u32 a1); /* 0x002bf270 */
u32 callee_002bf324(u8 * a0); /* 0x002bf324 */
u32 callee_002bf490(s32 a0, u8 * a1, s32 a2); /* 0x002bf490 */
u32 callee_002bf5f0(u8 * a0, u8 * a1, s32 a2); /* 0x002bf5f0 */
u32 callee_002bf6e0(u8 * a0, u8 * a1); /* 0x002bf6e0 */
u32 callee_002bf7c8(s32 a0); /* 0x002bf7c8 */
u32 callee_002bf81c(u8 * a0); /* 0x002bf81c */
u32 callee_002bf8ac(s32 a0); /* 0x002bf8ac */
u32 callee_002bf91c(s32 a0); /* 0x002bf91c */
u32 callee_002bf9b0(s32 a0, s32 a1, u8 * a2, s32 a3); /* 0x002bf9b0 */
u8 callee_002bfddc(s32 a0, u32 a1); /* 0x002bfddc */
u32 callee_002cd0f4(s32 a0, u32 a1); /* 0x002cd0f4 */
u8 * callee_002ced48(u8 * a0, s32 a1); /* 0x002ced48 */
u32 callee_002cf1e0(s32 a0); /* 0x002cf1e0 */
u32 callee_002cf54c(void); /* 0x002cf54c */
u32 callee_002cfb00(void); /* 0x002cfb00 */
u32 callee_002cfb5c(u32 a0); /* 0x002cfb5c */
u32 callee_002cfba4(u32 a0); /* 0x002cfba4 */
u32 callee_002cfc14(u32 a0); /* 0x002cfc14 */
u32 callee_002cfc38(u32 a0); /* 0x002cfc38 */
u32 callee_002cfc5c(u32 a0); /* 0x002cfc5c */
u32 callee_002cfcb0(u32 a0, u32 a1); /* 0x002cfcb0 */
u32 callee_002cfe70(void); /* 0x002cfe70 */
u32 callee_002d001c(s32 a0, u32 a1, u8 a2); /* 0x002d001c */
u32 callee_002d0050(s32 a0); /* 0x002d0050 */
u32 callee_002d008c(u8 * a0); /* 0x002d008c */
u32 callee_002ee0e8(u8 * a0); /* 0x002ee0e8 */
u32 callee_00308650(u32 a0, u32 a1); /* 0x00308650 */
u32 callee_00308dc8(u8 * a0); /* 0x00308dc8 */
u32 callee_00308e58(u8 * a0); /* 0x00308e58 */
u32 callee_00309e84(s32 a0, u8 * a1); /* 0x00309e84 */
u32 callee_0030a008(u8 * a0); /* 0x0030a008 */
u32 callee_0030a234(s32 a0); /* 0x0030a234 */
u32 callee_0030a560(s32 a0, s32 a1); /* 0x0030a560 */
u32 callee_0030a6b0(u8 * a0); /* 0x0030a6b0 */
u32 callee_0030a85c(u8 * a0); /* 0x0030a85c */
u32 callee_0030a8dc(u8 * a0); /* 0x0030a8dc */
u32 callee_0030aa48(u32 a0, u32 a1); /* 0x0030aa48 */
u8 * callee_0030ac60(u8 * a0, u32 a1); /* 0x0030ac60 */
u32 callee_0030c29c(s32 a0); /* 0x0030c29c */
s64 callee_0030d148(s32 a0); /* 0x0030d148 */
u32 callee_0031154c(u32 a0, u8 * a1, u32 a2); /* 0x0031154c */
u32 callee_00311b10(s32 a0, u32 a1, u32 a2); /* 0x00311b10 */
u32 callee_00311f40(u32 a0, u8 * a1); /* 0x00311f40 */
u64 callee_00317740(u32 a0, s32 a1, u32 a2); /* 0x00317740 */
s32 callee_0031792c(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x0031792c */
u32 callee_0031796c(u32 a0, u32 a1, u8 a2); /* 0x0031796c */
u32 callee_0031799c(u32 a0); /* 0x0031799c */
u32 callee_00318548(u8 * a0); /* 0x00318548 */
u32 callee_003187a8(u8 * a0, u32 a1); /* 0x003187a8 */
u32 callee_00318820(s32 a0, u32 a1, u32 a2, s32 a3); /* 0x00318820 */
u8 * callee_003197f0(u32 a0, u8 * a1); /* 0x003197f0 */
s32 callee_00319860(u32 a0, s32 a1); /* 0x00319860 */
u32 callee_00319dec(u8 * a0, u32 a1, u32 a2, u32 a3); /* 0x00319dec */
u32 callee_00319e1c(u32 a0); /* 0x00319e1c */
u32 callee_0031a97c(u8 * a0); /* 0x0031a97c */
u32 callee_0031a9f0(u8 * a0); /* 0x0031a9f0 */
s32 callee_0031acc8(void); /* 0x0031acc8 */
float callee_0031afbc(float a0, float a1, u32 a2); /* 0x0031afbc */
u32 callee_0031b7b4(s32 a0, u32 a1); /* 0x0031b7b4 */
u32 callee_0031b878(u8 * a0); /* 0x0031b878 */
u32 callee_0031b9b4(s32 a0, u32 a1); /* 0x0031b9b4 */
u32 callee_0031ba04(s32 a0, u32 a1, u32 a2); /* 0x0031ba04 */
u32 callee_0031ba64(s32 a0, u32 a1); /* 0x0031ba64 */
u32 callee_0031bbac(s32 a0, s32 a1); /* 0x0031bbac */
u32 callee_0031bc10(s32 a0, s32 a1, s32 a2); /* 0x0031bc10 */
u32 callee_0031bd24(u8 * a0, u32 a1); /* 0x0031bd24 */
u32 callee_0031bd74(u8 * a0); /* 0x0031bd74 */
u32 callee_00320d20(s32 a0, u32 a1, u32 a2, u32 a3); /* 0x00320d20 */
u32 callee_00324be8(s32 a0); /* 0x00324be8 */
u32 callee_00324d34(s32 a0); /* 0x00324d34 */
u32 callee_00325798(u32 a0, u8 * a1, u32 a2); /* 0x00325798 */
u32 callee_00325930(u32 a0, u32 a1, u32 a2); /* 0x00325930 */
u32 callee_00325e88(u32 a0, u8 * a1, s32 a2); /* 0x00325e88 */
s32 callee_003274d8(u32 a0, u32 a1); /* 0x003274d8 */
u32 callee_003276f4(s32 a0); /* 0x003276f4 */
u32 callee_00327760(u8 * a0, s32 a1, s32 a2, s32 a3); /* 0x00327760 */
u32 callee_003277d8(s32 a0, u32 a1); /* 0x003277d8 */
u32 callee_00327800(s32 a0, u8 * a1); /* 0x00327800 */
u8 callee_00329e00(void); /* 0x00329e00 */
s32 callee_0032a134(s32 a0); /* 0x0032a134 */
s32 callee_0032a314(u32 a0, s32 a1); /* 0x0032a314 */
s32 callee_0032a6dc(void); /* 0x0032a6dc */
u32 callee_003304b0(s32 a0); /* 0x003304b0 */
u32 callee_003304e0(u32 a0); /* 0x003304e0 */
u32 callee_0033057c(u32 a0); /* 0x0033057c */
u32 callee_003306b4(u32 a0); /* 0x003306b4 */
u32 callee_00330888(s32 a0); /* 0x00330888 */
u32 callee_00330b24(u8 * a0); /* 0x00330b24 */
u32 callee_00330b2c(s32 a0); /* 0x00330b2c */
u32 callee_00330c1c(s32 a0); /* 0x00330c1c */
u32 callee_00331254(s32 a0, u32 a1, u32 a2); /* 0x00331254 */
s32 callee_00331f60(u8 * a0); /* 0x00331f60 */
s32 callee_00331fd8(u8 * a0, u8 * a1); /* 0x00331fd8 */
u8 * callee_00332018(u8 * a0, u32 a1, u32 a2); /* 0x00332018 */
s32 callee_00332170(u8 * a0, u8 * a1, s32 a2); /* 0x00332170 */
u32 callee_0033367c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8); /* 0x0033367c */
u32 callee_00345688(u32 a0); /* 0x00345688 */
s32 callee_003457a0(u32 a0); /* 0x003457a0 */
float callee_00345d7c(float a0); /* 0x00345d7c */
u32 callee_00356edc(u32 a0); /* 0x00356edc */
s32 callee_0035c804(u8 * a0, s32 a1); /* 0x0035c804 */
u32 callee_0035e344(s32 a0); /* 0x0035e344 */
u32 callee_0036061c(u32 a0); /* 0x0036061c */
u32 callee_00360654(s32 a0); /* 0x00360654 */
u64 callee_0036b518(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x0036b518 */
u32 callee_00373bfc(u32 a0); /* 0x00373bfc */
s32 callee_003778c4(u8 * a0, u8 * a1); /* 0x003778c4 */
u8 * callee_003779ac(u8 * a0, u32 a1); /* 0x003779ac */
u8 * callee_00377a50(u8 * a0, u32 a1); /* 0x00377a50 */
u8 * callee_00377b6c(u8 * a0, u8 * a1); /* 0x00377b6c */
u8 * callee_00378830(u8 * a0, u8 * a1, u32 a2); /* 0x00378830 */
u8 * callee_00379ca4(u8 * a0, u8 * a1); /* 0x00379ca4 */
u32 callee_0038142c(s32 a0, u32 a1); /* 0x0038142c */
u8 * callee_003815e0(u8 * a0, u8 * a1); /* 0x003815e0 */
u32 callee_00381eb8(u8 * a0, s32 a1, u32 a2); /* 0x00381eb8 */
u32 callee_00382fb0(u32 a0, u32 a1, u32 a2); /* 0x00382fb0 */
u32 callee_0038996c(u8 * a0, u8 * a1, u32 a2, u32 a3); /* 0x0038996c */
u32 callee_0038a380(u32 a0, u32 a1, u32 a2); /* 0x0038a380 */
u32 callee_0038fcd8(u8 * a0, s32 a1, u32 a2); /* 0x0038fcd8 */
u32 callee_003abf30(u8 * a0); /* 0x003abf30 */
u32 callee_003fcad4(u8 * a0, s32 a1, s32 a2, u32 a3); /* 0x003fcad4 */
u32 callee_004160c4(s32 a0); /* 0x004160c4 */
u32 callee_004161b8(s32 a0); /* 0x004161b8 */
u32 callee_0041621c(u8 * a0, u32 a1); /* 0x0041621c */
u32 callee_004162d4(u8 * a0); /* 0x004162d4 */
u32 callee_00427f24(s32 a0, s32 a1, u32 a2); /* 0x00427f24 */
s32 callee_00433a54(s32 a0, s32 a1, s32 a2); /* 0x00433a54 */
u32 callee_00433ad4(u8 * a0, u8 a1); /* 0x00433ad4 */
u32 callee_00433b00(u8 * a0, s16 a1); /* 0x00433b00 */
u32 callee_00433b5c(u8 * a0, s32 a1); /* 0x00433b5c */
u32 callee_00433bb4(u8 * a0, u32 a1, u32 a2, s32 a3); /* 0x00433bb4 */
u32 callee_00433c38(u8 * a0, u8 a1); /* 0x00433c38 */
u32 callee_00433c64(u8 * a0, u32 a1); /* 0x00433c64 */
u32 callee_00433cc0(u8 * a0, u32 a1); /* 0x00433cc0 */
u32 callee_00433d18(u8 * a0, u32 a1, u32 a2, u32 a3); /* 0x00433d18 */
s32 callee_00435af8(u8 * a0); /* 0x00435af8 */
u32 callee_00435bb4(u8 * a0); /* 0x00435bb4 */
u64 callee_00435c2c(u8 * a0); /* 0x00435c2c */
u8 callee_00435cd8(u8 * a0); /* 0x00435cd8 */
u32 callee_00435d94(u8 * a0); /* 0x00435d94 */
u64 callee_00435e0c(u8 * a0); /* 0x00435e0c */
u32 callee_00437acc(s32 a0, s32 a1, u32 a2); /* 0x00437acc */
u32 callee_00437bb8(u8 * a0, u8 * a1, u32 a2); /* 0x00437bb8 */
u32 callee_00438050(u8 * a0); /* 0x00438050 */
u32 callee_00438080(u8 * a0); /* 0x00438080 */
u32 callee_0043846c(u8 * a0); /* 0x0043846c */
u32 callee_0043847c(u8 * a0); /* 0x0043847c */
u32 callee_00438624(u8 * a0); /* 0x00438624 */
u32 callee_00438840(s32 a0, s32 a1, u32 a2); /* 0x00438840 */
u32 callee_00438898(u8 * a0, u8 * a1, u8 * a2); /* 0x00438898 */

#endif /* R5_2B_H */
