#ifndef R5_29_H
#define R5_29_H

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

typedef struct R5Obj_0029002c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_24[0x20];
    u32 field_24;
} R5Obj_0029002c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029002c_self, field_00) == 0x0, "R5Obj_0029002c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029002c_self, field_24) == 0x24, "R5Obj_0029002c_self field_24");
#endif

typedef struct R5Obj_00290074_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_24[0x20];
    u32 field_24;
} R5Obj_00290074_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290074_self, field_00) == 0x0, "R5Obj_00290074_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290074_self, field_24) == 0x24, "R5Obj_00290074_self field_24");
#endif

typedef struct R5Obj_0029025c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029025c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029025c_self, field_00) == 0x0, "R5Obj_0029025c_self field_00");
#endif

typedef struct R5Obj_002902a0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002902a0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002902a0_self, field_00) == 0x0, "R5Obj_002902a0_self field_00");
#endif

typedef struct R5Obj_002902e4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002902e4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002902e4_self, field_00) == 0x0, "R5Obj_002902e4_self field_00");
#endif

typedef struct R5Obj_00290498_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u32 field_20;
} R5Obj_00290498_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290498_self, field_00) == 0x0, "R5Obj_00290498_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290498_self, field_14) == 0x14, "R5Obj_00290498_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290498_self, field_18) == 0x18, "R5Obj_00290498_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290498_self, field_1c) == 0x1c, "R5Obj_00290498_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290498_self, field_20) == 0x20, "R5Obj_00290498_self field_20");
#endif

typedef struct R5Obj_00290564_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u32 field_20;
} R5Obj_00290564_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290564_self, field_00) == 0x0, "R5Obj_00290564_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290564_self, field_14) == 0x14, "R5Obj_00290564_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290564_self, field_18) == 0x18, "R5Obj_00290564_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290564_self, field_1c) == 0x1c, "R5Obj_00290564_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290564_self, field_20) == 0x20, "R5Obj_00290564_self field_20");
#endif

typedef struct R5Obj_00290630_extra {
    u8 pad_14[0x14];
    s32 field_14;
    u8 pad_1c[0x4];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_1c;
    u32 field_20;
} R5Obj_00290630_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290630_extra, field_14) == 0x14, "R5Obj_00290630_extra field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290630_extra, field_1c) == 0x1c, "R5Obj_00290630_extra field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290630_extra, field_20) == 0x20, "R5Obj_00290630_extra field_20");
#endif

typedef struct R5Obj_00290630_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u32 field_20;
} R5Obj_00290630_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290630_self, field_00) == 0x0, "R5Obj_00290630_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290630_self, field_14) == 0x14, "R5Obj_00290630_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290630_self, field_18) == 0x18, "R5Obj_00290630_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290630_self, field_1c) == 0x1c, "R5Obj_00290630_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290630_self, field_20) == 0x20, "R5Obj_00290630_self field_20");
#endif

typedef struct R5Obj_002906c4_extra {
    u8 pad_14[0x14];
    s32 field_14;
    u8 pad_1c[0x4];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_1c;
    u32 field_20;
} R5Obj_002906c4_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002906c4_extra, field_14) == 0x14, "R5Obj_002906c4_extra field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002906c4_extra, field_1c) == 0x1c, "R5Obj_002906c4_extra field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002906c4_extra, field_20) == 0x20, "R5Obj_002906c4_extra field_20");
#endif

typedef struct R5Obj_002906c4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u32 field_20;
} R5Obj_002906c4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002906c4_self, field_00) == 0x0, "R5Obj_002906c4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002906c4_self, field_14) == 0x14, "R5Obj_002906c4_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002906c4_self, field_18) == 0x18, "R5Obj_002906c4_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002906c4_self, field_1c) == 0x1c, "R5Obj_002906c4_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002906c4_self, field_20) == 0x20, "R5Obj_002906c4_self field_20");
#endif

typedef struct R5Obj_00290758_extra {
    u8 pad_14[0x14];
    s32 field_14;
    u8 pad_1c[0x4];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_1c;
    u32 field_20;
} R5Obj_00290758_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290758_extra, field_14) == 0x14, "R5Obj_00290758_extra field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290758_extra, field_1c) == 0x1c, "R5Obj_00290758_extra field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290758_extra, field_20) == 0x20, "R5Obj_00290758_extra field_20");
#endif

typedef struct R5Obj_00290758_value {
    u8 pad_14[0x14];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_14;
    s32 field_18;
    s32 field_1c;
    u32 field_20;
} R5Obj_00290758_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290758_value, field_14) == 0x14, "R5Obj_00290758_value field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290758_value, field_18) == 0x18, "R5Obj_00290758_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290758_value, field_1c) == 0x1c, "R5Obj_00290758_value field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290758_value, field_20) == 0x20, "R5Obj_00290758_value field_20");
#endif

typedef struct R5Obj_002907f0_value {
    u8 pad_14[0x14];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_14;
    u32 field_18;
    u32 field_1c;
    u32 field_20;
} R5Obj_002907f0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002907f0_value, field_14) == 0x14, "R5Obj_002907f0_value field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002907f0_value, field_18) == 0x18, "R5Obj_002907f0_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002907f0_value, field_1c) == 0x1c, "R5Obj_002907f0_value field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002907f0_value, field_20) == 0x20, "R5Obj_002907f0_value field_20");
#endif

typedef struct R5Obj_002908a8_value {
    u8 pad_1c[0x1c];
    u32 field_1c;
} R5Obj_002908a8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002908a8_value, field_1c) == 0x1c, "R5Obj_002908a8_value field_1c");
#endif

typedef struct R5Obj_002908dc_extra {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_002908dc_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002908dc_extra, field_14) == 0x14, "R5Obj_002908dc_extra field_14");
#endif

typedef struct R5Obj_00290928_value {
    u8 pad_14[0x14];
    s32 field_14;
    u8 pad_1c[0x4];
    u32 field_1c;
} R5Obj_00290928_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290928_value, field_14) == 0x14, "R5Obj_00290928_value field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290928_value, field_1c) == 0x1c, "R5Obj_00290928_value field_1c");
#endif

typedef struct R5Obj_00290948_value {
    u8 pad_14[0x14];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_14;
    u32 field_18;
    u32 field_1c;
    u32 field_20;
} R5Obj_00290948_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290948_value, field_14) == 0x14, "R5Obj_00290948_value field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290948_value, field_18) == 0x18, "R5Obj_00290948_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290948_value, field_1c) == 0x1c, "R5Obj_00290948_value field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290948_value, field_20) == 0x20, "R5Obj_00290948_value field_20");
#endif

typedef struct R5Obj_00290a28_value {
    u8 pad_14[0x14];
    s32 field_14;
    u32 field_18;
    s32 field_1c;
} R5Obj_00290a28_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290a28_value, field_14) == 0x14, "R5Obj_00290a28_value field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290a28_value, field_18) == 0x18, "R5Obj_00290a28_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290a28_value, field_1c) == 0x1c, "R5Obj_00290a28_value field_1c");
#endif

typedef struct R5Obj_00290b90_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00290b90_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290b90_third, field_00) == 0x0, "R5Obj_00290b90_third field_00");
#endif

typedef struct R5Obj_00290b90_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00290b90_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290b90_value, field_14) == 0x14, "R5Obj_00290b90_value field_14");
#endif

typedef struct R5Obj_00290be8_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00290be8_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290be8_other, field_00) == 0x0, "R5Obj_00290be8_other field_00");
#endif

typedef struct R5Obj_00290be8_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00290be8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00290be8_value, field_14) == 0x14, "R5Obj_00290be8_value field_14");
#endif

typedef struct R5Obj_00291378_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00291378_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00291378_fourth, field_00) == 0x0, "R5Obj_00291378_fourth field_00");
#endif

typedef struct R5Obj_00291378_self {
    s32 field_00;
} R5Obj_00291378_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00291378_self, field_00) == 0x0, "R5Obj_00291378_self field_00");
#endif

typedef struct R5Obj_002914b8_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002914b8_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002914b8_fourth, field_00) == 0x0, "R5Obj_002914b8_fourth field_00");
#endif

typedef struct R5Obj_002914b8_self {
    s32 field_00;
} R5Obj_002914b8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002914b8_self, field_00) == 0x0, "R5Obj_002914b8_self field_00");
#endif

typedef struct R5Obj_0029163c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
} R5Obj_0029163c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029163c_self, field_00) == 0x0, "R5Obj_0029163c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029163c_self, field_14) == 0x14, "R5Obj_0029163c_self field_14");
#endif

typedef struct R5Obj_00291680_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
} R5Obj_00291680_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00291680_self, field_00) == 0x0, "R5Obj_00291680_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00291680_self, field_14) == 0x14, "R5Obj_00291680_self field_14");
#endif

typedef struct R5Obj_002916c4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
} R5Obj_002916c4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002916c4_self, field_00) == 0x0, "R5Obj_002916c4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002916c4_self, field_14) == 0x14, "R5Obj_002916c4_self field_14");
#endif

typedef struct R5Obj_00291718_extra {
    u8 pad_14[0x14];
    u32 field_14;
    u8 pad_1c[0x4];
    s32 field_1c;
} R5Obj_00291718_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00291718_extra, field_14) == 0x14, "R5Obj_00291718_extra field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00291718_extra, field_1c) == 0x1c, "R5Obj_00291718_extra field_1c");
#endif

typedef struct R5Obj_00291718_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00291718_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00291718_self, field_00) == 0x0, "R5Obj_00291718_self field_00");
#endif

typedef struct R5Obj_00291a6c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u8 field_14;
} R5Obj_00291a6c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00291a6c_self, field_00) == 0x0, "R5Obj_00291a6c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00291a6c_self, field_14) == 0x14, "R5Obj_00291a6c_self field_14");
#endif

typedef struct R5Obj_00291aac_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u8 field_14;
} R5Obj_00291aac_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00291aac_self, field_00) == 0x0, "R5Obj_00291aac_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00291aac_self, field_14) == 0x14, "R5Obj_00291aac_self field_14");
#endif

typedef struct R5Obj_00291aec_extra {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_00291aec_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00291aec_extra, field_14) == 0x14, "R5Obj_00291aec_extra field_14");
#endif

typedef struct R5Obj_00291aec_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u8 field_14;
} R5Obj_00291aec_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00291aec_self, field_00) == 0x0, "R5Obj_00291aec_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00291aec_self, field_14) == 0x14, "R5Obj_00291aec_self field_14");
#endif

typedef struct R5Obj_00291b30_extra {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_00291b30_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00291b30_extra, field_14) == 0x14, "R5Obj_00291b30_extra field_14");
#endif

typedef struct R5Obj_00291b30_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u8 field_14;
} R5Obj_00291b30_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00291b30_self, field_00) == 0x0, "R5Obj_00291b30_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00291b30_self, field_14) == 0x14, "R5Obj_00291b30_self field_14");
#endif

typedef struct R5Obj_00291b74_extra {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_00291b74_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00291b74_extra, field_14) == 0x14, "R5Obj_00291b74_extra field_14");
#endif

typedef struct R5Obj_00291b74_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_00291b74_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00291b74_value, field_14) == 0x14, "R5Obj_00291b74_value field_14");
#endif

typedef struct R5Obj_00291c2c_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_00291c2c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00291c2c_value, field_14) == 0x14, "R5Obj_00291c2c_value field_14");
#endif

typedef struct R5Obj_00291c3c_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_00291c3c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00291c3c_value, field_14) == 0x14, "R5Obj_00291c3c_value field_14");
#endif

typedef struct R5Obj_00291c58_self {
    s32 field_00;
} R5Obj_00291c58_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00291c58_self, field_00) == 0x0, "R5Obj_00291c58_self field_00");
#endif

typedef struct R5Obj_00291ca8_self {
    s32 field_00;
} R5Obj_00291ca8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00291ca8_self, field_00) == 0x0, "R5Obj_00291ca8_self field_00");
#endif

typedef struct R5Obj_00291f7c_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00291f7c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00291f7c_fourth, field_00) == 0x0, "R5Obj_00291f7c_fourth field_00");
#endif

typedef struct R5Obj_0029200c_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029200c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029200c_other, field_00) == 0x0, "R5Obj_0029200c_other field_00");
#endif

typedef struct R5Obj_0029200c_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_0029200c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029200c_value, field_14) == 0x14, "R5Obj_0029200c_value field_14");
#endif

typedef struct R5Obj_00292120_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00292120_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00292120_third, field_00) == 0x0, "R5Obj_00292120_third field_00");
#endif

typedef struct R5Obj_00292194_extra {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_00292194_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00292194_extra, field_14) == 0x14, "R5Obj_00292194_extra field_14");
#endif

typedef struct R5Obj_002922d0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002922d0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002922d0_self, field_00) == 0x0, "R5Obj_002922d0_self field_00");
#endif

typedef struct R5Obj_0029231c_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029231c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029231c_fourth, field_00) == 0x0, "R5Obj_0029231c_fourth field_00");
#endif

typedef struct R5Obj_0029231c_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_0029231c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029231c_value, field_14) == 0x14, "R5Obj_0029231c_value field_14");
#endif

typedef struct R5Obj_0029239c_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029239c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029239c_fourth, field_00) == 0x0, "R5Obj_0029239c_fourth field_00");
#endif

typedef struct R5Obj_0029239c_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_0029239c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029239c_value, field_14) == 0x14, "R5Obj_0029239c_value field_14");
#endif

typedef struct R5Obj_0029241c_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029241c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029241c_fourth, field_00) == 0x0, "R5Obj_0029241c_fourth field_00");
#endif

typedef struct R5Obj_0029241c_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_0029241c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029241c_value, field_14) == 0x14, "R5Obj_0029241c_value field_14");
#endif

typedef struct R5Obj_002924a0_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002924a0_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002924a0_fourth, field_00) == 0x0, "R5Obj_002924a0_fourth field_00");
#endif

typedef struct R5Obj_002924a0_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_002924a0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002924a0_value, field_14) == 0x14, "R5Obj_002924a0_value field_14");
#endif

typedef struct R5Obj_00292560_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00292560_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00292560_fourth, field_00) == 0x0, "R5Obj_00292560_fourth field_00");
#endif

typedef struct R5Obj_00292560_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_00292560_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00292560_value, field_14) == 0x14, "R5Obj_00292560_value field_14");
#endif

typedef struct R5Obj_0029261c_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029261c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029261c_fourth, field_00) == 0x0, "R5Obj_0029261c_fourth field_00");
#endif

typedef struct R5Obj_0029261c_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_0029261c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029261c_value, field_14) == 0x14, "R5Obj_0029261c_value field_14");
#endif

typedef struct R5Obj_002926b8_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002926b8_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002926b8_fourth, field_00) == 0x0, "R5Obj_002926b8_fourth field_00");
#endif

typedef struct R5Obj_002926b8_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_002926b8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002926b8_value, field_14) == 0x14, "R5Obj_002926b8_value field_14");
#endif

typedef struct R5Obj_0029273c_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029273c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029273c_fourth, field_00) == 0x0, "R5Obj_0029273c_fourth field_00");
#endif

typedef struct R5Obj_0029273c_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_0029273c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029273c_value, field_14) == 0x14, "R5Obj_0029273c_value field_14");
#endif

typedef struct R5Obj_002927c0_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002927c0_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002927c0_fourth, field_00) == 0x0, "R5Obj_002927c0_fourth field_00");
#endif

typedef struct R5Obj_002927c0_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_002927c0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002927c0_value, field_14) == 0x14, "R5Obj_002927c0_value field_14");
#endif

typedef struct R5Obj_00292840_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00292840_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00292840_fourth, field_00) == 0x0, "R5Obj_00292840_fourth field_00");
#endif

typedef struct R5Obj_00292840_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_00292840_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00292840_value, field_14) == 0x14, "R5Obj_00292840_value field_14");
#endif

typedef struct R5Obj_002928c4_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002928c4_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002928c4_fourth, field_00) == 0x0, "R5Obj_002928c4_fourth field_00");
#endif

typedef struct R5Obj_002928c4_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_002928c4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002928c4_value, field_14) == 0x14, "R5Obj_002928c4_value field_14");
#endif

typedef struct R5Obj_00292944_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00292944_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00292944_fourth, field_00) == 0x0, "R5Obj_00292944_fourth field_00");
#endif

typedef struct R5Obj_00292944_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_00292944_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00292944_value, field_14) == 0x14, "R5Obj_00292944_value field_14");
#endif

typedef struct R5Obj_002929c8_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_002929c8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002929c8_value, field_14) == 0x14, "R5Obj_002929c8_value field_14");
#endif

typedef struct R5Obj_00292a10_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_00292a10_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00292a10_value, field_14) == 0x14, "R5Obj_00292a10_value field_14");
#endif

typedef struct R5Obj_00292a58_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_00292a58_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00292a58_value, field_14) == 0x14, "R5Obj_00292a58_value field_14");
#endif

typedef struct R5Obj_00292aa0_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_00292aa0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00292aa0_value, field_14) == 0x14, "R5Obj_00292aa0_value field_14");
#endif

typedef struct R5Obj_00292af8_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_00292af8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00292af8_value, field_14) == 0x14, "R5Obj_00292af8_value field_14");
#endif

typedef struct R5Obj_00292b50_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_00292b50_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00292b50_value, field_14) == 0x14, "R5Obj_00292b50_value field_14");
#endif

typedef struct R5Obj_00292ba4_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_00292ba4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00292ba4_value, field_14) == 0x14, "R5Obj_00292ba4_value field_14");
#endif

typedef struct R5Obj_00292bf8_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00292bf8_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00292bf8_fourth, field_00) == 0x0, "R5Obj_00292bf8_fourth field_00");
#endif

typedef struct R5Obj_00292bf8_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_00292bf8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00292bf8_value, field_14) == 0x14, "R5Obj_00292bf8_value field_14");
#endif

typedef struct R5Obj_00292c78_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00292c78_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00292c78_fourth, field_00) == 0x0, "R5Obj_00292c78_fourth field_00");
#endif

typedef struct R5Obj_00292c78_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_00292c78_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00292c78_value, field_14) == 0x14, "R5Obj_00292c78_value field_14");
#endif

typedef struct R5Obj_00292cf8_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00292cf8_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00292cf8_fourth, field_00) == 0x0, "R5Obj_00292cf8_fourth field_00");
#endif

typedef struct R5Obj_00292cf8_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_00292cf8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00292cf8_value, field_14) == 0x14, "R5Obj_00292cf8_value field_14");
#endif

typedef struct R5Obj_00292d78_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00292d78_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00292d78_fourth, field_00) == 0x0, "R5Obj_00292d78_fourth field_00");
#endif

typedef struct R5Obj_00292d78_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_00292d78_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00292d78_value, field_14) == 0x14, "R5Obj_00292d78_value field_14");
#endif

typedef struct R5Obj_00292df8_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00292df8_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00292df8_fourth, field_00) == 0x0, "R5Obj_00292df8_fourth field_00");
#endif

typedef struct R5Obj_00292df8_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_00292df8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00292df8_value, field_14) == 0x14, "R5Obj_00292df8_value field_14");
#endif

typedef struct R5Obj_00292e78_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_00292e78_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00292e78_value, field_14) == 0x14, "R5Obj_00292e78_value field_14");
#endif

typedef struct R5Obj_0029306c_extra {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_0029306c_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029306c_extra, field_14) == 0x14, "R5Obj_0029306c_extra field_14");
#endif

typedef struct R5Obj_00293108_other {
    s32 field_00;
} R5Obj_00293108_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00293108_other, field_00) == 0x0, "R5Obj_00293108_other field_00");
#endif

typedef struct R5Obj_0029318c_value {
    u8 pad_14[0x14];
    void * field_14;
} R5Obj_0029318c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029318c_value, field_14) == 0x14, "R5Obj_0029318c_value field_14");
#endif

typedef struct R5Obj_002931b4_other {
    s32 field_00;
} R5Obj_002931b4_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002931b4_other, field_00) == 0x0, "R5Obj_002931b4_other field_00");
#endif

typedef struct R5Obj_002931b4_self {
    s32 field_00;
} R5Obj_002931b4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002931b4_self, field_00) == 0x0, "R5Obj_002931b4_self field_00");
#endif

typedef struct R5Obj_00293260_value {
    u8 pad_14[0x14];
    void * field_14;
} R5Obj_00293260_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00293260_value, field_14) == 0x14, "R5Obj_00293260_value field_14");
#endif

typedef struct R5Obj_0029328c_other {
    s32 field_00;
} R5Obj_0029328c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029328c_other, field_00) == 0x0, "R5Obj_0029328c_other field_00");
#endif

typedef struct R5Obj_0029328c_self {
    s32 field_00;
} R5Obj_0029328c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029328c_self, field_00) == 0x0, "R5Obj_0029328c_self field_00");
#endif

typedef struct R5Obj_0029337c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u8 field_14;
} R5Obj_0029337c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029337c_self, field_00) == 0x0, "R5Obj_0029337c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029337c_self, field_14) == 0x14, "R5Obj_0029337c_self field_14");
#endif

typedef struct R5Obj_002933fc_extra {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002933fc_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002933fc_extra, field_14) == 0x14, "R5Obj_002933fc_extra field_14");
#endif

typedef struct R5Obj_002933fc_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u8 field_14;
} R5Obj_002933fc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002933fc_self, field_00) == 0x0, "R5Obj_002933fc_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002933fc_self, field_14) == 0x14, "R5Obj_002933fc_self field_14");
#endif

typedef struct R5Obj_00293440_extra {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_00293440_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00293440_extra, field_14) == 0x14, "R5Obj_00293440_extra field_14");
#endif

typedef struct R5Obj_00293440_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u8 field_14;
} R5Obj_00293440_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00293440_self, field_00) == 0x0, "R5Obj_00293440_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00293440_self, field_14) == 0x14, "R5Obj_00293440_self field_14");
#endif

typedef struct R5Obj_00293484_extra {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_00293484_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00293484_extra, field_14) == 0x14, "R5Obj_00293484_extra field_14");
#endif

typedef struct R5Obj_00293484_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_00293484_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00293484_value, field_14) == 0x14, "R5Obj_00293484_value field_14");
#endif

typedef struct R5Obj_00293524_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_00293524_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00293524_value, field_14) == 0x14, "R5Obj_00293524_value field_14");
#endif

typedef struct R5Obj_00293534_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_00293534_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00293534_value, field_14) == 0x14, "R5Obj_00293534_value field_14");
#endif

typedef struct R5Obj_00293578_self {
    s32 field_00;
} R5Obj_00293578_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00293578_self, field_00) == 0x0, "R5Obj_00293578_self field_00");
#endif

typedef struct R5Obj_002935c8_self {
    s32 field_00;
} R5Obj_002935c8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002935c8_self, field_00) == 0x0, "R5Obj_002935c8_self field_00");
#endif

typedef struct R5Obj_002936e0_extra {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_002936e0_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002936e0_extra, field_14) == 0x14, "R5Obj_002936e0_extra field_14");
#endif

typedef struct R5Obj_00293728_extra {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_00293728_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00293728_extra, field_14) == 0x14, "R5Obj_00293728_extra field_14");
#endif

typedef struct R5Obj_00293790_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00293790_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00293790_other, field_00) == 0x0, "R5Obj_00293790_other field_00");
#endif

typedef struct R5Obj_00293790_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_00293790_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00293790_value, field_14) == 0x14, "R5Obj_00293790_value field_14");
#endif

typedef struct R5Obj_002938d4_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002938d4_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002938d4_fourth, field_00) == 0x0, "R5Obj_002938d4_fourth field_00");
#endif

typedef struct R5Obj_002939a0_other {
    s32 field_00;
} R5Obj_002939a0_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002939a0_other, field_00) == 0x0, "R5Obj_002939a0_other field_00");
#endif

typedef struct R5Obj_00293acc_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00293acc_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00293acc_third, field_00) == 0x0, "R5Obj_00293acc_third field_00");
#endif

typedef struct R5Obj_00293b40_extra {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_00293b40_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00293b40_extra, field_14) == 0x14, "R5Obj_00293b40_extra field_14");
#endif

typedef struct R5Obj_00293c70_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00293c70_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00293c70_fourth, field_00) == 0x0, "R5Obj_00293c70_fourth field_00");
#endif

typedef struct R5Obj_00293c70_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_00293c70_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00293c70_value, field_14) == 0x14, "R5Obj_00293c70_value field_14");
#endif

typedef struct R5Obj_00293cf8_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00293cf8_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00293cf8_fourth, field_00) == 0x0, "R5Obj_00293cf8_fourth field_00");
#endif

typedef struct R5Obj_00293cf8_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_00293cf8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00293cf8_value, field_14) == 0x14, "R5Obj_00293cf8_value field_14");
#endif

typedef struct R5Obj_00293d80_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_00293d80_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00293d80_value, field_14) == 0x14, "R5Obj_00293d80_value field_14");
#endif

typedef struct R5Obj_00293dc8_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00293dc8_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00293dc8_fourth, field_00) == 0x0, "R5Obj_00293dc8_fourth field_00");
#endif

typedef struct R5Obj_00293dc8_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_00293dc8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00293dc8_value, field_14) == 0x14, "R5Obj_00293dc8_value field_14");
#endif

typedef struct R5Obj_00293e4c_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00293e4c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00293e4c_fourth, field_00) == 0x0, "R5Obj_00293e4c_fourth field_00");
#endif

typedef struct R5Obj_00293e4c_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_00293e4c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00293e4c_value, field_14) == 0x14, "R5Obj_00293e4c_value field_14");
#endif

typedef struct R5Obj_00293ed0_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00293ed0_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00293ed0_fourth, field_00) == 0x0, "R5Obj_00293ed0_fourth field_00");
#endif

typedef struct R5Obj_00293ed0_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_00293ed0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00293ed0_value, field_14) == 0x14, "R5Obj_00293ed0_value field_14");
#endif

typedef struct R5Obj_00293f54_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_00293f54_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00293f54_value, field_14) == 0x14, "R5Obj_00293f54_value field_14");
#endif

typedef struct R5Obj_00293fac_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00293fac_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00293fac_self, field_00) == 0x0, "R5Obj_00293fac_self field_00");
#endif

typedef struct R5Obj_00294194_other {
    s32 field_00;
} R5Obj_00294194_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00294194_other, field_00) == 0x0, "R5Obj_00294194_other field_00");
#endif

typedef struct R5Obj_00294250_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00294250_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00294250_self, field_00) == 0x0, "R5Obj_00294250_self field_00");
#endif

typedef struct R5Obj_002942e4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002942e4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002942e4_self, field_00) == 0x0, "R5Obj_002942e4_self field_00");
#endif

typedef struct R5Obj_002943f0_extra {
    u8 pad_14[0x14];
    s32 field_14;
    s32 field_18;
} R5Obj_002943f0_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002943f0_extra, field_14) == 0x14, "R5Obj_002943f0_extra field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002943f0_extra, field_18) == 0x18, "R5Obj_002943f0_extra field_18");
#endif

typedef struct R5Obj_0029455c_other {
    s32 field_00;
} R5Obj_0029455c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029455c_other, field_00) == 0x0, "R5Obj_0029455c_other field_00");
#endif

typedef struct R5Obj_002946f4_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_002946f4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002946f4_value, field_14) == 0x14, "R5Obj_002946f4_value field_14");
#endif

typedef struct R5Obj_002947ec_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u8 field_20;
} R5Obj_002947ec_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002947ec_self, field_00) == 0x0, "R5Obj_002947ec_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002947ec_self, field_14) == 0x14, "R5Obj_002947ec_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002947ec_self, field_18) == 0x18, "R5Obj_002947ec_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002947ec_self, field_1c) == 0x1c, "R5Obj_002947ec_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002947ec_self, field_20) == 0x20, "R5Obj_002947ec_self field_20");
#endif

typedef struct R5Obj_002948b4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
    u32 field_18;
    u32 field_1c;
} R5Obj_002948b4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002948b4_self, field_00) == 0x0, "R5Obj_002948b4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002948b4_self, field_14) == 0x14, "R5Obj_002948b4_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002948b4_self, field_18) == 0x18, "R5Obj_002948b4_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002948b4_self, field_1c) == 0x1c, "R5Obj_002948b4_self field_1c");
#endif

typedef struct R5Obj_0029493c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
    u32 field_18;
    u32 field_1c;
} R5Obj_0029493c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029493c_self, field_00) == 0x0, "R5Obj_0029493c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029493c_self, field_14) == 0x14, "R5Obj_0029493c_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029493c_self, field_18) == 0x18, "R5Obj_0029493c_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029493c_self, field_1c) == 0x1c, "R5Obj_0029493c_self field_1c");
#endif

typedef struct R5Obj_002949b4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
    u32 field_18;
    u32 field_1c;
} R5Obj_002949b4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002949b4_self, field_00) == 0x0, "R5Obj_002949b4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002949b4_self, field_14) == 0x14, "R5Obj_002949b4_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002949b4_self, field_18) == 0x18, "R5Obj_002949b4_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002949b4_self, field_1c) == 0x1c, "R5Obj_002949b4_self field_1c");
#endif

typedef struct R5Obj_00294a2c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u8 field_20;
} R5Obj_00294a2c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00294a2c_self, field_00) == 0x0, "R5Obj_00294a2c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00294a2c_self, field_14) == 0x14, "R5Obj_00294a2c_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00294a2c_self, field_18) == 0x18, "R5Obj_00294a2c_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00294a2c_self, field_1c) == 0x1c, "R5Obj_00294a2c_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00294a2c_self, field_20) == 0x20, "R5Obj_00294a2c_self field_20");
#endif

typedef struct R5Obj_00294b10_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u8 field_20;
} R5Obj_00294b10_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00294b10_self, field_00) == 0x0, "R5Obj_00294b10_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00294b10_self, field_14) == 0x14, "R5Obj_00294b10_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00294b10_self, field_18) == 0x18, "R5Obj_00294b10_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00294b10_self, field_1c) == 0x1c, "R5Obj_00294b10_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00294b10_self, field_20) == 0x20, "R5Obj_00294b10_self field_20");
#endif

typedef struct R5Obj_00294b54_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u8 field_20;
} R5Obj_00294b54_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00294b54_self, field_00) == 0x0, "R5Obj_00294b54_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00294b54_self, field_14) == 0x14, "R5Obj_00294b54_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00294b54_self, field_18) == 0x18, "R5Obj_00294b54_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00294b54_self, field_1c) == 0x1c, "R5Obj_00294b54_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00294b54_self, field_20) == 0x20, "R5Obj_00294b54_self field_20");
#endif

typedef struct R5Obj_00294cdc_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00294cdc_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00294cdc_value, field_14) == 0x14, "R5Obj_00294cdc_value field_14");
#endif

typedef struct R5Obj_00294e14_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00294e14_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00294e14_value, field_14) == 0x14, "R5Obj_00294e14_value field_14");
#endif

typedef struct R5Obj_00294f80_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u32 m_u32;
        void * m_ptr;
    } field_04;
} R5Obj_00294f80_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00294f80_fourth, field_00) == 0x0, "R5Obj_00294f80_fourth field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00294f80_fourth, field_04) == 0x4, "R5Obj_00294f80_fourth field_04");
#endif

typedef struct R5Obj_00295050_extra {
    u8 pad_14[0x14];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_14;
    s32 field_18;
} R5Obj_00295050_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00295050_extra, field_14) == 0x14, "R5Obj_00295050_extra field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00295050_extra, field_18) == 0x18, "R5Obj_00295050_extra field_18");
#endif

typedef struct R5Obj_002950d4_value {
    u8 pad_14[0x14];
    void * field_14;
    void * field_18;
} R5Obj_002950d4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002950d4_value, field_14) == 0x14, "R5Obj_002950d4_value field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002950d4_value, field_18) == 0x18, "R5Obj_002950d4_value field_18");
#endif

typedef struct R5Obj_00295680_value {
    u8 pad_14[0x14];
    s32 field_14;
    u32 field_18;
} R5Obj_00295680_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00295680_value, field_14) == 0x14, "R5Obj_00295680_value field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00295680_value, field_18) == 0x18, "R5Obj_00295680_value field_18");
#endif

typedef struct R5Obj_00295698_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00295698_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00295698_fourth, field_00) == 0x0, "R5Obj_00295698_fourth field_00");
#endif

typedef struct R5Obj_00295728_extra {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00295728_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00295728_extra, field_14) == 0x14, "R5Obj_00295728_extra field_14");
#endif

typedef struct R5Obj_00295728_self {
    s32 field_00;
} R5Obj_00295728_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00295728_self, field_00) == 0x0, "R5Obj_00295728_self field_00");
#endif

typedef struct R5Obj_002957d0_value {
    u8 pad_14[0x14];
    s32 field_14;
    s32 field_18;
} R5Obj_002957d0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002957d0_value, field_14) == 0x14, "R5Obj_002957d0_value field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002957d0_value, field_18) == 0x18, "R5Obj_002957d0_value field_18");
#endif

typedef struct R5Obj_00295a64_value {
    u8 pad_14[0x14];
    u32 field_14;
    u32 field_18;
    u8 pad_20[0x4];
    union {
        u8 m_u8;
        s8 m_s8;
    } field_20;
} R5Obj_00295a64_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00295a64_value, field_14) == 0x14, "R5Obj_00295a64_value field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00295a64_value, field_18) == 0x18, "R5Obj_00295a64_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00295a64_value, field_20) == 0x20, "R5Obj_00295a64_value field_20");
#endif

typedef struct R5Obj_00295ab4_extra {
    u8 pad_14[0x14];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_14;
    union {
        u32 m_u32;
        s32 m_s32;
    } field_18;
} R5Obj_00295ab4_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00295ab4_extra, field_14) == 0x14, "R5Obj_00295ab4_extra field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00295ab4_extra, field_18) == 0x18, "R5Obj_00295ab4_extra field_18");
#endif

typedef struct R5Obj_00295ab4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u8 field_20;
} R5Obj_00295ab4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00295ab4_self, field_00) == 0x0, "R5Obj_00295ab4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00295ab4_self, field_14) == 0x14, "R5Obj_00295ab4_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00295ab4_self, field_18) == 0x18, "R5Obj_00295ab4_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00295ab4_self, field_1c) == 0x1c, "R5Obj_00295ab4_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00295ab4_self, field_20) == 0x20, "R5Obj_00295ab4_self field_20");
#endif

typedef struct R5Obj_00295cb0_value {
    u8 pad_14[0x14];
    s32 field_14;
    s32 field_18;
} R5Obj_00295cb0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00295cb0_value, field_14) == 0x14, "R5Obj_00295cb0_value field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00295cb0_value, field_18) == 0x18, "R5Obj_00295cb0_value field_18");
#endif

typedef struct R5Obj_00295e1c_flags {
    u8 pad_04[0x4];
    void * field_04;
    void * field_08;
} R5Obj_00295e1c_flags;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00295e1c_flags, field_04) == 0x4, "R5Obj_00295e1c_flags field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00295e1c_flags, field_08) == 0x8, "R5Obj_00295e1c_flags field_08");
#endif

typedef struct R5Obj_00296048_extra {
    u8 pad_14[0x14];
    s32 field_14;
    s32 field_18;
} R5Obj_00296048_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00296048_extra, field_14) == 0x14, "R5Obj_00296048_extra field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00296048_extra, field_18) == 0x18, "R5Obj_00296048_extra field_18");
#endif

typedef struct R5Obj_00296048_third {
    u32 field_00;
} R5Obj_00296048_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00296048_third, field_00) == 0x0, "R5Obj_00296048_third field_00");
#endif

typedef struct R5Obj_0029609c_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029609c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029609c_fourth, field_00) == 0x0, "R5Obj_0029609c_fourth field_00");
#endif

typedef struct R5Obj_002961a0_extra {
    u8 pad_14[0x14];
    s32 field_14;
    s32 field_18;
} R5Obj_002961a0_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002961a0_extra, field_14) == 0x14, "R5Obj_002961a0_extra field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002961a0_extra, field_18) == 0x18, "R5Obj_002961a0_extra field_18");
#endif

typedef struct R5Obj_00296310_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00296310_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00296310_fourth, field_00) == 0x0, "R5Obj_00296310_fourth field_00");
#endif

typedef struct R5Obj_00296414_extra {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00296414_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00296414_extra, field_14) == 0x14, "R5Obj_00296414_extra field_14");
#endif

typedef struct R5Obj_00296448_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u32 m_u32;
        void * m_ptr;
    } field_04;
} R5Obj_00296448_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00296448_fourth, field_00) == 0x0, "R5Obj_00296448_fourth field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00296448_fourth, field_04) == 0x4, "R5Obj_00296448_fourth field_04");
#endif

typedef struct R5Obj_002965f8_extra {
    u8 pad_14[0x14];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_14;
    union {
        u32 m_u32;
        s32 m_s32;
    } field_18;
} R5Obj_002965f8_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002965f8_extra, field_14) == 0x14, "R5Obj_002965f8_extra field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002965f8_extra, field_18) == 0x18, "R5Obj_002965f8_extra field_18");
#endif

typedef struct R5Obj_002965f8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u8 field_20;
} R5Obj_002965f8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002965f8_self, field_00) == 0x0, "R5Obj_002965f8_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002965f8_self, field_14) == 0x14, "R5Obj_002965f8_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002965f8_self, field_18) == 0x18, "R5Obj_002965f8_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002965f8_self, field_1c) == 0x1c, "R5Obj_002965f8_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002965f8_self, field_20) == 0x20, "R5Obj_002965f8_self field_20");
#endif

typedef struct R5Obj_002966a8_value {
    u8 pad_20[0x20];
    u8 field_20;
} R5Obj_002966a8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002966a8_value, field_20) == 0x20, "R5Obj_002966a8_value field_20");
#endif

typedef struct R5Obj_00296704_other {
    s32 field_00;
    u8 pad_14[0x10];
    union {
        s32 m_s32;
        void * m_ptr;
    } field_14;
    union {
        s32 m_s32;
        void * m_ptr;
    } field_18;
} R5Obj_00296704_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00296704_other, field_00) == 0x0, "R5Obj_00296704_other field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00296704_other, field_14) == 0x14, "R5Obj_00296704_other field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00296704_other, field_18) == 0x18, "R5Obj_00296704_other field_18");
#endif

typedef struct R5Obj_00296948_extra {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00296948_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00296948_extra, field_14) == 0x14, "R5Obj_00296948_extra field_14");
#endif

typedef struct R5Obj_00296ad4_value {
    u8 pad_14[0x14];
    s32 field_14;
    s32 field_18;
} R5Obj_00296ad4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00296ad4_value, field_14) == 0x14, "R5Obj_00296ad4_value field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00296ad4_value, field_18) == 0x18, "R5Obj_00296ad4_value field_18");
#endif

typedef struct R5Obj_00296b10_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00296b10_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00296b10_fourth, field_00) == 0x0, "R5Obj_00296b10_fourth field_00");
#endif

typedef struct R5Obj_00296ba0_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00296ba0_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00296ba0_other, field_00) == 0x0, "R5Obj_00296ba0_other field_00");
#endif

typedef struct R5Obj_00296ba0_value {
    u8 pad_14[0x14];
    s32 field_14;
    s32 field_18;
} R5Obj_00296ba0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00296ba0_value, field_14) == 0x14, "R5Obj_00296ba0_value field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00296ba0_value, field_18) == 0x18, "R5Obj_00296ba0_value field_18");
#endif

typedef struct R5Obj_00296cc8_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00296cc8_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00296cc8_other, field_00) == 0x0, "R5Obj_00296cc8_other field_00");
#endif

typedef struct R5Obj_00296cc8_value {
    u8 pad_14[0x14];
    s32 field_14;
    s32 field_18;
} R5Obj_00296cc8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00296cc8_value, field_14) == 0x14, "R5Obj_00296cc8_value field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00296cc8_value, field_18) == 0x18, "R5Obj_00296cc8_value field_18");
#endif

typedef struct R5Obj_00296e0c_extra {
    u8 pad_14[0x14];
    s32 field_14;
    s32 field_18;
} R5Obj_00296e0c_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00296e0c_extra, field_14) == 0x14, "R5Obj_00296e0c_extra field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00296e0c_extra, field_18) == 0x18, "R5Obj_00296e0c_extra field_18");
#endif

typedef struct R5Obj_00296e0c_self {
    s32 field_00;
} R5Obj_00296e0c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00296e0c_self, field_00) == 0x0, "R5Obj_00296e0c_self field_00");
#endif

typedef struct R5Obj_00296f28_value {
    u8 pad_14[0x14];
    s32 field_14;
    s32 field_18;
} R5Obj_00296f28_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00296f28_value, field_14) == 0x14, "R5Obj_00296f28_value field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00296f28_value, field_18) == 0x18, "R5Obj_00296f28_value field_18");
#endif

typedef struct R5Obj_00296fd4_third {
    u32 field_00;
} R5Obj_00296fd4_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00296fd4_third, field_00) == 0x0, "R5Obj_00296fd4_third field_00");
#endif

typedef struct R5Obj_00296fd4_value {
    u8 pad_14[0x14];
    s32 field_14;
    s32 field_18;
} R5Obj_00296fd4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00296fd4_value, field_14) == 0x14, "R5Obj_00296fd4_value field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00296fd4_value, field_18) == 0x18, "R5Obj_00296fd4_value field_18");
#endif

typedef struct R5Obj_002971c4_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002971c4_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002971c4_fourth, field_00) == 0x0, "R5Obj_002971c4_fourth field_00");
#endif

typedef struct R5Obj_002972c0_extra {
    u8 pad_14[0x14];
    s32 field_14;
    s32 field_18;
} R5Obj_002972c0_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002972c0_extra, field_14) == 0x14, "R5Obj_002972c0_extra field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002972c0_extra, field_18) == 0x18, "R5Obj_002972c0_extra field_18");
#endif

typedef struct R5Obj_002972c0_value {
    u8 pad_14[0x14];
    s32 field_14;
    s32 field_18;
} R5Obj_002972c0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002972c0_value, field_14) == 0x14, "R5Obj_002972c0_value field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002972c0_value, field_18) == 0x18, "R5Obj_002972c0_value field_18");
#endif

typedef struct R5Obj_002978fc_other {
    s32 field_00;
} R5Obj_002978fc_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002978fc_other, field_00) == 0x0, "R5Obj_002978fc_other field_00");
#endif

typedef struct R5Obj_00297a28_other {
    s32 field_00;
} R5Obj_00297a28_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00297a28_other, field_00) == 0x0, "R5Obj_00297a28_other field_00");
#endif

typedef struct R5Obj_00297e40_extra {
    u8 pad_78[0x78];
    s32 field_78;
} R5Obj_00297e40_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00297e40_extra, field_78) == 0x78, "R5Obj_00297e40_extra field_78");
#endif

typedef struct R5Obj_00297ed4_value {
    u8 pad_38[0x38];
    s32 field_38;
} R5Obj_00297ed4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00297ed4_value, field_38) == 0x38, "R5Obj_00297ed4_value field_38");
#endif

typedef struct R5Obj_00297f4c_other {
    s32 field_00;
} R5Obj_00297f4c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00297f4c_other, field_00) == 0x0, "R5Obj_00297f4c_other field_00");
#endif

typedef struct R5Obj_00297fac_value {
    u8 pad_38[0x38];
    s32 field_38;
} R5Obj_00297fac_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00297fac_value, field_38) == 0x38, "R5Obj_00297fac_value field_38");
#endif

typedef struct R5Obj_00298014_extra {
    u8 pad_74[0x74];
    s32 field_74;
} R5Obj_00298014_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00298014_extra, field_74) == 0x74, "R5Obj_00298014_extra field_74");
#endif

typedef struct R5Obj_002980a8_self {
    s32 field_00;
} R5Obj_002980a8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002980a8_self, field_00) == 0x0, "R5Obj_002980a8_self field_00");
#endif

typedef struct R5Obj_002981c0_extra {
    u8 pad_34[0x34];
    u32 field_34;
} R5Obj_002981c0_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002981c0_extra, field_34) == 0x34, "R5Obj_002981c0_extra field_34");
#endif

typedef struct R5Obj_002981c0_fourth {
    s32 field_00;
} R5Obj_002981c0_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002981c0_fourth, field_00) == 0x0, "R5Obj_002981c0_fourth field_00");
#endif

typedef struct R5Obj_002981c0_third {
    s32 field_00;
} R5Obj_002981c0_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002981c0_third, field_00) == 0x0, "R5Obj_002981c0_third field_00");
#endif

typedef struct R5Obj_002984c4_value {
    u8 pad_78[0x78];
    s32 field_78;
} R5Obj_002984c4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002984c4_value, field_78) == 0x78, "R5Obj_002984c4_value field_78");
#endif

typedef struct R5Obj_0029852c_value {
    u8 pad_74[0x74];
    s32 field_74;
} R5Obj_0029852c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029852c_value, field_74) == 0x74, "R5Obj_0029852c_value field_74");
#endif

typedef struct R5Obj_00298594_value {
    u8 pad_78[0x78];
    s32 field_78;
} R5Obj_00298594_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00298594_value, field_78) == 0x78, "R5Obj_00298594_value field_78");
#endif

typedef struct R5Obj_00298650_value {
    u8 pad_74[0x74];
    s32 field_74;
} R5Obj_00298650_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00298650_value, field_74) == 0x74, "R5Obj_00298650_value field_74");
#endif

typedef struct R5Obj_00298b38_other {
    s32 field_00;
} R5Obj_00298b38_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00298b38_other, field_00) == 0x0, "R5Obj_00298b38_other field_00");
#endif

typedef struct R5Obj_00298d70_third {
    s32 field_00;
} R5Obj_00298d70_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00298d70_third, field_00) == 0x0, "R5Obj_00298d70_third field_00");
#endif

typedef struct R5Obj_00298efc_value {
    u8 pad_14[0x14];
    u32 field_14;
    s32 field_18;
    s32 field_1c;
    u32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2c;
    s32 field_30;
    u8 pad_7c[0x48];
    union {
        u8 m_u8;
        s8 m_s8;
    } field_7c;
} R5Obj_00298efc_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00298efc_value, field_14) == 0x14, "R5Obj_00298efc_value field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00298efc_value, field_18) == 0x18, "R5Obj_00298efc_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00298efc_value, field_1c) == 0x1c, "R5Obj_00298efc_value field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00298efc_value, field_20) == 0x20, "R5Obj_00298efc_value field_20");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00298efc_value, field_24) == 0x24, "R5Obj_00298efc_value field_24");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00298efc_value, field_28) == 0x28, "R5Obj_00298efc_value field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00298efc_value, field_2c) == 0x2c, "R5Obj_00298efc_value field_2c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00298efc_value, field_30) == 0x30, "R5Obj_00298efc_value field_30");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00298efc_value, field_7c) == 0x7c, "R5Obj_00298efc_value field_7c");
#endif

typedef struct R5Obj_002990d4_third {
    s32 field_00;
} R5Obj_002990d4_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002990d4_third, field_00) == 0x0, "R5Obj_002990d4_third field_00");
#endif

typedef struct R5Obj_002992d8_third {
    s32 field_00;
} R5Obj_002992d8_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002992d8_third, field_00) == 0x0, "R5Obj_002992d8_third field_00");
#endif

typedef struct R5Obj_002992d8_value {
    u8 pad_34[0x34];
    u32 field_34;
} R5Obj_002992d8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002992d8_value, field_34) == 0x34, "R5Obj_002992d8_value field_34");
#endif

typedef struct R5Obj_002998ac_extra {
    u8 pad_38[0x38];
    s32 field_38;
} R5Obj_002998ac_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002998ac_extra, field_38) == 0x38, "R5Obj_002998ac_extra field_38");
#endif

typedef struct R5Obj_0029993c_third {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_0029993c_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029993c_third, field_00) == 0x0, "R5Obj_0029993c_third field_00");
#endif

typedef struct R5Obj_00299b10_self {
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
    u32 field_24;
    u32 field_28;
    u32 field_2c;
    u32 field_30;
    u8 pad_44[0x10];
    u32 field_44;
    u32 field_48;
    u8 pad_7c[0x30];
    u8 field_7c;
} R5Obj_00299b10_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00299b10_self, field_00) == 0x0, "R5Obj_00299b10_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00299b10_self, field_10) == 0x10, "R5Obj_00299b10_self field_10");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00299b10_self, field_14) == 0x14, "R5Obj_00299b10_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00299b10_self, field_18) == 0x18, "R5Obj_00299b10_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00299b10_self, field_1c) == 0x1c, "R5Obj_00299b10_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00299b10_self, field_20) == 0x20, "R5Obj_00299b10_self field_20");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00299b10_self, field_24) == 0x24, "R5Obj_00299b10_self field_24");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00299b10_self, field_28) == 0x28, "R5Obj_00299b10_self field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00299b10_self, field_2c) == 0x2c, "R5Obj_00299b10_self field_2c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00299b10_self, field_30) == 0x30, "R5Obj_00299b10_self field_30");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00299b10_self, field_44) == 0x44, "R5Obj_00299b10_self field_44");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00299b10_self, field_48) == 0x48, "R5Obj_00299b10_self field_48");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00299b10_self, field_7c) == 0x7c, "R5Obj_00299b10_self field_7c");
#endif

typedef struct R5Obj_00299be0_self {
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
    u32 field_24;
    u32 field_28;
    u32 field_2c;
    u32 field_30;
    u8 pad_44[0x10];
    u32 field_44;
    u32 field_48;
    u8 pad_7c[0x30];
    u8 field_7c;
} R5Obj_00299be0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00299be0_self, field_00) == 0x0, "R5Obj_00299be0_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00299be0_self, field_10) == 0x10, "R5Obj_00299be0_self field_10");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00299be0_self, field_14) == 0x14, "R5Obj_00299be0_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00299be0_self, field_18) == 0x18, "R5Obj_00299be0_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00299be0_self, field_1c) == 0x1c, "R5Obj_00299be0_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00299be0_self, field_20) == 0x20, "R5Obj_00299be0_self field_20");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00299be0_self, field_24) == 0x24, "R5Obj_00299be0_self field_24");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00299be0_self, field_28) == 0x28, "R5Obj_00299be0_self field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00299be0_self, field_2c) == 0x2c, "R5Obj_00299be0_self field_2c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00299be0_self, field_30) == 0x30, "R5Obj_00299be0_self field_30");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00299be0_self, field_44) == 0x44, "R5Obj_00299be0_self field_44");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00299be0_self, field_48) == 0x48, "R5Obj_00299be0_self field_48");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00299be0_self, field_7c) == 0x7c, "R5Obj_00299be0_self field_7c");
#endif

typedef struct R5Obj_0029a0f4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_20[0x1c];
    u32 field_20;
    u32 field_24;
} R5Obj_0029a0f4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a0f4_self, field_00) == 0x0, "R5Obj_0029a0f4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a0f4_self, field_20) == 0x20, "R5Obj_0029a0f4_self field_20");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a0f4_self, field_24) == 0x24, "R5Obj_0029a0f4_self field_24");
#endif

typedef struct R5Obj_0029a138_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_20[0x1c];
    u32 field_20;
    u32 field_24;
} R5Obj_0029a138_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a138_self, field_00) == 0x0, "R5Obj_0029a138_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a138_self, field_20) == 0x20, "R5Obj_0029a138_self field_20");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a138_self, field_24) == 0x24, "R5Obj_0029a138_self field_24");
#endif

typedef struct R5Obj_0029a1b0_value {
    u8 pad_24[0x24];
    union {
        s32 m_s32;
        void * m_ptr;
    } field_24;
} R5Obj_0029a1b0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a1b0_value, field_24) == 0x24, "R5Obj_0029a1b0_value field_24");
#endif

typedef struct R5Obj_0029a268_extra {
    u8 pad_24[0x24];
    void * field_24;
} R5Obj_0029a268_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a268_extra, field_24) == 0x24, "R5Obj_0029a268_extra field_24");
#endif

typedef struct R5Obj_0029a2a4_value {
    u8 pad_20[0x20];
    u32 field_20;
} R5Obj_0029a2a4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a2a4_value, field_20) == 0x20, "R5Obj_0029a2a4_value field_20");
#endif

typedef struct R5Obj_0029a300_value {
    u8 pad_20[0x20];
    u32 field_20;
} R5Obj_0029a300_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a300_value, field_20) == 0x20, "R5Obj_0029a300_value field_20");
#endif

typedef struct R5Obj_0029a32c_value {
    u8 pad_20[0x20];
    u32 field_20;
} R5Obj_0029a32c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a32c_value, field_20) == 0x20, "R5Obj_0029a32c_value field_20");
#endif

typedef struct R5Obj_0029a358_value {
    u8 pad_20[0x20];
    void * field_20;
} R5Obj_0029a358_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a358_value, field_20) == 0x20, "R5Obj_0029a358_value field_20");
#endif

typedef struct R5Obj_0029a3fc_value {
    u8 pad_20[0x20];
    u32 field_20;
} R5Obj_0029a3fc_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a3fc_value, field_20) == 0x20, "R5Obj_0029a3fc_value field_20");
#endif

typedef struct R5Obj_0029a428_value {
    u8 pad_20[0x20];
    u32 field_20;
} R5Obj_0029a428_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a428_value, field_20) == 0x20, "R5Obj_0029a428_value field_20");
#endif

typedef struct R5Obj_0029a484_value {
    u8 pad_20[0x20];
    u32 field_20;
} R5Obj_0029a484_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a484_value, field_20) == 0x20, "R5Obj_0029a484_value field_20");
#endif

typedef struct R5Obj_0029a4e0_value {
    u8 pad_20[0x20];
    u32 field_20;
} R5Obj_0029a4e0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a4e0_value, field_20) == 0x20, "R5Obj_0029a4e0_value field_20");
#endif

typedef struct R5Obj_0029a53c_value {
    u8 pad_20[0x20];
    u32 field_20;
} R5Obj_0029a53c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a53c_value, field_20) == 0x20, "R5Obj_0029a53c_value field_20");
#endif

typedef struct R5Obj_0029a598_value {
    u8 pad_20[0x20];
    u32 field_20;
} R5Obj_0029a598_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a598_value, field_20) == 0x20, "R5Obj_0029a598_value field_20");
#endif

typedef struct R5Obj_0029a5f4_value {
    u8 pad_20[0x20];
    u32 field_20;
} R5Obj_0029a5f4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a5f4_value, field_20) == 0x20, "R5Obj_0029a5f4_value field_20");
#endif

typedef struct R5Obj_0029a650_value {
    u8 pad_20[0x20];
    u32 field_20;
} R5Obj_0029a650_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a650_value, field_20) == 0x20, "R5Obj_0029a650_value field_20");
#endif

typedef struct R5Obj_0029a6a8_value {
    u8 pad_20[0x20];
    u32 field_20;
} R5Obj_0029a6a8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a6a8_value, field_20) == 0x20, "R5Obj_0029a6a8_value field_20");
#endif

typedef struct R5Obj_0029a700_value {
    u8 pad_20[0x20];
    u32 field_20;
} R5Obj_0029a700_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a700_value, field_20) == 0x20, "R5Obj_0029a700_value field_20");
#endif

typedef struct R5Obj_0029a768_value {
    u8 pad_20[0x20];
    u32 field_20;
} R5Obj_0029a768_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a768_value, field_20) == 0x20, "R5Obj_0029a768_value field_20");
#endif

typedef struct R5Obj_0029a7cc_value {
    u8 pad_20[0x20];
    u32 field_20;
} R5Obj_0029a7cc_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a7cc_value, field_20) == 0x20, "R5Obj_0029a7cc_value field_20");
#endif

typedef struct R5Obj_0029a868_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029a868_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a868_self, field_00) == 0x0, "R5Obj_0029a868_self field_00");
#endif

typedef struct R5Obj_0029a880_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029a880_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a880_self, field_00) == 0x0, "R5Obj_0029a880_self field_00");
#endif

typedef struct R5Obj_0029b9cc_self {
    s8 field_00;
    s8 field_01;
    s8 field_02;
} R5Obj_0029b9cc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029b9cc_self, field_00) == 0x0, "R5Obj_0029b9cc_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029b9cc_self, field_01) == 0x1, "R5Obj_0029b9cc_self field_01");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029b9cc_self, field_02) == 0x2, "R5Obj_0029b9cc_self field_02");
#endif

typedef struct R5Obj_0029bb90_self {
    s8 field_00;
    s8 field_01;
    s8 field_02;
} R5Obj_0029bb90_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029bb90_self, field_00) == 0x0, "R5Obj_0029bb90_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029bb90_self, field_01) == 0x1, "R5Obj_0029bb90_self field_01");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029bb90_self, field_02) == 0x2, "R5Obj_0029bb90_self field_02");
#endif

typedef struct R5Obj_0029bcd8_self {
    s8 field_00;
    s8 field_01;
    s8 field_02;
} R5Obj_0029bcd8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029bcd8_self, field_00) == 0x0, "R5Obj_0029bcd8_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029bcd8_self, field_01) == 0x1, "R5Obj_0029bcd8_self field_01");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029bcd8_self, field_02) == 0x2, "R5Obj_0029bcd8_self field_02");
#endif

typedef struct R5Obj_0029c27c_self {
    u32 field_00;
} R5Obj_0029c27c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029c27c_self, field_00) == 0x0, "R5Obj_0029c27c_self field_00");
#endif

typedef struct R5Obj_0029c528_self {
    u32 field_00;
} R5Obj_0029c528_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029c528_self, field_00) == 0x0, "R5Obj_0029c528_self field_00");
#endif

typedef struct R5Obj_0029c8b8_self {
    u32 field_00;
} R5Obj_0029c8b8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029c8b8_self, field_00) == 0x0, "R5Obj_0029c8b8_self field_00");
#endif

typedef struct R5Obj_0029c984_self {
    u32 field_00;
} R5Obj_0029c984_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029c984_self, field_00) == 0x0, "R5Obj_0029c984_self field_00");
#endif

typedef struct R5Obj_0029caa4_self {
    s32 field_00;
} R5Obj_0029caa4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029caa4_self, field_00) == 0x0, "R5Obj_0029caa4_self field_00");
#endif

typedef struct R5Obj_0029ccac_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029ccac_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029ccac_third, field_00) == 0x0, "R5Obj_0029ccac_third field_00");
#endif

typedef struct R5Obj_0029cd0c_third {
    s32 field_00;
} R5Obj_0029cd0c_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029cd0c_third, field_00) == 0x0, "R5Obj_0029cd0c_third field_00");
#endif

typedef struct R5Obj_0029cd94_third {
    u32 field_00;
} R5Obj_0029cd94_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029cd94_third, field_00) == 0x0, "R5Obj_0029cd94_third field_00");
#endif

typedef struct R5Obj_0029cdac_self {
    s32 field_00;
} R5Obj_0029cdac_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029cdac_self, field_00) == 0x0, "R5Obj_0029cdac_self field_00");
#endif

typedef struct R5Obj_0029d7f8_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029d7f8_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029d7f8_third, field_00) == 0x0, "R5Obj_0029d7f8_third field_00");
#endif

typedef struct R5Obj_0029d8f0_self {
    s32 field_00;
} R5Obj_0029d8f0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029d8f0_self, field_00) == 0x0, "R5Obj_0029d8f0_self field_00");
#endif

typedef struct R5Obj_0029d91c_self {
    s32 field_00;
} R5Obj_0029d91c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029d91c_self, field_00) == 0x0, "R5Obj_0029d91c_self field_00");
#endif

typedef struct R5Obj_0029d95c_self {
    s32 field_00;
} R5Obj_0029d95c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029d95c_self, field_00) == 0x0, "R5Obj_0029d95c_self field_00");
#endif

typedef struct R5Obj_0029d99c_self {
    s32 field_00;
} R5Obj_0029d99c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029d99c_self, field_00) == 0x0, "R5Obj_0029d99c_self field_00");
#endif

typedef struct R5Obj_0029d9dc_self {
    s32 field_00;
} R5Obj_0029d9dc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029d9dc_self, field_00) == 0x0, "R5Obj_0029d9dc_self field_00");
#endif

typedef struct R5Obj_0029da28_other {
    u16 field_00;
} R5Obj_0029da28_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029da28_other, field_00) == 0x0, "R5Obj_0029da28_other field_00");
#endif

typedef struct R5Obj_0029da28_self {
    s32 field_00;
} R5Obj_0029da28_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029da28_self, field_00) == 0x0, "R5Obj_0029da28_self field_00");
#endif

typedef struct R5Obj_0029da8c_self {
    s32 field_00;
} R5Obj_0029da8c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029da8c_self, field_00) == 0x0, "R5Obj_0029da8c_self field_00");
#endif

typedef struct R5Obj_0029dad8_other {
    u16 field_00;
} R5Obj_0029dad8_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029dad8_other, field_00) == 0x0, "R5Obj_0029dad8_other field_00");
#endif

typedef struct R5Obj_0029dad8_self {
    s32 field_00;
} R5Obj_0029dad8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029dad8_self, field_00) == 0x0, "R5Obj_0029dad8_self field_00");
#endif

typedef struct R5Obj_0029db3c_self {
    s32 field_00;
} R5Obj_0029db3c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029db3c_self, field_00) == 0x0, "R5Obj_0029db3c_self field_00");
#endif

typedef struct R5Obj_0029db84_other {
    u32 field_00;
} R5Obj_0029db84_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029db84_other, field_00) == 0x0, "R5Obj_0029db84_other field_00");
#endif

typedef struct R5Obj_0029db84_self {
    s32 field_00;
} R5Obj_0029db84_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029db84_self, field_00) == 0x0, "R5Obj_0029db84_self field_00");
#endif

typedef struct R5Obj_0029dbe4_self {
    s32 field_00;
} R5Obj_0029dbe4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029dbe4_self, field_00) == 0x0, "R5Obj_0029dbe4_self field_00");
#endif

typedef struct R5Obj_0029dc2c_other {
    u32 field_00;
} R5Obj_0029dc2c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029dc2c_other, field_00) == 0x0, "R5Obj_0029dc2c_other field_00");
#endif

typedef struct R5Obj_0029dc2c_self {
    s32 field_00;
} R5Obj_0029dc2c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029dc2c_self, field_00) == 0x0, "R5Obj_0029dc2c_self field_00");
#endif

typedef struct R5Obj_0029dc8c_self {
    s32 field_00;
} R5Obj_0029dc8c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029dc8c_self, field_00) == 0x0, "R5Obj_0029dc8c_self field_00");
#endif

typedef struct R5Obj_0029dcf8_other {
    u32 field_00;
    u32 field_04;
} R5Obj_0029dcf8_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029dcf8_other, field_00) == 0x0, "R5Obj_0029dcf8_other field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029dcf8_other, field_04) == 0x4, "R5Obj_0029dcf8_other field_04");
#endif

typedef struct R5Obj_0029dcf8_self {
    s32 field_00;
} R5Obj_0029dcf8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029dcf8_self, field_00) == 0x0, "R5Obj_0029dcf8_self field_00");
#endif

typedef struct R5Obj_0029dd7c_self {
    s32 field_00;
} R5Obj_0029dd7c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029dd7c_self, field_00) == 0x0, "R5Obj_0029dd7c_self field_00");
#endif

typedef struct R5Obj_0029dde8_other {
    u32 field_00;
    u32 field_04;
} R5Obj_0029dde8_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029dde8_other, field_00) == 0x0, "R5Obj_0029dde8_other field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029dde8_other, field_04) == 0x4, "R5Obj_0029dde8_other field_04");
#endif

typedef struct R5Obj_0029dde8_self {
    s32 field_00;
} R5Obj_0029dde8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029dde8_self, field_00) == 0x0, "R5Obj_0029dde8_self field_00");
#endif

typedef struct R5Obj_0029de74_other {
    u32 field_00;
} R5Obj_0029de74_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029de74_other, field_00) == 0x0, "R5Obj_0029de74_other field_00");
#endif

typedef struct R5Obj_0029deac_other {
    u32 field_00;
    u32 field_04;
} R5Obj_0029deac_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029deac_other, field_00) == 0x0, "R5Obj_0029deac_other field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029deac_other, field_04) == 0x4, "R5Obj_0029deac_other field_04");
#endif

typedef struct R5Obj_0029dee4_other {
    s32 field_00;
} R5Obj_0029dee4_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029dee4_other, field_00) == 0x0, "R5Obj_0029dee4_other field_00");
#endif

typedef struct R5Obj_0029dee4_self {
    s32 field_00;
} R5Obj_0029dee4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029dee4_self, field_00) == 0x0, "R5Obj_0029dee4_self field_00");
#endif

typedef struct R5Obj_0029e178_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029e178_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029e178_other, field_00) == 0x0, "R5Obj_0029e178_other field_00");
#endif

typedef struct R5Obj_0029e244_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029e244_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029e244_other, field_00) == 0x0, "R5Obj_0029e244_other field_00");
#endif

typedef struct R5Obj_0029e2bc_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029e2bc_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029e2bc_other, field_00) == 0x0, "R5Obj_0029e2bc_other field_00");
#endif

typedef struct R5Obj_0029e330_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029e330_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029e330_other, field_00) == 0x0, "R5Obj_0029e330_other field_00");
#endif

typedef struct R5Obj_0029e3a8_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029e3a8_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029e3a8_other, field_00) == 0x0, "R5Obj_0029e3a8_other field_00");
#endif

typedef struct R5Obj_0029e420_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029e420_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029e420_other, field_00) == 0x0, "R5Obj_0029e420_other field_00");
#endif

typedef struct R5Obj_0029e494_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029e494_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029e494_other, field_00) == 0x0, "R5Obj_0029e494_other field_00");
#endif

typedef struct R5Obj_0029e508_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029e508_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029e508_other, field_00) == 0x0, "R5Obj_0029e508_other field_00");
#endif

typedef struct R5Obj_0029e57c_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029e57c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029e57c_other, field_00) == 0x0, "R5Obj_0029e57c_other field_00");
#endif

typedef struct R5Obj_0029e5f0_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029e5f0_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029e5f0_other, field_00) == 0x0, "R5Obj_0029e5f0_other field_00");
#endif

typedef struct R5Obj_0029e664_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029e664_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029e664_other, field_00) == 0x0, "R5Obj_0029e664_other field_00");
#endif

typedef struct R5Obj_0029e6d8_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029e6d8_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029e6d8_other, field_00) == 0x0, "R5Obj_0029e6d8_other field_00");
#endif

typedef struct R5Obj_0029e74c_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029e74c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029e74c_other, field_00) == 0x0, "R5Obj_0029e74c_other field_00");
#endif

typedef struct R5Obj_0029e7a4_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029e7a4_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029e7a4_other, field_00) == 0x0, "R5Obj_0029e7a4_other field_00");
#endif

typedef struct R5Obj_0029e7fc_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029e7fc_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029e7fc_other, field_00) == 0x0, "R5Obj_0029e7fc_other field_00");
#endif

typedef struct R5Obj_0029e854_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029e854_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029e854_self, field_00) == 0x0, "R5Obj_0029e854_self field_00");
#endif

typedef struct R5Obj_0029e898_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029e898_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029e898_self, field_00) == 0x0, "R5Obj_0029e898_self field_00");
#endif

typedef struct R5Obj_0029e8dc_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029e8dc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029e8dc_self, field_00) == 0x0, "R5Obj_0029e8dc_self field_00");
#endif

typedef struct R5Obj_0029e920_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029e920_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029e920_self, field_00) == 0x0, "R5Obj_0029e920_self field_00");
#endif

typedef struct R5Obj_0029e964_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029e964_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029e964_self, field_00) == 0x0, "R5Obj_0029e964_self field_00");
#endif

typedef struct R5Obj_0029e9a8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029e9a8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029e9a8_self, field_00) == 0x0, "R5Obj_0029e9a8_self field_00");
#endif

typedef struct R5Obj_0029e9ec_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029e9ec_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029e9ec_self, field_00) == 0x0, "R5Obj_0029e9ec_self field_00");
#endif

typedef struct R5Obj_0029ea30_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029ea30_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029ea30_self, field_00) == 0x0, "R5Obj_0029ea30_self field_00");
#endif

typedef struct R5Obj_0029ea74_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029ea74_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029ea74_self, field_00) == 0x0, "R5Obj_0029ea74_self field_00");
#endif

typedef struct R5Obj_0029eab8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029eab8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029eab8_self, field_00) == 0x0, "R5Obj_0029eab8_self field_00");
#endif

typedef struct R5Obj_0029eafc_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029eafc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029eafc_self, field_00) == 0x0, "R5Obj_0029eafc_self field_00");
#endif

typedef struct R5Obj_0029eb40_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029eb40_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029eb40_self, field_00) == 0x0, "R5Obj_0029eb40_self field_00");
#endif

typedef struct R5Obj_0029ef1c_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029ef1c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029ef1c_other, field_00) == 0x0, "R5Obj_0029ef1c_other field_00");
#endif

typedef struct R5Obj_0029f0ec_self {
    s32 field_00;
} R5Obj_0029f0ec_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029f0ec_self, field_00) == 0x0, "R5Obj_0029f0ec_self field_00");
#endif

typedef struct R5Obj_0029f568_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029f568_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029f568_third, field_00) == 0x0, "R5Obj_0029f568_third field_00");
#endif

typedef struct R5Obj_0029f5e4_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029f5e4_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029f5e4_third, field_00) == 0x0, "R5Obj_0029f5e4_third field_00");
#endif

typedef struct R5Obj_0029f660_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029f660_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029f660_third, field_00) == 0x0, "R5Obj_0029f660_third field_00");
#endif

typedef struct R5Obj_0029f6dc_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029f6dc_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029f6dc_third, field_00) == 0x0, "R5Obj_0029f6dc_third field_00");
#endif

typedef struct R5Obj_0029f758_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029f758_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029f758_third, field_00) == 0x0, "R5Obj_0029f758_third field_00");
#endif

typedef struct R5Obj_0029f7d4_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029f7d4_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029f7d4_third, field_00) == 0x0, "R5Obj_0029f7d4_third field_00");
#endif

typedef struct R5Obj_0029f850_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029f850_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029f850_third, field_00) == 0x0, "R5Obj_0029f850_third field_00");
#endif

typedef struct R5Obj_0029f928_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029f928_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029f928_third, field_00) == 0x0, "R5Obj_0029f928_third field_00");
#endif

typedef struct R5Obj_0029faf8_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u32 m_u32;
        void * m_ptr;
    } field_04;
    union {
        u32 m_u32;
        void * m_ptr;
    } field_08;
} R5Obj_0029faf8_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029faf8_third, field_00) == 0x0, "R5Obj_0029faf8_third field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029faf8_third, field_04) == 0x4, "R5Obj_0029faf8_third field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029faf8_third, field_08) == 0x8, "R5Obj_0029faf8_third field_08");
#endif

typedef struct R5Obj_0029fc5c_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029fc5c_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029fc5c_third, field_00) == 0x0, "R5Obj_0029fc5c_third field_00");
#endif

typedef struct R5Obj_0029fcd8_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029fcd8_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029fcd8_third, field_00) == 0x0, "R5Obj_0029fcd8_third field_00");
#endif

typedef struct R5Obj_0029fd54_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029fd54_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029fd54_third, field_00) == 0x0, "R5Obj_0029fd54_third field_00");
#endif

typedef struct R5Obj_0029fdd0_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029fdd0_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029fdd0_third, field_00) == 0x0, "R5Obj_0029fdd0_third field_00");
#endif

typedef struct R5Obj_0029fe4c_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029fe4c_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029fe4c_third, field_00) == 0x0, "R5Obj_0029fe4c_third field_00");
#endif

typedef struct R5Obj_0029fec8_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029fec8_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029fec8_third, field_00) == 0x0, "R5Obj_0029fec8_third field_00");
#endif

typedef struct R5Obj_0029ff44_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029ff44_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029ff44_other, field_00) == 0x0, "R5Obj_0029ff44_other field_00");
#endif

typedef struct R5Obj_0029ff44_value {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_0029ff44_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029ff44_value, field_04) == 0x4, "R5Obj_0029ff44_value field_04");
#endif

extern u8 r5_sym_0048ba68[];
extern u8 r5_sym_0048bbd8[];
extern u8 r5_sym_004ae2f8[];
extern u8 r5_sym_004ae3d4[];
extern u8 r5_sym_004ae3d8[];
extern u8 r5_sym_004ae3dc[];
extern u8 r5_sym_004ae3e0[];
extern u8 r5_sym_004ae3e4[];
extern u8 r5_sym_004ae3e8[];
extern u8 r5_sym_004ae3f0[];
extern u8 r5_sym_004ae3f4[];
extern u8 r5_sym_004ae4e8[];
extern u8 r5_sym_004ae698[];
extern u8 r5_sym_004ae6fc[];
extern u8 r5_sym_004ae700[];
extern u8 r5_sym_004ae704[];
extern u8 r5_sym_004ae708[];
extern u8 r5_sym_004ae710[];
extern u8 r5_sym_004ae718[];
extern u8 r5_sym_004ae78c[];
extern u8 r5_sym_004ae8b4[];
extern u8 r5_sym_004ae8b8[];
extern u8 r5_sym_004ae94c[];
extern u8 r5_sym_004ae970[];
extern u8 r5_sym_004ae974[];
extern u8 r5_sym_004aea20[];
extern u8 r5_sym_004aea28[];
extern u8 r5_sym_004aeb5c[];
extern u8 r5_sym_004aebcc[];
extern u8 r5_sym_004aebdc[];
extern u8 r5_sym_004aebe0[];
extern u8 r5_sym_004aebe4[];
extern u8 r5_sym_004aebe8[];
extern u8 r5_sym_004aebec[];
extern u8 r5_sym_004aebf4[];
extern u8 r5_sym_004aebfc[];
extern u8 r5_sym_004aec04[];
extern u8 r5_sym_004aec08[];
extern u8 r5_sym_004aec14[];
extern u8 r5_sym_004aec1c[];
extern u8 r5_sym_004aec24[];
extern u8 r5_sym_004aec30[];
extern u8 r5_sym_004aec50[];
extern u8 r5_sym_004b3430[];
extern u8 r5_sym_004f2ed8[];
extern u8 r5_sym_004f2f04[];
extern u8 r5_sym_004f2f38[];
extern u8 r5_sym_004f2fa0[];
extern u8 r5_sym_004f2fc0[];
extern u8 r5_sym_004f2fdc[];
extern u8 r5_sym_004f2fec[];
extern u8 r5_sym_004f2ff0[];
extern u8 r5_sym_004f3054[];
extern u8 r5_sym_004fb348[];
extern u8 r5_sym_004fb650[];
extern u8 r5_sym_004fb66c[];
extern u8 r5_sym_004fb690[];
extern u8 r5_sym_004fb6b0[];
extern u8 r5_sym_004fb6cc[];
extern u8 r5_sym_004fb6ec[];
extern u8 r5_sym_004fb708[];
extern u8 r5_sym_004fb710[];
extern u8 r5_sym_004fb714[];
extern u8 r5_sym_004fb718[];
extern u8 r5_sym_004fb71c[];
extern u8 r5_sym_004fb720[];
extern u8 r5_sym_004fb724[];
extern u8 r5_sym_004fb728[];
extern u8 r5_sym_004fb72c[];
extern u8 r5_sym_004fb730[];
extern u8 r5_sym_004fb734[];
extern u8 r5_sym_004fb738[];
extern u8 r5_sym_004fb73c[];
extern u8 r5_sym_004fb740[];
extern u8 r5_sym_004fb744[];
extern u8 r5_sym_004fb748[];
extern u8 r5_sym_004fb74c[];
extern u8 r5_sym_004fb750[];
extern u8 r5_sym_004fb754[];
extern u8 r5_sym_004fb758[];
extern u8 r5_sym_004fb75c[];
extern u8 r5_sym_004fb760[];
extern u8 r5_sym_004fb764[];
extern u8 r5_sym_004fb768[];
extern u8 r5_sym_004fb76c[];
extern u8 r5_sym_004fb770[];
extern u8 r5_sym_004fb774[];
extern u8 r5_sym_004fb778[];
extern u8 r5_sym_004fb77c[];
extern u8 r5_sym_004fb780[];
extern u8 r5_sym_004fb784[];
extern u8 r5_sym_004fb788[];
extern u8 r5_sym_004fb78c[];
extern u8 r5_sym_004fb790[];
extern u8 r5_sym_004fb794[];
extern u8 r5_sym_004fb798[];
extern u8 r5_sym_004fb79c[];
extern u8 r5_sym_004fb7a0[];
extern u8 r5_sym_004fb7a4[];
extern u8 r5_sym_00570fd0[];
extern u8 r5_sym_00570fdc[];
extern u8 r5_sym_0029cc8c[];
extern u8 r5_sym_0029cc94[];
extern u8 r5_sym_0029cc9c[];
extern u8 r5_sym_0029cca4[];
extern u8 r5_sym_0029ccac[];
extern u8 r5_sym_0029cd0c[];
extern u8 r5_sym_0029cd94[];
extern u8 r5_sym_0029f4f0[];
extern u8 r5_sym_0029f568[];
extern u8 r5_sym_0029f5e4[];
extern u8 r5_sym_0029f660[];
extern u8 r5_sym_0029f6dc[];
extern u8 r5_sym_0029f758[];
extern u8 r5_sym_0029f7d4[];
extern u8 r5_sym_0029f850[];
extern u8 r5_sym_0029f928[];
extern u8 r5_sym_0029f9fc[];
extern u8 r5_sym_0029faf8[];
extern u8 r5_sym_0029fbe8[];
extern u8 r5_sym_0029fc5c[];
extern u8 r5_sym_0029fcd8[];
extern u8 r5_sym_0029fd54[];
extern u8 r5_sym_0029fdd0[];
extern u8 r5_sym_0029fe4c[];
extern u8 r5_sym_0029fec8[];
extern u8 r5_sym_00290468[];
extern u8 r5_sym_0029048c[];
extern u8 r5_sym_00291a1c[];
extern u8 r5_sym_00291a3c[];
extern u8 r5_sym_00291a60[];
extern u8 r5_sym_00293060[];
extern u8 r5_sym_0029334c[];
extern u8 r5_sym_00293370[];
extern u8 r5_sym_00294188[];
extern u8 r5_sym_00294344[];
extern u8 r5_sym_00294368[];
extern u8 r5_sym_0029773c[];
extern u8 r5_sym_00297774[];
extern u8 r5_sym_00297798[];
extern u8 r5_sym_002978d0[];
extern u8 r5_sym_0029cc74[];
extern u8 r5_sym_0029cc7c[];
extern u8 r5_sym_0029cc84[];
extern u8 r5_sym_0029f0a0[];
extern u8 r5_dataptr_004b2b88[];
extern u8 r5_dataptr_004b2fe0[];
extern u8 r5_dataptr_004b3108[];
extern u8 r5_dataptr_004b8c00[];
extern u8 r5_dataptr_004ba0e0[];
extern u8 r5_dataptr_004ba7c8[];
extern u8 r5_dataptr_004cdf30[];
extern u8 r5_dataptr_004ce1a8[];
extern u8 r5_dataptr_004ce2b8[];
extern u8 r5_dataptr_004cfb28[];
extern u8 r5_dataptr_004d0730[];
extern u8 r5_dataptr_004d0890[];
extern u8 r5_dataptr_004d08c0[];
extern u8 r5_dataptr_004d08e0[];
extern u8 r5_dataptr_004d0918[];
extern u8 r5_dataptr_004d08a8[];
extern u8 r5_dataptr_004aeb58[];
extern u8 r5_sym_00000000[];
extern u8 r5_sym_0029d7f8[];
extern u8 r5_sym_0029d5c0[];
extern u8 r5_str_004ae97c[];
extern u8 r5_str_004aea38[];
extern u8 r5_str_004aea14[];
extern u8 r5_str_004ae77c[];
extern u8 r5_str_004ae944[];
extern u8 r5_str_004ae3cc[];
extern u8 r5_str_004ae5e0[];
extern u8 r5_str_004ae308[];
extern u8 r5_str_004ae21c[];
extern u8 r5_str_004ae578[];
extern u8 r5_str_004ae588[];
extern u8 r5_str_004aea4c[];
extern u8 r5_str_004ae580[];
extern u8 r5_str_004ae570[];
extern u8 r5_str_004ae784[];
extern u8 r5_str_004ae8ac[];
extern u8 r5_str_004ae93c[];
extern u8 r5_str_004aebd4[];
extern u8 r5_str_004ae11c[];
extern u8 r5_str_004ae1e8[];
extern u8 r5_str_004ae298[];
extern u8 r5_str_004ae328[];
extern u8 r5_str_004ae568[];
extern u8 r5_str_004ae8d0[];
extern u8 r5_str_004aeb50[];
extern u8 r5_str_004aebb8[];
extern u8 r5_str_004aea68[];
extern u8 r5_str_004ae268[];
extern u8 r5_str_004ae284[];
extern u8 r5_str_004ae590[];
extern u8 r5_str_004aea04[];
extern u8 r5_str_004ae988[];
extern u8 r5_str_004ae9b0[];
extern u8 r5_str_004ae99c[];
extern u8 r5_str_004ae950[];
extern u8 r5_str_004ae968[];
extern u8 r5_str_004ae9f4[];
extern u8 r5_str_004ae720[];
extern u8 r5_str_004aea58[];
extern u8 r5_str_004aea78[];
extern u8 r5_str_004ae680[];
extern u8 r5_str_004aec0c[];
extern u8 r5_str_004ae300[];
extern u8 r5_str_004ae794[];
extern u8 r5_str_004aec38[];
extern u8 r5_str_004ae9dc[];
extern u8 r5_str_004ae9c4[];
extern u8 r5_str_004ae330[];
extern u8 r5_str_004ae2a0[];
extern u8 r5_str_004ae124[];
extern u8 r5_str_004ae1f0[];
extern u8 r5_str_004aec28[];
extern u8 r5_str_004ae95c[];
extern u8 r5_str_004aec40[];
extern u8 r5_str_004aea30[];
extern u8 r5_str_004aec48[];
extern u8 r5_str_0048bbdc[];

void r5_vtable_init_0029002c(u8 *self, u32 extra2);
void r5_vtable_init_00290074(u8 *self, u32 extra2);
void r5_fn_002900bc(u8 *value, u32 extra);
void r5_fn_0029011c(u8 *value, u32 extra);
void r5_fn_0029017c(u8 *value);
void r5_vtable_init_0029025c(u8 *self);
void r5_vtable_init_002902a0(u8 *self);
void r5_vtable_init_002902e4(u8 *self);
void r5_vtable_init_00290498(u8 *self, u8 *extra, s32 count, u32 flags);
void r5_vtable_init_00290564(u8 *self, u8 *extra, s32 count, u32 flags);
void r5_vtable_init_00290630(u8 *self, u8 *extra);
void r5_vtable_init_002906c4(u8 *self, u8 *extra);
s32 r5_getter_00290758(u8 *value, u8 *extra, u32 extra3);
void r5_getter_002907f0(u8 *value, u32 extra, u32 extra3);
void r5_getter_002908a8(u8 *value, u32 extra);
u32 r5_getter_002908dc(u8 *value, u8 *extra, u8 *count);
s32 r5_fn_00290928(u8 *value, u32 extra);
void r5_getter_00290948(u8 *value, s32 extra, u8 *count, s32 flags);
void r5_fn_00290a28(u8 *value, u8 *extra, s32 count);
void r5_fn_00290ac8(s32 value, s32 extra);
void r5_fn_00290b18(void);
void r5_getter_00290b90(u8 *value, u8 *extra, u8 *third);
void r5_getter_00290be8(u8 *value, u8 *other);
void r5_fn_00290ce8(u8 *value);
void r5_fn_00290fac(u8 *value, u8 *extra);
u32 r5_fn_00290fec(u8 *value, u32 extra, u8 *count);
void r5_fn_00291050(u8 *value, u32 extra, u32 count, u32 flags);
void r5_fn_002910d0(u8 *value, u32 extra, u32 count, u32 flags);
void r5_fn_00291150(u8 *value, u32 extra);
void r5_fn_002911b8(u8 *value, u32 extra);
void r5_fn_00291378(u8 *self, u8 *other, u32 count, u8 *fourth);
void r5_fn_002914b8(u8 *self, u8 *other, u32 count, u8 *fourth);
void r5_fn_002915f8(u8 *self);
void r5_vtable_init_0029163c(u8 *self, u32 extra2, u32 extra3);
void r5_vtable_init_00291680(u8 *self, u32 extra2, u32 extra3);
void r5_vtable_init_002916c4(u8 *self, u32 extra2, u32 extra3);
u8 * r5_getter_00291718(u8 *self, u8 *extra);
void r5_vtable_init_00291a6c(u8 *self, u8 extra);
void r5_vtable_init_00291aac(u8 *self, u8 extra);
void r5_vtable_init_00291aec(u8 *self, u8 *extra);
void r5_vtable_init_00291b30(u8 *self, u8 *extra);
s32 r5_getter_00291b74(u8 *value, u8 *extra);
float r5_ret_00291c2c(u8 *value);
void r5_getter_00291c3c(u8 *value);
s32 r5_fn_00291c58(u8 *self, u32 extra);
void r5_fn_00291ca8(u8 *self, u32 extra, u8 *count, u32 flags);
void r5_fn_00291d64(s32 value, s32 extra);
void r5_fn_00291db4(void);
void r5_fn_00291f3c(u8 *value, u8 *extra);
void r5_fn_00291f7c(u32 value, u32 extra, s32 count, u8 *fourth);
void r5_getter_0029200c(u8 *value, u8 *other);
void r5_fn_00292060(u8 *value, s8 extra);
void r5_fn_002920c0(u8 *value, s8 extra);
u32 r5_fn_00292120(u8 *value, u32 extra, u8 *third);
u32 r5_getter_00292194(u8 *value, u8 *extra);
void r5_fn_002921d8(u8 *value);
void r5_fn_0029222c(u8 *value);
void r5_vtable_init_002922d0(u8 *self);
void r5_getter_0029231c(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_0029239c(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_0029241c(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_002924a0(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_00292560(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_0029261c(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_002926b8(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_0029273c(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_002927c0(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_00292840(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_002928c4(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_00292944(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_002929c8(u8 *value, u8 *other);
void r5_getter_00292a10(u8 *value, u8 *other);
void r5_getter_00292a58(u8 *value, u8 *other);
void r5_getter_00292aa0(u8 *value, u8 *other);
void r5_getter_00292af8(u8 *value, u8 *other);
void r5_getter_00292b50(u8 *value, u8 *other);
void r5_getter_00292ba4(u8 *value, u8 *other);
void r5_getter_00292bf8(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_00292c78(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_00292cf8(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_00292d78(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_00292df8(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_00292e78(u8 *value, u8 *other);
u32 r5_getter_0029306c(u8 *value, u8 *extra);
u32 r5_fn_00293108(u8 *value, u8 *other);
void r5_fn_0029318c(u8 *value, u32 extra, u32 count, u32 flags, u32 kind);
void r5_fn_002931b4(u8 *self, u8 *other, u32 count, u32 flags, u32 kind);
void r5_fn_00293260(u8 *value, u32 extra, u32 count, u32 flags);
void r5_fn_0029328c(u8 *self, u8 *other, u32 count, u32 flags);
void r5_vtable_init_0029337c(u8 *self, u8 extra);
void r5_vtable_init_002933fc(u8 *self, u8 *extra);
void r5_vtable_init_00293440(u8 *self, u8 *extra);
s32 r5_getter_00293484(u8 *value, u8 *extra);
float r5_ret_00293524(u8 *value);
void r5_getter_00293534(u8 *value);
s32 r5_fn_00293578(u8 *self, u32 extra);
void r5_fn_002935c8(u8 *self, u32 extra, u8 *count, u32 flags);
void r5_fn_00293684(s32 value, s32 extra);
void r5_fn_002936d4(void);
u32 r5_getter_002936e0(u8 *value, u8 *extra);
u32 r5_getter_00293728(u8 *value, u8 *extra);
void r5_getter_00293790(u8 *value, u8 *other);
void r5_fn_002938d4(u32 value, u32 extra, s32 count, u8 *fourth);
void r5_fn_00293960(u8 *value, u8 *extra);
u32 r5_fn_002939a0(u8 *value, u8 *other);
void r5_fn_00293a0c(u8 *value, u8 extra);
u32 r5_fn_00293acc(u8 *value, u32 extra, u8 *third);
u32 r5_getter_00293b40(u8 *value, u8 *extra);
void r5_fn_00293b88(u8 *value);
void r5_fn_00293bdc(u8 *value);
void r5_getter_00293c70(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_00293cf8(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_00293d80(u8 *value, u8 *other);
void r5_getter_00293dc8(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_00293e4c(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_00293ed0(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_00293f54(u8 *value, u8 *other);
void r5_vtable_init_00293fac(u8 *self);
u32 r5_fn_00294194(u8 *value, u8 *other);
void r5_vtable_init_00294250(u8 *self, u32 extra2);
void r5_fn_00294290(u32 value, u32 extra);
void r5_vtable_init_002942e4(u8 *self);
void r5_fn_00294374(s32 value, s32 extra);
void r5_fn_002943c4(void);
u32 r5_fn_002943f0(u8 *value, u8 *extra);
u32 r5_vtable_init_0029446c(u32 value, u32 extra);
u32 r5_fn_002944f8(u32 value, u32 extra, u8 *count);
u32 r5_fn_0029455c(u8 *value, u8 *other);
void r5_fn_002946b4(u8 *value, u8 *extra);
s32 r5_fn_002946f4(u8 *value, u32 extra, u32 count, u32 flags, s32 kind, s32 index);
void r5_vtable_init_002947ec(u8 *self, s32 extra);
void r5_vtable_init_002948b4(u8 *self);
void r5_vtable_init_0029493c(u8 *self);
void r5_vtable_init_002949b4(u8 *self);
void r5_vtable_init_00294a2c(u8 *self);
void r5_fn_00294ac0(u8 *value);
void r5_vtable_init_00294b10(u8 *self);
void r5_vtable_init_00294b54(u8 *self, s32 extra);
void r5_fn_00294c1c(u8 *value, u32 extra);
void r5_fn_00294c7c(u8 *value, u32 extra);
s32 r5_fn_00294cdc(u8 *value, u8 *extra, s32 count, s32 flags);
void r5_getter_00294e14(u8 *value, s32 extra, s32 count);
void r5_fn_00294f80(u32 value, u32 extra, s32 count, u8 *fourth);
u32 r5_getter_00295050(u8 *value, u8 *extra);
void r5_getter_002950d4(u8 *value);
void r5_fn_00295198(u32 value, u32 extra, s32 count);
void r5_fn_0029522c(u8 *self, u32 extra2);
void r5_fn_002952ac(u8 *self, u32 extra2);
void r5_fn_0029532c(u8 *self, u32 extra, s32 count);
void r5_getter_00295680(u8 *value, s32 extra);
void r5_fn_00295698(u32 value, u32 extra, s32 count, u8 *fourth);
u8 * r5_fn_00295728(u8 *self, u8 *extra, s32 count, s32 flags);
void r5_fn_002957d0(u8 *value, u8 *extra);
void r5_vtable_init_00295864(u32 value, u32 extra, s32 count, u8 *flags);
void r5_getter_00295a64(u8 *value);
void r5_vtable_init_00295ab4(u8 *self, u8 *extra);
s32 r5_fn_00295cb0(u8 *value, u8 *extra, s32 count, s32 flags);
void r5_fn_00295e1c(u8 *self, u32 extra, s32 count, u8 *flags);
u32 r5_fn_00295ffc(u32 value, u32 extra, u32 extra3, u32 extra4, u32 extra5, u32 extra6);
u32 r5_fn_00296048(u32 value, u8 *extra, u8 *third);
void r5_fn_0029609c(u8 *self, u32 extra, s32 count, u8 *fourth);
u32 r5_fn_002961a0(u32 value, u8 *extra, u8 *count);
void r5_fn_00296310(u8 *self, u32 extra, s32 count, u8 *fourth);
u32 r5_fn_00296414(u8 *value, u8 *extra, s32 count);
void r5_fn_00296448(u8 *self, u32 extra, s32 count, u8 *fourth);
void r5_vtable_init_002965f8(u8 *self, u8 *extra);
s32 r5_getter_002966a8(u8 *value, s32 extra);
u32 r5_fn_00296704(u8 *value, u8 *other);
u32 r5_getter_00296948(u8 *value, u8 *extra, u8 *count);
void r5_fn_00296994(u8 *self, u32 extra, s32 count, u32 flags);
void r5_fn_00296a30(u32 value, u32 extra, s32 count, u8 *flags);
void r5_fn_00296ad4(u8 *value, s32 extra);
void r5_fn_00296b10(u32 value, u32 extra, s32 count, u8 *fourth);
void r5_fn_00296ba0(u8 *value, u8 *other);
void r5_fn_00296c60(u32 value, u32 extra, s32 count, u8 *flags);
void r5_fn_00296cc8(u8 *value, u8 *other, u32 extra3);
u8 * r5_fn_00296e0c(u8 *self, u8 *extra, u32 extra3);
void r5_fn_00296f28(u8 *value, s32 extra);
void r5_fn_00296fd4(u8 *value, u32 extra, u8 *third);
void r5_fn_002971c4(u32 value, u32 extra, s32 count, u8 *fourth);
void r5_fn_002972c0(u8 *value, u8 *extra, u32 extra3);
void r5_fn_002977ac(s32 value, s32 extra);
void r5_fn_002977fc(void);
u8 r5_fn_002978fc(u8 *value, u8 *other);
void r5_fn_002979a8(u8 *value, u8 *extra);
void r5_fn_002979e8(u8 *value, u8 *extra);
u32 r5_fn_00297a28(u8 *value, u8 *other);
void r5_getter_00297acc(s32 value, u32 extra);
u32 r5_fn_00297b40(u8 *value, s32 extra);
u32 r5_fn_00297b98(u8 *value, s32 extra);
s32 r5_fn_00297bf0(s32 value);
s32 r5_fn_00297c30(s32 value);
s32 r5_fn_00297c70(s32 value);
s32 r5_fn_00297cb0(s32 value);
s32 r5_fn_00297cf0(s32 value);
s32 r5_fn_00297d30(s32 value);
s32 r5_fn_00297d70(s32 value);
void r5_fn_00297db0(s32 value, u8 *extra);
s32 r5_fn_00297e00(s32 value);
u32 r5_fn_00297e40(u32 value, u8 *extra, s32 count);
void r5_fn_00297ed4(u8 *value, u32 extra, u32 count);
void r5_fn_00297f4c(u32 value, u8 *other);
void r5_fn_00297fac(u8 *value, u32 extra);
u32 r5_fn_00298014(u32 value, u8 *extra, s32 count);
u8 * r5_vtable_init_002980a8(u8 *self, s32 extra, s8 count);
u8 * r5_getter_002981c0(u8 *self, u8 *extra, u8 *third, u8 *fourth, u32 kind, u32 index, u32 size);
s32 r5_fn_002984c4(u8 *value, u32 extra2);
s32 r5_fn_0029852c(u8 *value, u32 extra2);
void r5_fn_00298594(u8 *value, u32 extra);
void r5_fn_00298650(u8 *value, u32 extra);
u32 r5_getter_0029870c(s32 value, u8 *extra);
void r5_getter_00298b38(s32 value, u8 *other, u32 count);
void r5_fn_00298c80(s32 value, u8 *extra);
u32 r5_fn_00298d70(u8 *value, u32 extra, u8 *third);
void r5_getter_00298efc(u8 *value);
u32 r5_fn_002990d4(u8 *value, u32 extra, u8 *third, u32 flags);
u32 r5_fn_002992ac(u32 value, u32 extra2, u32 extra3, u32 extra4);
u32 r5_getter_002992d8(u8 *value, u8 *extra, u8 *third);
u32 r5_fn_002998ac(u8 *value, u8 *extra, u32 count);
u32 r5_fn_0029993c(u32 value, u32 extra, u8 *third);
void r5_vtable_init_00299b10(u8 *self);
void r5_vtable_init_00299be0(u8 *self);
s32 r5_fn_00299cb0(s8 value);
void r5_getter_00299d14(u8 *value);
void r5_getter_00299d70(u8 *value);
void r5_vtable_init_0029a0f4(u8 *self, u32 extra);
void r5_vtable_init_0029a138(u8 *self, u32 extra);
void r5_getter_0029a1b0(u8 *value);
u32 r5_getter_0029a268(u8 *value, u8 *extra);
s32 r5_getter_0029a2a4(u8 *value, u32 extra, u32 extra3, u32 extra4, u32 extra5, u32 extra6, u32 extra7, u32 extra8);
s32 r5_getter_0029a300(u8 *value, u32 extra2, u32 extra3);
u32 r5_getter_0029a32c(u8 *value, u32 extra, u32 count);
s32 r5_getter_0029a358(u8 *value, u8 extra);
s32 r5_getter_0029a3fc(u8 *value, u32 extra2);
s32 r5_getter_0029a428(u8 *value, s8 extra, u32 extra3, u32 extra4, u32 extra5, u32 extra6, u32 extra7, u32 extra8);
s32 r5_getter_0029a484(u8 *value, u8 extra, u32 extra3, u32 extra4, u32 extra5, u32 extra6, u32 extra7, u32 extra8);
s32 r5_getter_0029a4e0(u8 *value, s16 extra, u32 extra3, u32 extra4, u32 extra5, u32 extra6, u32 extra7, u32 extra8);
s32 r5_getter_0029a53c(u8 *value, u16 extra, u32 extra3, u32 extra4, u32 extra5, u32 extra6, u32 extra7, u32 extra8);
s32 r5_getter_0029a598(u8 *value, u32 extra, u32 extra3, u32 extra4, u32 extra5, u32 extra6, u32 extra7, u32 extra8);
s32 r5_getter_0029a5f4(u8 *value, u32 extra, u32 extra3, u32 extra4, u32 extra5, u32 extra6, u32 extra7, u32 extra8);
s32 r5_getter_0029a650(u8 *value, u32 extra2, u32 extra3, u32 extra4, u32 extra5, u32 extra6, u32 extra7, u32 extra8);
s32 r5_getter_0029a6a8(u8 *value, u32 extra2, u32 extra3, u32 extra4, u32 extra5, u32 extra6, u32 extra7, u32 extra8);
s32 r5_getter_0029a700(u8 *value, u32 extra, u32 count, u32 flags);
s32 r5_getter_0029a768(u8 *value, u32 extra, u32 count, u32 flags);
s32 r5_getter_0029a7cc(u8 *value, u8 *extra);
void r5_vtable_init_0029a868(u8 *self);
s32 r5_fn_0029a880(u8 *self);
u32 r5_fn_0029b9cc(u8 *self, u32 extra);
u32 r5_fn_0029ba9c(u8 *value, u8 *extra);
u8 r5_fn_0029bb90(u8 *self, u32 extra);
u32 r5_fn_0029bcd8(u8 *self, u32 extra);
u32 r5_fn_0029bda0(u8 *value, s32 extra);
u32 r5_fn_0029be54(u8 *self, u8 *extra);
u8 r5_fn_0029bfd0(u8 *value, u32 extra, u8 *count);
u8 r5_fn_0029c134(u32 value, u8 *extra);
u8 r5_fn_0029c27c(u8 *self, u8 *extra);
u32 r5_fn_0029c3c0(u32 value, u32 extra);
u8 r5_fn_0029c3e8(u32 value, u8 *extra);
u8 r5_fn_0029c528(u8 *self, u8 *extra);
u32 r5_fn_0029c668(u32 value, u32 extra);
u8 r5_fn_0029c690(u32 value, u8 *extra, u32 count, u32 flags);
u32 r5_fn_0029c800(u8 *value, u32 extra, u32 count, u32 flags, u32 kind);
u32 r5_fn_0029c8b8(u8 *self, u32 extra, u32 count, u32 flags);
u32 r5_fn_0029c950(u32 value, u32 extra, u32 count, u32 flags);
u32 r5_fn_0029c984(u8 *self, u32 extra, u32 count, u32 flags);
u32 r5_fn_0029ca18(u32 value, u32 extra, u32 extra3, u32 extra4);
u32 r5_fn_0029ca40(u32 value, u32 extra, u32 count);
u8 * r5_fn_0029caa4(u8 *self, u32 extra2);
void r5_fn_0029ccac(u32 value, s32 extra, u8 *third);
void r5_fn_0029cd0c(u8 *self, u32 extra, u8 *third);
void r5_fn_0029cd94(u8 *self, u32 extra, u8 *third);
u8 * r5_fn_0029cdac(u8 *self, u32 extra2);
void r5_fn_0029d5c0(u8 *self, u32 extra2);
void r5_fn_0029d7f8(u32 value, s32 extra, u8 *third);
void r5_fn_0029d8f0(u8 *self, u8 extra);
void r5_fn_0029d91c(u8 *self, u32 extra);
void r5_fn_0029d95c(u8 *self, u8 extra);
void r5_fn_0029d99c(u8 *self, u8 extra);
void r5_fn_0029d9dc(u8 *self, s16 extra);
void r5_fn_0029da28(u8 *self, u8 *other);
void r5_fn_0029da8c(u8 *self, u32 extra);
void r5_fn_0029dad8(u8 *self, u8 *other);
void r5_fn_0029db3c(u8 *self, s32 extra);
void r5_fn_0029db84(u8 *self, u8 *other);
void r5_fn_0029dbe4(u8 *self, u32 extra);
void r5_fn_0029dc2c(u8 *self, u8 *other);
void r5_fn_0029dc8c(u8 *self, u32 extra, u32 count, s32 flags);
void r5_fn_0029dcf8(u8 *self, u8 *other);
void r5_fn_0029dd7c(u8 *self, u32 extra, u32 count, u32 flags);
void r5_fn_0029dde8(u8 *self, u8 *other);
void r5_fn_0029de6c(u32 value, u8 *extra);
void r5_fn_0029de74(u8 *value, u8 *other);
void r5_fn_0029deac(u8 *value, u8 *other);
void r5_getter_0029dee4(u8 *self, u8 *other);
u32 r5_fn_0029dfe8(u8 *value);
u32 r5_fn_0029e028(u8 *value, s16 extra);
u32 r5_fn_0029e06c(u8 *value, s8 extra);
u32 r5_fn_0029e0b0(u8 *value, u8 extra);
u32 r5_fn_0029e0f4(u8 *value, u32 extra2);
u32 r5_fn_0029e134(u8 *value, s8 extra);
u32 r5_vtable_init_0029e178(u8 *value, u8 *other);
u32 r5_fn_0029e244(u8 *value, u8 *other);
u32 r5_fn_0029e2bc(u8 *value, u8 *other);
u32 r5_fn_0029e330(u8 *value, u8 *other);
u32 r5_fn_0029e3a8(u8 *value, u8 *other);
u32 r5_fn_0029e420(u8 *value, u8 *other);
u32 r5_fn_0029e494(u8 *value, u8 *other);
u32 r5_fn_0029e508(u8 *value, u8 *other);
u32 r5_fn_0029e57c(u8 *value, u8 *other);
u32 r5_fn_0029e5f0(u8 *value, u8 *other);
u32 r5_fn_0029e664(u8 *value, u8 *other);
u32 r5_fn_0029e6d8(u8 *value, u8 *other);
u32 r5_fn_0029e74c(u32 value, u8 *other);
u32 r5_fn_0029e7a4(u32 value, u8 *other);
u32 r5_fn_0029e7fc(u32 value, u8 *other);
void r5_fn_0029e854(u8 *self, u32 extra2);
void r5_fn_0029e898(u8 *self, u32 extra2);
void r5_fn_0029e8dc(u8 *self, u32 extra2);
void r5_fn_0029e920(u8 *self, u32 extra2);
void r5_fn_0029e964(u8 *self, u32 extra2);
void r5_fn_0029e9a8(u8 *self, u32 extra2);
void r5_fn_0029e9ec(u8 *self, u32 extra2);
void r5_fn_0029ea30(u8 *self, u32 extra2);
void r5_fn_0029ea74(u8 *self, u32 extra2);
void r5_fn_0029eab8(u8 *self, u32 extra2);
void r5_fn_0029eafc(u8 *self, u32 extra2);
s32 r5_fn_0029eb40(u8 *self, u32 extra2);
u32 r5_fn_0029eb88(u8 *value, u8 extra);
u32 r5_fn_0029ebcc(u8 *value, u16 extra);
u32 r5_fn_0029ec10(u8 *value, u32 extra2);
u32 r5_fn_0029ec50(u8 *value);
u32 r5_fn_0029ec90(u8 *value, u32 extra2);
u32 r5_fn_0029ecd0(u8 *value);
u32 r5_fn_0029ed10(u8 *value, u32 extra2);
u32 r5_fn_0029ed50(u8 *value, u32 extra2);
u32 r5_vtable_init_0029ed90(u8 *value, u8 *extra);
u32 r5_fn_0029ee28(u8 *value, s32 extra);
u32 r5_fn_0029ef1c(u8 *value, u8 *other);
u8 * r5_fn_0029f0ec(u8 *self, u32 extra2);
void r5_fn_0029f568(u8 *self, u32 extra, u8 *third);
void r5_fn_0029f5e4(u8 *self, u32 extra, u8 *third);
void r5_fn_0029f660(u8 *self, u32 extra, u8 *third);
void r5_fn_0029f6dc(u8 *self, u32 extra, u8 *third);
void r5_fn_0029f758(u8 *self, u32 extra, u8 *third);
void r5_fn_0029f7d4(u8 *self, u32 extra, u8 *third);
void r5_fn_0029f850(u8 *self, s32 extra, u8 *third);
void r5_fn_0029f928(u8 *self, s32 extra, u8 *third);
void r5_fn_0029faf8(u8 *self, u32 extra, u8 *third);
void r5_fn_0029fc5c(u8 *self, u32 extra, u8 *third);
void r5_fn_0029fcd8(u8 *self, u32 extra, u8 *third);
void r5_fn_0029fd54(u8 *self, u32 extra, u8 *third);
void r5_fn_0029fdd0(u8 *self, u32 extra, u8 *third);
void r5_fn_0029fe4c(u8 *self, u32 extra, u8 *third);
void r5_fn_0029fec8(u8 *self, u32 extra, u8 *third);
void r5_getter_0029ff44(u8 *value, u8 *other);

/* callees */
u32 callee_0024dc88(void); /* 0x0024dc88 */
u32 callee_0024e158(void); /* 0x0024e158 */
u32 callee_0024f074(void); /* 0x0024f074 */
u32 callee_00251140(void); /* 0x00251140 */
u32 callee_00251878(void); /* 0x00251878 */
u32 callee_002548cc(void); /* 0x002548cc */
u32 callee_00255160(void); /* 0x00255160 */
u32 callee_00255630(void); /* 0x00255630 */
u32 callee_00255af4(void); /* 0x00255af4 */
u32 callee_00255fbc(void); /* 0x00255fbc */
u32 callee_00256484(void); /* 0x00256484 */
u32 callee_00257828(u8 * a0); /* 0x00257828 */
u32 callee_002578b8(void); /* 0x002578b8 */
u32 callee_002579ec(u8 * a0); /* 0x002579ec */
u32 callee_00257a78(u8 * a0, u8 * a1); /* 0x00257a78 */
u32 callee_00257ab8(u8 * a0, u8 * a1); /* 0x00257ab8 */
u32 callee_00257ad8(u8 * a0, s32 a1); /* 0x00257ad8 */
u32 callee_00257b7c(u32 a0, u32 a1); /* 0x00257b7c */
u32 callee_00257c20(u32 a0, u32 a1); /* 0x00257c20 */
u32 callee_00258c14(u32 a0); /* 0x00258c14 */
s32 callee_00258c40(u32 a0); /* 0x00258c40 */
u32 callee_00258eb8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4); /* 0x00258eb8 */
s32 callee_00259444(s32 a0); /* 0x00259444 */
u32 callee_002595a0(u8 * a0, u32 a1); /* 0x002595a0 */
u32 callee_00259638(u8 * a0); /* 0x00259638 */
u32 callee_0025970c(void); /* 0x0025970c */
u32 callee_00259ee8(u32 a0); /* 0x00259ee8 */
u32 callee_0025b374(void); /* 0x0025b374 */
u32 callee_0025ba8c(u32 a0, u32 a1); /* 0x0025ba8c */
u32 callee_0025d578(void); /* 0x0025d578 */
u32 callee_0025d584(s32 a0, u8 * a1); /* 0x0025d584 */
u32 callee_0025eab8(u32 a0); /* 0x0025eab8 */
u8 * callee_00260008(u8 * a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5); /* 0x00260008 */
u32 callee_002650e4(u32 a0, u32 a1); /* 0x002650e4 */
u32 callee_00265514(void); /* 0x00265514 */
u32 callee_00265530(u32 a0); /* 0x00265530 */
u32 callee_00265654(u8 * a0, u32 a1); /* 0x00265654 */
u32 callee_0026572c(u8 * a0, u8 * a1); /* 0x0026572c */
u32 callee_00265b3c(u8 * a0, u8 * a1); /* 0x00265b3c */
u32 callee_00265d68(u8 * a0); /* 0x00265d68 */
u32 callee_00266ca8(void); /* 0x00266ca8 */
u32 callee_002675e0(u32 a0, u32 a1); /* 0x002675e0 */
u32 callee_00267f34(void); /* 0x00267f34 */
u32 callee_00267ffc(s32 a0); /* 0x00267ffc */
u32 callee_002692d4(u32 a0, u32 a1); /* 0x002692d4 */
u32 callee_0026d9f0(u8 * a0); /* 0x0026d9f0 */
u32 callee_0026db00(u8 * a0, u32 a1); /* 0x0026db00 */
u32 callee_0026e308(u8 * a0); /* 0x0026e308 */
u32 callee_0026ecb4(void); /* 0x0026ecb4 */
u32 callee_0026f34c(u32 a0, s16 a1); /* 0x0026f34c */
u32 callee_00271a88(u8 * a0); /* 0x00271a88 */
u32 callee_00272724(u8 * a0, u32 a1); /* 0x00272724 */
u32 callee_00272764(u8 * a0, u32 a1); /* 0x00272764 */
u32 callee_00272a94(void); /* 0x00272a94 */
u32 callee_00272aa0(u32 a0, u32 a1); /* 0x00272aa0 */
u32 callee_00272acc(u8 * a0); /* 0x00272acc */
u32 callee_00272f20(u8 * a0, s32 a1); /* 0x00272f20 */
u8 * callee_00273444(u8 * a0, u8 * a1); /* 0x00273444 */
u32 callee_00273ff8(s32 a0); /* 0x00273ff8 */
u32 callee_002740b0(u8 * a0); /* 0x002740b0 */
s32 callee_002741d4(s32 a0, s32 a1); /* 0x002741d4 */
u32 callee_002742d8(u8 * a0, s32 a1); /* 0x002742d8 */
u32 callee_0027458c(u8 * a0, u8 * a1, s32 a2, u8 * a3); /* 0x0027458c */
u32 callee_00277c7c(void); /* 0x00277c7c */
s32 callee_00277cc0(s32 a0); /* 0x00277cc0 */
u32 callee_00277db0(s32 a0); /* 0x00277db0 */
s32 callee_00277dbc(s32 a0); /* 0x00277dbc */
u32 callee_00277e18(s32 a0, s32 a1); /* 0x00277e18 */
u32 callee_00277e84(void); /* 0x00277e84 */
u8 callee_00277fd0(u8 * a0, u32 a1, u32 a2); /* 0x00277fd0 */
u32 callee_00278ad4(u32 a0, u32 a1, u32 a2); /* 0x00278ad4 */
u32 callee_00278ba8(u32 a0, u32 a1, u32 a2); /* 0x00278ba8 */
u32 callee_00278c30(u32 a0, u32 a1); /* 0x00278c30 */
u32 callee_00278e50(u32 a0, u8 * a1); /* 0x00278e50 */
u32 callee_002791f8(s32 a0, u32 a1); /* 0x002791f8 */
u32 callee_00279e18(s32 a0, u32 a1); /* 0x00279e18 */
u32 callee_0027a88c(u8 * a0, u32 a1); /* 0x0027a88c */
u32 callee_0027a914(u8 * a0, u32 a1); /* 0x0027a914 */
u32 callee_0027a99c(u32 a0, u8 * a1, u8 * a2, u8 * a3); /* 0x0027a99c */
u32 callee_0027aad8(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x0027aad8 */
u32 callee_0027ced0(void); /* 0x0027ced0 */
u32 callee_0027ea5c(void); /* 0x0027ea5c */
u32 callee_0027f160(u32 a0); /* 0x0027f160 */
u32 callee_002811cc(u32 a0, u32 a1); /* 0x002811cc */
u32 callee_00281448(void); /* 0x00281448 */
u32 callee_002815d8(s32 a0, u32 a1); /* 0x002815d8 */
u32 callee_002815e8(s32 a0); /* 0x002815e8 */
u32 callee_00281b1c(u32 a0, u32 a1); /* 0x00281b1c */
u32 callee_00281c88(u32 a0); /* 0x00281c88 */
u32 callee_00282d80(void); /* 0x00282d80 */
u32 callee_00283684(void); /* 0x00283684 */
u32 callee_00283814(u32 a0, s32 a1); /* 0x00283814 */
u32 callee_00283824(s32 a0); /* 0x00283824 */
u32 callee_00283eec(u32 a0, u32 a1); /* 0x00283eec */
u32 callee_002858c8(void); /* 0x002858c8 */
u32 callee_002867f4(void); /* 0x002867f4 */
u32 callee_00287098(u32 a0); /* 0x00287098 */
u32 callee_002891e0(u32 a0, u32 a1, u32 a2); /* 0x002891e0 */
u32 callee_00289c88(u32 a0, u32 a1); /* 0x00289c88 */
u32 callee_0028a85c(u8 * a0); /* 0x0028a85c */
u32 callee_0028cbf4(s32 a0, s32 a1); /* 0x0028cbf4 */
u32 callee_0028e114(u8 * a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5); /* 0x0028e114 */
u32 callee_0028e19c(void); /* 0x0028e19c */
u32 callee_0028f704(s32 a0); /* 0x0028f704 */
u32 callee_0028fd24(u8 * a0, u32 a1); /* 0x0028fd24 */
u32 callee_0028fdd4(u8 * a0); /* 0x0028fdd4 */
u32 callee_0029002c(u8 * a0); /* 0x0029002c */
u32 callee_00290454(void); /* 0x00290454 */
u32 callee_00290564(u8 * a0, s32 a1, s32 a2, u32 a3); /* 0x00290564 */
u32 callee_002907f0(s32 a0, u32 a1); /* 0x002907f0 */
u32 callee_002908a8(s32 a0, u32 a1); /* 0x002908a8 */
u32 callee_00290ac8(s32 a0, s32 a1); /* 0x00290ac8 */
u32 callee_00290ce8(u32 a0); /* 0x00290ce8 */
u8 callee_00290cf4(u32 a0, u8 * a1); /* 0x00290cf4 */
u32 callee_002910d0(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x002910d0 */
u32 callee_002911b8(u32 a0, u32 a1); /* 0x002911b8 */
u32 callee_00291a28(void); /* 0x00291a28 */
u32 callee_00291aac(u8 * a0, u8 a1); /* 0x00291aac */
u32 callee_00291bb8(s32 a0, u8 a1); /* 0x00291bb8 */
u32 callee_00291d64(s32 a0, s32 a1); /* 0x00291d64 */
u8 callee_00291e4c(u32 a0, u8 * a1); /* 0x00291e4c */
u32 callee_00291efc(u32 a0, u32 a1); /* 0x00291efc */
u32 callee_002920c0(u32 a0, s8 a1); /* 0x002920c0 */
u32 callee_00293338(void); /* 0x00293338 */
u32 callee_002933bc(u8 * a0, u8 a1); /* 0x002933bc */
u32 callee_00293684(s32 a0, s32 a1); /* 0x00293684 */
u8 callee_002937e4(u32 a0, u8 * a1); /* 0x002937e4 */
u32 callee_00293894(u32 a0, u32 a1); /* 0x00293894 */
u32 callee_00293a6c(u32 a0, u8 a1); /* 0x00293a6c */
u32 callee_00294330(void); /* 0x00294330 */
u32 callee_00294374(s32 a0, s32 a1); /* 0x00294374 */
u32 callee_002943f0(u32 a0, s32 a1); /* 0x002943f0 */
u32 callee_0029446c(u32 a0, u32 a1); /* 0x0029446c */
u8 callee_002945c8(u32 a0, u8 * a1); /* 0x002945c8 */
u32 callee_00294674(u32 a0, u32 a1); /* 0x00294674 */
s32 callee_002946f4(s32 a0, u32 a1, u32 a2, u32 a3, s32 a4, s32 a5); /* 0x002946f4 */
u32 callee_00294a2c(u8 * a0); /* 0x00294a2c */
u32 callee_00294a70(u32 a0); /* 0x00294a70 */
u32 callee_00294b54(u8 * a0, s32 a1); /* 0x00294b54 */
u32 callee_00294c1c(u32 a0, u32 a1); /* 0x00294c1c */
s32 callee_00294cdc(s32 a0, u32 a1, s32 a2, s32 a3); /* 0x00294cdc */
u32 callee_00294e14(s32 a0, s32 a1, s32 a2); /* 0x00294e14 */
u32 callee_00295050(u32 a0, s32 a1); /* 0x00295050 */
u32 callee_002950d4(s32 a0); /* 0x002950d4 */
u32 callee_00295680(s32 a0, s32 a1); /* 0x00295680 */
u8 * callee_00295728(u8 * a0, s32 a1, s32 a2, s32 a3); /* 0x00295728 */
u32 callee_002957d0(s32 a0, u32 a1); /* 0x002957d0 */
s32 callee_00295cb0(s32 a0, u32 a1, s32 a2, s32 a3); /* 0x00295cb0 */
u32 callee_00296048(u32 a0, s32 a1, u8 * a2); /* 0x00296048 */
u32 callee_002961a0(u32 a0, s32 a1, u32 a2); /* 0x002961a0 */
u32 callee_00296948(u32 a0, s32 a1, u32 a2); /* 0x00296948 */
u32 callee_00296ad4(s32 a0, s32 a1); /* 0x00296ad4 */
u32 callee_00296ba0(s32 a0, u8 * a1); /* 0x00296ba0 */
u32 callee_00296f28(s32 a0, s32 a1); /* 0x00296f28 */
u32 callee_00297750(u32 a0, u32 a1); /* 0x00297750 */
u32 callee_002977ac(s32 a0, s32 a1); /* 0x002977ac */
u8 callee_002978fc(u32 a0, u8 * a1); /* 0x002978fc */
u32 callee_00297b40(u32 a0, s32 a1); /* 0x00297b40 */
u32 callee_00297b98(u32 a0, s32 a1); /* 0x00297b98 */
s32 callee_00297d30(s32 a0); /* 0x00297d30 */
s32 callee_00297e00(s32 a0); /* 0x00297e00 */
u32 callee_00297ed4(s32 a0, u32 a1, u32 a2); /* 0x00297ed4 */
u32 callee_00297f4c(u32 a0, u8 * a1); /* 0x00297f4c */
u8 * callee_002981c0(u8 * a0, s32 a1, u8 * a2, u8 * a3, u32 a4, u32 a5, u32 a6); /* 0x002981c0 */
u32 callee_00298340(s32 a0); /* 0x00298340 */
u8 callee_00298778(u32 a0, u32 a1, u32 a2); /* 0x00298778 */
u8 * callee_002987b8(u8 * a0, u32 a1, u32 a2); /* 0x002987b8 */
u32 callee_002990d4(u32 a0, u32 a1, u8 * a2, u32 a3); /* 0x002990d4 */
u32 callee_00299890(u32 a0, u32 a1, u32 a2); /* 0x00299890 */
u32 callee_002998ac(u32 a0, s32 a1, u32 a2); /* 0x002998ac */
u32 callee_00299be0(u8 * a0); /* 0x00299be0 */
s32 callee_00299cb0(s8 a0); /* 0x00299cb0 */
u32 callee_00299d14(u32 a0, u32 a1); /* 0x00299d14 */
u32 callee_0029a820(u8 * a0); /* 0x0029a820 */
u8 callee_0029c27c(u8 * a0, u32 a1); /* 0x0029c27c */
u8 callee_0029c528(u8 * a0, u32 a1); /* 0x0029c528 */
u8 callee_0029c690(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x0029c690 */
u32 callee_0029c8b8(u8 * a0, u32 a1, u32 a2, u32 a3); /* 0x0029c8b8 */
u32 callee_0029c984(u8 * a0, u32 a1, u32 a2, u32 a3); /* 0x0029c984 */
u8 * callee_0029cdac(u8 * a0); /* 0x0029cdac */
u32 callee_0029dbe4(u8 * a0, u32 a1); /* 0x0029dbe4 */
u32 callee_0029dc2c(u8 * a0, u8 * a1); /* 0x0029dc2c */
u32 callee_0029dde8(u8 * a0, u8 * a1); /* 0x0029dde8 */
u8 * callee_0029f0ec(u8 * a0); /* 0x0029f0ec */
u32 callee_002a03cc(u8 * a0); /* 0x002a03cc */
u32 callee_002a05f8(u32 a0); /* 0x002a05f8 */
u32 callee_002a11e0(u32 a0, u8 * a1, u8 * a2); /* 0x002a11e0 */
u32 callee_002a153c(u32 a0, u8 * a1, u8 * a2); /* 0x002a153c */
u8 * callee_002a1944(u8 * a0); /* 0x002a1944 */
u8 * callee_002a2d68(u8 * a0); /* 0x002a2d68 */
u32 callee_002a3464(u32 a0, u8 * a1, u8 * a2); /* 0x002a3464 */
u8 * callee_002a4168(u8 * a0, u8 * a1, u8 * a2); /* 0x002a4168 */
u32 callee_002a7540(u32 a0); /* 0x002a7540 */
u32 callee_002a75dc(u8 * a0); /* 0x002a75dc */
u32 callee_002a7710(u32 a0, u32 a1); /* 0x002a7710 */
u32 callee_002a7760(u32 a0, s8 a1); /* 0x002a7760 */
u32 callee_002a78a0(u32 a0, u32 a1); /* 0x002a78a0 */
u32 callee_002a78f0(u32 a0, u32 a1); /* 0x002a78f0 */
u32 callee_002a7a8c(u32 a0, u32 a1); /* 0x002a7a8c */
u32 callee_002a7ad4(void); /* 0x002a7ad4 */
u32 callee_002a7f9c(void); /* 0x002a7f9c */
u32 callee_002a8464(void); /* 0x002a8464 */
u32 callee_002abb74(void); /* 0x002abb74 */
u32 callee_002ac22c(u32 a0, u16 a1); /* 0x002ac22c */
u32 callee_002ad2f8(void); /* 0x002ad2f8 */
u32 callee_002ad9b0(u32 a0, u8 a1); /* 0x002ad9b0 */
u32 callee_002afd48(void); /* 0x002afd48 */
u8 * callee_002b29b0(u8 * a0); /* 0x002b29b0 */
u32 callee_003304b0(s32 a0); /* 0x003304b0 */
u32 callee_003304e0(u32 a0); /* 0x003304e0 */
u32 callee_0033057c(u32 a0); /* 0x0033057c */
u32 callee_00331254(s32 a0, u32 a1, u32 a2); /* 0x00331254 */
u32 callee_00331840(u32 a0, u32 a1); /* 0x00331840 */
s32 callee_00331f60(u8 * a0); /* 0x00331f60 */
s32 callee_00331fd8(u8 * a0, u8 * a1); /* 0x00331fd8 */
u8 * callee_00332018(u8 * a0, u32 a1, u32 a2); /* 0x00332018 */
s32 callee_00332170(u8 * a0, u8 * a1, s32 a2); /* 0x00332170 */
u32 callee_00333640(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7); /* 0x00333640 */
u32 callee_0033367c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5); /* 0x0033367c */
u32 callee_00356edc(u32 a0); /* 0x00356edc */
u32 callee_00358078(u8 * a0, s32 a1); /* 0x00358078 */
s32 callee_0035b100(s32 a0); /* 0x0035b100 */
s32 callee_0035c804(u8 * a0, s32 a1); /* 0x0035c804 */
u32 callee_0035e344(s32 a0); /* 0x0035e344 */
u32 callee_0036041c(u8 * a0); /* 0x0036041c */
u32 callee_00360494(u8 * a0); /* 0x00360494 */
u32 callee_00360654(s32 a0); /* 0x00360654 */
float callee_00361f0c(float a0); /* 0x00361f0c */
float callee_003621e8(float a0); /* 0x003621e8 */
float callee_003622c4(float a0); /* 0x003622c4 */
float callee_003623b4(float a0); /* 0x003623b4 */
float callee_003624a0(float a0); /* 0x003624a0 */
float callee_00362524(float a0); /* 0x00362524 */
float callee_00362604(float a0); /* 0x00362604 */
float callee_00362684(float a0); /* 0x00362684 */
u32 callee_00362d54(u32 a0); /* 0x00362d54 */
u32 callee_00362e88(u32 a0); /* 0x00362e88 */
u32 callee_00363418(float a0); /* 0x00363418 */
u32 callee_0036359c(float a0); /* 0x0036359c */
float callee_00363720(float a0, float a1); /* 0x00363720 */
u32 callee_0036cf28(u32 a0); /* 0x0036cf28 */
u32 callee_0036d328(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x0036d328 */
u32 callee_0036dce0(u32 a0); /* 0x0036dce0 */
u32 callee_0036dec8(u32 a0, u32 a1); /* 0x0036dec8 */
u32 callee_00373d5c(s32 a0); /* 0x00373d5c */
u8 * callee_00375a88(u8 * a0, u8 * a1, u32 a2); /* 0x00375a88 */
u8 * callee_00375bac(u8 * a0, u8 * a1, u32 a2); /* 0x00375bac */
u32 callee_00376d4c(void); /* 0x00376d4c */
s32 callee_003786bc(u8 * a0, u8 * a1, u32 a2); /* 0x003786bc */
u8 * callee_00378830(u8 * a0, u8 * a1, u32 a2); /* 0x00378830 */
u32 callee_0037a4cc(u32 a0, u32 a1, u32 a2); /* 0x0037a4cc */
u32 callee_0037a518(u32 a0, u32 a1, u32 a2); /* 0x0037a518 */
u32 callee_0038142c(s32 a0, u32 a1); /* 0x0038142c */
u8 * callee_003815e0(u8 * a0, u8 * a1); /* 0x003815e0 */
u32 callee_003816b0(s32 a0, s32 a1, u32 a2); /* 0x003816b0 */
u8 * callee_00381798(s32 a0, u8 * a1, u8 * a2); /* 0x00381798 */
u32 callee_00381af4(s32 a0, s32 a1, u32 a2, u32 a3); /* 0x00381af4 */
u32 callee_00381eb8(u8 * a0, s32 a1, u32 a2); /* 0x00381eb8 */
u32 callee_00381f30(u8 * a0, s32 a1, u32 a2, u32 a3); /* 0x00381f30 */
u32 callee_003824ec(u8 * a0, u32 a1); /* 0x003824ec */
u32 callee_00382674(u8 * a0, u32 a1, u32 a2); /* 0x00382674 */
u32 callee_00382fb0(u32 a0, u32 a1, u32 a2); /* 0x00382fb0 */
u32 callee_00384f44(u8 * a0, u8 * a1); /* 0x00384f44 */
u32 callee_00384ff8(u8 * a0); /* 0x00384ff8 */
u8 * callee_00385054(u8 * a0, u8 * a1); /* 0x00385054 */
u32 callee_00385124(u32 a0, u32 a1, u32 a2); /* 0x00385124 */
u32 callee_0038603c(u8 * a0, u8 * a1, u32 a2); /* 0x0038603c */
u8 * callee_003864c0(u8 * a0, u8 * a1, u32 a2); /* 0x003864c0 */
u32 callee_0038996c(u8 * a0, u8 * a1, u32 a2, u32 a3); /* 0x0038996c */
u32 callee_003e2154(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x003e2154 */
u8 * callee_003ead1c(u8 * a0, u8 * a1, u32 a2); /* 0x003ead1c */
s32 callee_003f9224(u8 * a0, s8 a1, u32 a2); /* 0x003f9224 */
u32 callee_003fc860(u32 a0, s32 a1); /* 0x003fc860 */
u32 callee_003fcad4(u8 * a0, s32 a1, s32 a2, u32 a3); /* 0x003fcad4 */
s32 callee_00429c4c(s32 a0, s32 a1, s32 a2, u32 a3); /* 0x00429c4c */
u8 * callee_0042a0ac(s32 a0, u8 * a1); /* 0x0042a0ac */
u32 callee_0042a514(u8 * a0, u8 * a1, u8 * a2); /* 0x0042a514 */
u32 callee_0042a8f4(s32 a0, s32 a1, u32 a2); /* 0x0042a8f4 */
u32 callee_0042af40(s32 a0, s32 a1, s32 a2, u8 * a3); /* 0x0042af40 */
u8 * callee_0042b130(u8 * a0, u8 * a1); /* 0x0042b130 */
s32 callee_0042b2e4(u8 * a0, s32 a1, u32 a2); /* 0x0042b2e4 */
u32 callee_0042b9f0(u8 * a0); /* 0x0042b9f0 */
s32 callee_0042ba50(s32 a0, u8 * a1); /* 0x0042ba50 */
s32 callee_0042bb58(s32 a0, u8 * a1); /* 0x0042bb58 */
s32 callee_0042bed8(s32 a0, s32 a1, u8 * a2); /* 0x0042bed8 */
u32 callee_0042c1b0(u32 a0, s32 a1); /* 0x0042c1b0 */
u32 callee_0042c55c(u32 a0, u32 a1, u32 a2); /* 0x0042c55c */
u32 callee_0042c62c(u32 a0, u32 a1, u32 a2); /* 0x0042c62c */
u32 callee_0042c7dc(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x0042c7dc */
u32 callee_0042c980(u8 * a0, u8 * a1, u8 * a2, u8 * a3); /* 0x0042c980 */
u32 callee_0042c9b4(u8 * a0, u32 a1, u32 a2, u32 a3); /* 0x0042c9b4 */

#endif /* R5_29_H */
