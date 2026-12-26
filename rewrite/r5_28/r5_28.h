#ifndef R5_28_H
#define R5_28_H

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

typedef struct R5Obj_00280048_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00280048_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00280048_fourth, field_00) == 0x0, "R5Obj_00280048_fourth field_00");
#endif

typedef struct R5Obj_00280048_value {
    u8 pad_18[0x18];
    u32 field_18;
    s32 field_1c;
} R5Obj_00280048_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00280048_value, field_18) == 0x18, "R5Obj_00280048_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00280048_value, field_1c) == 0x1c, "R5Obj_00280048_value field_1c");
#endif

typedef struct R5Obj_002800f4_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002800f4_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002800f4_fourth, field_00) == 0x0, "R5Obj_002800f4_fourth field_00");
#endif

typedef struct R5Obj_002800f4_value {
    u8 pad_18[0x18];
    u32 field_18;
    s32 field_1c;
} R5Obj_002800f4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002800f4_value, field_18) == 0x18, "R5Obj_002800f4_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002800f4_value, field_1c) == 0x1c, "R5Obj_002800f4_value field_1c");
#endif

typedef struct R5Obj_002801a4_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_002801a4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002801a4_value, field_18) == 0x18, "R5Obj_002801a4_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002801a4_value, field_1c) == 0x1c, "R5Obj_002801a4_value field_1c");
#endif

typedef struct R5Obj_00280440_other {
    s32 field_00;
} R5Obj_00280440_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00280440_other, field_00) == 0x0, "R5Obj_00280440_other field_00");
#endif

typedef struct R5Obj_002805c8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002805c8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002805c8_self, field_00) == 0x0, "R5Obj_002805c8_self field_00");
#endif

typedef struct R5Obj_00280644_other {
    s32 field_00;
} R5Obj_00280644_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00280644_other, field_00) == 0x0, "R5Obj_00280644_other field_00");
#endif

typedef struct R5Obj_00280770_other {
    s32 field_00;
} R5Obj_00280770_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00280770_other, field_00) == 0x0, "R5Obj_00280770_other field_00");
#endif

typedef struct R5Obj_002807dc_value {
    u8 pad_18[0x18];
    s32 field_18;
    void * field_1c;
} R5Obj_002807dc_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002807dc_value, field_18) == 0x18, "R5Obj_002807dc_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002807dc_value, field_1c) == 0x1c, "R5Obj_002807dc_value field_1c");
#endif

typedef struct R5Obj_00280990_value {
    u8 pad_18[0x18];
    u32 field_18;
} R5Obj_00280990_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00280990_value, field_18) == 0x18, "R5Obj_00280990_value field_18");
#endif

typedef struct R5Obj_002809b0_other {
    u32 field_00;
} R5Obj_002809b0_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002809b0_other, field_00) == 0x0, "R5Obj_002809b0_other field_00");
#endif

typedef struct R5Obj_00280a58_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00280a58_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00280a58_self, field_00) == 0x0, "R5Obj_00280a58_self field_00");
#endif

typedef struct R5Obj_00280a98_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00280a98_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00280a98_self, field_00) == 0x0, "R5Obj_00280a98_self field_00");
#endif

typedef struct R5Obj_00280ad8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00280ad8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00280ad8_self, field_00) == 0x0, "R5Obj_00280ad8_self field_00");
#endif

typedef struct R5Obj_00280cd0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
} R5Obj_00280cd0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00280cd0_self, field_00) == 0x0, "R5Obj_00280cd0_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00280cd0_self, field_14) == 0x14, "R5Obj_00280cd0_self field_14");
#endif

typedef struct R5Obj_00280d10_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
} R5Obj_00280d10_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00280d10_self, field_00) == 0x0, "R5Obj_00280d10_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00280d10_self, field_14) == 0x14, "R5Obj_00280d10_self field_14");
#endif

typedef struct R5Obj_00280d50_value {
    u8 pad_14[0x14];
    union {
        u32 m_u32;
        void * m_ptr;
    } field_14;
} R5Obj_00280d50_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00280d50_value, field_14) == 0x14, "R5Obj_00280d50_value field_14");
#endif

typedef struct R5Obj_002810c8_other {
    s32 field_00;
} R5Obj_002810c8_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002810c8_other, field_00) == 0x0, "R5Obj_002810c8_other field_00");
#endif

typedef struct R5Obj_002810c8_self {
    s32 field_00;
    u8 pad_14[0x10];
    union {
        s32 m_s32;
        void * m_ptr;
    } field_14;
} R5Obj_002810c8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002810c8_self, field_00) == 0x0, "R5Obj_002810c8_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002810c8_self, field_14) == 0x14, "R5Obj_002810c8_self field_14");
#endif

typedef struct R5Obj_0028122c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    union {
        u32 m_u32;
        void * m_ptr;
    } field_14;
} R5Obj_0028122c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028122c_self, field_00) == 0x0, "R5Obj_0028122c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028122c_self, field_14) == 0x14, "R5Obj_0028122c_self field_14");
#endif

typedef struct R5Obj_00281278_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    union {
        u32 m_u32;
        void * m_ptr;
    } field_14;
} R5Obj_00281278_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00281278_self, field_00) == 0x0, "R5Obj_00281278_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00281278_self, field_14) == 0x14, "R5Obj_00281278_self field_14");
#endif

typedef struct R5Obj_002812c4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    union {
        u32 m_u32;
        void * m_ptr;
    } field_14;
} R5Obj_002812c4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002812c4_self, field_00) == 0x0, "R5Obj_002812c4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002812c4_self, field_14) == 0x14, "R5Obj_002812c4_self field_14");
#endif

typedef struct R5Obj_002813d0_self {
    s32 field_00;
    u8 pad_14[0x10];
    union {
        s32 m_s32;
        void * m_ptr;
    } field_14;
} R5Obj_002813d0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002813d0_self, field_00) == 0x0, "R5Obj_002813d0_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002813d0_self, field_14) == 0x14, "R5Obj_002813d0_self field_14");
#endif

typedef struct R5Obj_0028148c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
} R5Obj_0028148c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028148c_self, field_00) == 0x0, "R5Obj_0028148c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028148c_self, field_14) == 0x14, "R5Obj_0028148c_self field_14");
#endif

typedef struct R5Obj_0028150c_extra {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_0028150c_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028150c_extra, field_14) == 0x14, "R5Obj_0028150c_extra field_14");
#endif

typedef struct R5Obj_0028150c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
} R5Obj_0028150c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028150c_self, field_00) == 0x0, "R5Obj_0028150c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028150c_self, field_14) == 0x14, "R5Obj_0028150c_self field_14");
#endif

typedef struct R5Obj_00281550_extra {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00281550_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00281550_extra, field_14) == 0x14, "R5Obj_00281550_extra field_14");
#endif

typedef struct R5Obj_00281550_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
} R5Obj_00281550_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00281550_self, field_00) == 0x0, "R5Obj_00281550_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00281550_self, field_14) == 0x14, "R5Obj_00281550_self field_14");
#endif

typedef struct R5Obj_00281594_extra {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00281594_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00281594_extra, field_14) == 0x14, "R5Obj_00281594_extra field_14");
#endif

typedef struct R5Obj_00281594_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00281594_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00281594_value, field_14) == 0x14, "R5Obj_00281594_value field_14");
#endif

typedef struct R5Obj_0028164c_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_0028164c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028164c_value, field_14) == 0x14, "R5Obj_0028164c_value field_14");
#endif

typedef struct R5Obj_00281658_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00281658_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00281658_value, field_14) == 0x14, "R5Obj_00281658_value field_14");
#endif

typedef struct R5Obj_00281674_extra {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00281674_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00281674_extra, field_14) == 0x14, "R5Obj_00281674_extra field_14");
#endif

typedef struct R5Obj_00281674_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00281674_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00281674_value, field_14) == 0x14, "R5Obj_00281674_value field_14");
#endif

typedef struct R5Obj_002816b4_self {
    s32 field_00;
} R5Obj_002816b4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002816b4_self, field_00) == 0x0, "R5Obj_002816b4_self field_00");
#endif

typedef struct R5Obj_00281704_self {
    s32 field_00;
} R5Obj_00281704_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00281704_self, field_00) == 0x0, "R5Obj_00281704_self field_00");
#endif

typedef struct R5Obj_0028183c_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0028183c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028183c_other, field_00) == 0x0, "R5Obj_0028183c_other field_00");
#endif

typedef struct R5Obj_0028183c_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_0028183c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028183c_value, field_14) == 0x14, "R5Obj_0028183c_value field_14");
#endif

typedef struct R5Obj_00281980_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00281980_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00281980_fourth, field_00) == 0x0, "R5Obj_00281980_fourth field_00");
#endif

typedef struct R5Obj_00281a50_other {
    s32 field_00;
} R5Obj_00281a50_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00281a50_other, field_00) == 0x0, "R5Obj_00281a50_other field_00");
#endif

typedef struct R5Obj_00281b7c_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00281b7c_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00281b7c_third, field_00) == 0x0, "R5Obj_00281b7c_third field_00");
#endif

typedef struct R5Obj_00281bf0_extra {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00281bf0_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00281bf0_extra, field_14) == 0x14, "R5Obj_00281bf0_extra field_14");
#endif

typedef struct R5Obj_00281d2c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00281d2c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00281d2c_self, field_00) == 0x0, "R5Obj_00281d2c_self field_00");
#endif

typedef struct R5Obj_00281d78_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00281d78_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00281d78_fourth, field_00) == 0x0, "R5Obj_00281d78_fourth field_00");
#endif

typedef struct R5Obj_00281d78_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00281d78_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00281d78_value, field_14) == 0x14, "R5Obj_00281d78_value field_14");
#endif

typedef struct R5Obj_00281df8_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00281df8_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00281df8_fourth, field_00) == 0x0, "R5Obj_00281df8_fourth field_00");
#endif

typedef struct R5Obj_00281df8_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00281df8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00281df8_value, field_14) == 0x14, "R5Obj_00281df8_value field_14");
#endif

typedef struct R5Obj_00281e78_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00281e78_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00281e78_fourth, field_00) == 0x0, "R5Obj_00281e78_fourth field_00");
#endif

typedef struct R5Obj_00281e78_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00281e78_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00281e78_value, field_14) == 0x14, "R5Obj_00281e78_value field_14");
#endif

typedef struct R5Obj_00281efc_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00281efc_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00281efc_fourth, field_00) == 0x0, "R5Obj_00281efc_fourth field_00");
#endif

typedef struct R5Obj_00281efc_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00281efc_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00281efc_value, field_14) == 0x14, "R5Obj_00281efc_value field_14");
#endif

typedef struct R5Obj_00281fbc_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00281fbc_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00281fbc_fourth, field_00) == 0x0, "R5Obj_00281fbc_fourth field_00");
#endif

typedef struct R5Obj_00281fbc_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00281fbc_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00281fbc_value, field_14) == 0x14, "R5Obj_00281fbc_value field_14");
#endif

typedef struct R5Obj_00282078_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00282078_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00282078_fourth, field_00) == 0x0, "R5Obj_00282078_fourth field_00");
#endif

typedef struct R5Obj_00282078_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00282078_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00282078_value, field_14) == 0x14, "R5Obj_00282078_value field_14");
#endif

typedef struct R5Obj_00282110_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00282110_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00282110_fourth, field_00) == 0x0, "R5Obj_00282110_fourth field_00");
#endif

typedef struct R5Obj_00282110_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00282110_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00282110_value, field_14) == 0x14, "R5Obj_00282110_value field_14");
#endif

typedef struct R5Obj_00282194_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00282194_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00282194_fourth, field_00) == 0x0, "R5Obj_00282194_fourth field_00");
#endif

typedef struct R5Obj_00282194_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00282194_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00282194_value, field_14) == 0x14, "R5Obj_00282194_value field_14");
#endif

typedef struct R5Obj_00282218_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00282218_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00282218_fourth, field_00) == 0x0, "R5Obj_00282218_fourth field_00");
#endif

typedef struct R5Obj_00282218_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00282218_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00282218_value, field_14) == 0x14, "R5Obj_00282218_value field_14");
#endif

typedef struct R5Obj_00282298_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00282298_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00282298_fourth, field_00) == 0x0, "R5Obj_00282298_fourth field_00");
#endif

typedef struct R5Obj_00282298_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00282298_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00282298_value, field_14) == 0x14, "R5Obj_00282298_value field_14");
#endif

typedef struct R5Obj_0028231c_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0028231c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028231c_fourth, field_00) == 0x0, "R5Obj_0028231c_fourth field_00");
#endif

typedef struct R5Obj_0028231c_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_0028231c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028231c_value, field_14) == 0x14, "R5Obj_0028231c_value field_14");
#endif

typedef struct R5Obj_0028239c_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0028239c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028239c_fourth, field_00) == 0x0, "R5Obj_0028239c_fourth field_00");
#endif

typedef struct R5Obj_0028239c_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_0028239c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028239c_value, field_14) == 0x14, "R5Obj_0028239c_value field_14");
#endif

typedef struct R5Obj_00282420_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00282420_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00282420_value, field_14) == 0x14, "R5Obj_00282420_value field_14");
#endif

typedef struct R5Obj_00282468_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00282468_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00282468_value, field_14) == 0x14, "R5Obj_00282468_value field_14");
#endif

typedef struct R5Obj_002824b0_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_002824b0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002824b0_value, field_14) == 0x14, "R5Obj_002824b0_value field_14");
#endif

typedef struct R5Obj_002824f8_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_002824f8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002824f8_value, field_14) == 0x14, "R5Obj_002824f8_value field_14");
#endif

typedef struct R5Obj_0028254c_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_0028254c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028254c_value, field_14) == 0x14, "R5Obj_0028254c_value field_14");
#endif

typedef struct R5Obj_002825a0_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_002825a0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002825a0_value, field_14) == 0x14, "R5Obj_002825a0_value field_14");
#endif

typedef struct R5Obj_002825f4_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_002825f4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002825f4_value, field_14) == 0x14, "R5Obj_002825f4_value field_14");
#endif

typedef struct R5Obj_00282648_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00282648_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00282648_fourth, field_00) == 0x0, "R5Obj_00282648_fourth field_00");
#endif

typedef struct R5Obj_00282648_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00282648_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00282648_value, field_14) == 0x14, "R5Obj_00282648_value field_14");
#endif

typedef struct R5Obj_002826c8_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002826c8_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002826c8_fourth, field_00) == 0x0, "R5Obj_002826c8_fourth field_00");
#endif

typedef struct R5Obj_002826c8_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_002826c8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002826c8_value, field_14) == 0x14, "R5Obj_002826c8_value field_14");
#endif

typedef struct R5Obj_00282748_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00282748_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00282748_fourth, field_00) == 0x0, "R5Obj_00282748_fourth field_00");
#endif

typedef struct R5Obj_00282748_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00282748_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00282748_value, field_14) == 0x14, "R5Obj_00282748_value field_14");
#endif

typedef struct R5Obj_002827c8_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002827c8_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002827c8_fourth, field_00) == 0x0, "R5Obj_002827c8_fourth field_00");
#endif

typedef struct R5Obj_002827c8_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_002827c8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002827c8_value, field_14) == 0x14, "R5Obj_002827c8_value field_14");
#endif

typedef struct R5Obj_00282848_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00282848_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00282848_fourth, field_00) == 0x0, "R5Obj_00282848_fourth field_00");
#endif

typedef struct R5Obj_00282848_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00282848_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00282848_value, field_14) == 0x14, "R5Obj_00282848_value field_14");
#endif

typedef struct R5Obj_002828c8_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_002828c8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002828c8_value, field_14) == 0x14, "R5Obj_002828c8_value field_14");
#endif

typedef struct R5Obj_00282abc_extra {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00282abc_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00282abc_extra, field_14) == 0x14, "R5Obj_00282abc_extra field_14");
#endif

typedef struct R5Obj_00282b58_other {
    s32 field_00;
} R5Obj_00282b58_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00282b58_other, field_00) == 0x0, "R5Obj_00282b58_other field_00");
#endif

typedef struct R5Obj_00282c0c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00282c0c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00282c0c_self, field_00) == 0x0, "R5Obj_00282c0c_self field_00");
#endif

typedef struct R5Obj_00282d34_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00282d34_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00282d34_self, field_00) == 0x0, "R5Obj_00282d34_self field_00");
#endif

typedef struct R5Obj_00282e20_other {
    s32 field_00;
} R5Obj_00282e20_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00282e20_other, field_00) == 0x0, "R5Obj_00282e20_other field_00");
#endif

typedef struct R5Obj_00282e20_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00282e20_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00282e20_value, field_14) == 0x14, "R5Obj_00282e20_value field_14");
#endif

typedef struct R5Obj_00282e70_extra {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00282e70_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00282e70_extra, field_14) == 0x14, "R5Obj_00282e70_extra field_14");
#endif

typedef struct R5Obj_00282f58_other {
    s32 field_00;
} R5Obj_00282f58_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00282f58_other, field_00) == 0x0, "R5Obj_00282f58_other field_00");
#endif

typedef struct R5Obj_00282f58_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00282f58_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00282f58_value, field_14) == 0x14, "R5Obj_00282f58_value field_14");
#endif

typedef struct R5Obj_00282fa8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00282fa8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00282fa8_self, field_00) == 0x0, "R5Obj_00282fa8_self field_00");
#endif

typedef struct R5Obj_00282ff4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00282ff4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00282ff4_self, field_00) == 0x0, "R5Obj_00282ff4_self field_00");
#endif

typedef struct R5Obj_00283084_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00283084_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00283084_self, field_00) == 0x0, "R5Obj_00283084_self field_00");
#endif

typedef struct R5Obj_002830c8_value {
    u8 pad_14[0x14];
    void * field_14;
} R5Obj_002830c8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002830c8_value, field_14) == 0x14, "R5Obj_002830c8_value field_14");
#endif

typedef struct R5Obj_00283208_other {
    s32 field_00;
} R5Obj_00283208_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00283208_other, field_00) == 0x0, "R5Obj_00283208_other field_00");
#endif

typedef struct R5Obj_002833c0_value {
    u8 pad_14[0x14];
    void * field_14;
} R5Obj_002833c0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002833c0_value, field_14) == 0x14, "R5Obj_002833c0_value field_14");
#endif

typedef struct R5Obj_00283510_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00283510_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00283510_self, field_00) == 0x0, "R5Obj_00283510_self field_00");
#endif

typedef struct R5Obj_002836c8_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
} R5Obj_002836c8_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002836c8_other, field_00) == 0x0, "R5Obj_002836c8_other field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002836c8_other, field_14) == 0x14, "R5Obj_002836c8_other field_14");
#endif

typedef struct R5Obj_00283748_extra {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00283748_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00283748_extra, field_14) == 0x14, "R5Obj_00283748_extra field_14");
#endif

typedef struct R5Obj_00283748_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
} R5Obj_00283748_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00283748_self, field_00) == 0x0, "R5Obj_00283748_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00283748_self, field_14) == 0x14, "R5Obj_00283748_self field_14");
#endif

typedef struct R5Obj_0028378c_extra {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_0028378c_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028378c_extra, field_14) == 0x14, "R5Obj_0028378c_extra field_14");
#endif

typedef struct R5Obj_0028378c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
} R5Obj_0028378c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028378c_self, field_00) == 0x0, "R5Obj_0028378c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028378c_self, field_14) == 0x14, "R5Obj_0028378c_self field_14");
#endif

typedef struct R5Obj_002837d0_extra {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_002837d0_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002837d0_extra, field_14) == 0x14, "R5Obj_002837d0_extra field_14");
#endif

typedef struct R5Obj_002837d0_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_002837d0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002837d0_value, field_14) == 0x14, "R5Obj_002837d0_value field_14");
#endif

typedef struct R5Obj_00283814_extra {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00283814_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00283814_extra, field_14) == 0x14, "R5Obj_00283814_extra field_14");
#endif

typedef struct R5Obj_0028382c_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_0028382c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028382c_value, field_14) == 0x14, "R5Obj_0028382c_value field_14");
#endif

typedef struct R5Obj_0028386c_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_0028386c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028386c_value, field_14) == 0x14, "R5Obj_0028386c_value field_14");
#endif

typedef struct R5Obj_00283880_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00283880_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00283880_value, field_14) == 0x14, "R5Obj_00283880_value field_14");
#endif

typedef struct R5Obj_00283894_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00283894_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00283894_value, field_14) == 0x14, "R5Obj_00283894_value field_14");
#endif

typedef struct R5Obj_002838a4_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_002838a4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002838a4_value, field_14) == 0x14, "R5Obj_002838a4_value field_14");
#endif

typedef struct R5Obj_002838c0_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_002838c0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002838c0_value, field_14) == 0x14, "R5Obj_002838c0_value field_14");
#endif

typedef struct R5Obj_002838f8_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_002838f8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002838f8_value, field_14) == 0x14, "R5Obj_002838f8_value field_14");
#endif

typedef struct R5Obj_00283930_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00283930_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00283930_value, field_14) == 0x14, "R5Obj_00283930_value field_14");
#endif

typedef struct R5Obj_00283968_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00283968_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00283968_value, field_14) == 0x14, "R5Obj_00283968_value field_14");
#endif

typedef struct R5Obj_00283984_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00283984_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00283984_value, field_14) == 0x14, "R5Obj_00283984_value field_14");
#endif

typedef struct R5Obj_0028398c_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_0028398c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028398c_value, field_14) == 0x14, "R5Obj_0028398c_value field_14");
#endif

typedef struct R5Obj_002839a8_extra {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_002839a8_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002839a8_extra, field_14) == 0x14, "R5Obj_002839a8_extra field_14");
#endif

typedef struct R5Obj_002839a8_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_002839a8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002839a8_value, field_14) == 0x14, "R5Obj_002839a8_value field_14");
#endif

typedef struct R5Obj_002839e8_self {
    s32 field_00;
} R5Obj_002839e8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002839e8_self, field_00) == 0x0, "R5Obj_002839e8_self field_00");
#endif

typedef struct R5Obj_00283a38_self {
    s32 field_00;
} R5Obj_00283a38_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00283a38_self, field_00) == 0x0, "R5Obj_00283a38_self field_00");
#endif

typedef struct R5Obj_00283b50_extra {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00283b50_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00283b50_extra, field_14) == 0x14, "R5Obj_00283b50_extra field_14");
#endif

typedef struct R5Obj_00283bd4_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00283bd4_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00283bd4_other, field_00) == 0x0, "R5Obj_00283bd4_other field_00");
#endif

typedef struct R5Obj_00283bd4_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00283bd4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00283bd4_value, field_14) == 0x14, "R5Obj_00283bd4_value field_14");
#endif

typedef struct R5Obj_00283c28_other {
    s32 field_00;
} R5Obj_00283c28_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00283c28_other, field_00) == 0x0, "R5Obj_00283c28_other field_00");
#endif

typedef struct R5Obj_00283d58_other {
    s32 field_00;
} R5Obj_00283d58_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00283d58_other, field_00) == 0x0, "R5Obj_00283d58_other field_00");
#endif

typedef struct R5Obj_00283dc4_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00283dc4_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00283dc4_fourth, field_00) == 0x0, "R5Obj_00283dc4_fourth field_00");
#endif

typedef struct R5Obj_00283f4c_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00283f4c_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00283f4c_third, field_00) == 0x0, "R5Obj_00283f4c_third field_00");
#endif

typedef struct R5Obj_00283fc0_extra {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00283fc0_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00283fc0_extra, field_14) == 0x14, "R5Obj_00283fc0_extra field_14");
#endif

typedef struct R5Obj_00284014_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00284014_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284014_self, field_00) == 0x0, "R5Obj_00284014_self field_00");
#endif

typedef struct R5Obj_00284060_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00284060_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284060_fourth, field_00) == 0x0, "R5Obj_00284060_fourth field_00");
#endif

typedef struct R5Obj_00284060_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00284060_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284060_value, field_14) == 0x14, "R5Obj_00284060_value field_14");
#endif

typedef struct R5Obj_002840e0_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002840e0_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002840e0_fourth, field_00) == 0x0, "R5Obj_002840e0_fourth field_00");
#endif

typedef struct R5Obj_002840e0_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_002840e0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002840e0_value, field_14) == 0x14, "R5Obj_002840e0_value field_14");
#endif

typedef struct R5Obj_00284160_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00284160_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284160_fourth, field_00) == 0x0, "R5Obj_00284160_fourth field_00");
#endif

typedef struct R5Obj_00284160_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00284160_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284160_value, field_14) == 0x14, "R5Obj_00284160_value field_14");
#endif

typedef struct R5Obj_002841e0_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002841e0_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002841e0_fourth, field_00) == 0x0, "R5Obj_002841e0_fourth field_00");
#endif

typedef struct R5Obj_002841e0_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_002841e0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002841e0_value, field_14) == 0x14, "R5Obj_002841e0_value field_14");
#endif

typedef struct R5Obj_002842a0_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002842a0_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002842a0_fourth, field_00) == 0x0, "R5Obj_002842a0_fourth field_00");
#endif

typedef struct R5Obj_002842a0_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_002842a0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002842a0_value, field_14) == 0x14, "R5Obj_002842a0_value field_14");
#endif

typedef struct R5Obj_0028436c_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0028436c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028436c_fourth, field_00) == 0x0, "R5Obj_0028436c_fourth field_00");
#endif

typedef struct R5Obj_0028436c_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_0028436c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028436c_value, field_14) == 0x14, "R5Obj_0028436c_value field_14");
#endif

typedef struct R5Obj_002843f8_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002843f8_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002843f8_fourth, field_00) == 0x0, "R5Obj_002843f8_fourth field_00");
#endif

typedef struct R5Obj_002843f8_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_002843f8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002843f8_value, field_14) == 0x14, "R5Obj_002843f8_value field_14");
#endif

typedef struct R5Obj_00284488_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00284488_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284488_fourth, field_00) == 0x0, "R5Obj_00284488_fourth field_00");
#endif

typedef struct R5Obj_00284488_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00284488_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284488_value, field_14) == 0x14, "R5Obj_00284488_value field_14");
#endif

typedef struct R5Obj_00284518_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00284518_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284518_fourth, field_00) == 0x0, "R5Obj_00284518_fourth field_00");
#endif

typedef struct R5Obj_00284518_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00284518_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284518_value, field_14) == 0x14, "R5Obj_00284518_value field_14");
#endif

typedef struct R5Obj_002845a8_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002845a8_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002845a8_fourth, field_00) == 0x0, "R5Obj_002845a8_fourth field_00");
#endif

typedef struct R5Obj_002845a8_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_002845a8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002845a8_value, field_14) == 0x14, "R5Obj_002845a8_value field_14");
#endif

typedef struct R5Obj_00284638_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00284638_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284638_fourth, field_00) == 0x0, "R5Obj_00284638_fourth field_00");
#endif

typedef struct R5Obj_00284638_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00284638_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284638_value, field_14) == 0x14, "R5Obj_00284638_value field_14");
#endif

typedef struct R5Obj_002846c8_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002846c8_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002846c8_fourth, field_00) == 0x0, "R5Obj_002846c8_fourth field_00");
#endif

typedef struct R5Obj_002846c8_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_002846c8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002846c8_value, field_14) == 0x14, "R5Obj_002846c8_value field_14");
#endif

typedef struct R5Obj_00284758_self {
    s32 field_00;
} R5Obj_00284758_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284758_self, field_00) == 0x0, "R5Obj_00284758_self field_00");
#endif

typedef struct R5Obj_002847ac_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_002847ac_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002847ac_value, field_14) == 0x14, "R5Obj_002847ac_value field_14");
#endif

typedef struct R5Obj_002847f4_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_002847f4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002847f4_value, field_14) == 0x14, "R5Obj_002847f4_value field_14");
#endif

typedef struct R5Obj_00284838_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00284838_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284838_value, field_14) == 0x14, "R5Obj_00284838_value field_14");
#endif

typedef struct R5Obj_00284894_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00284894_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284894_value, field_14) == 0x14, "R5Obj_00284894_value field_14");
#endif

typedef struct R5Obj_002848f0_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_002848f0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002848f0_value, field_14) == 0x14, "R5Obj_002848f0_value field_14");
#endif

typedef struct R5Obj_00284948_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00284948_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284948_value, field_14) == 0x14, "R5Obj_00284948_value field_14");
#endif

typedef struct R5Obj_00284b80_other {
    s32 field_00;
} R5Obj_00284b80_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284b80_other, field_00) == 0x0, "R5Obj_00284b80_other field_00");
#endif

typedef struct R5Obj_00284c48_self {
    s32 field_00;
    u8 pad_138[0x134];
    s32 field_138;
    u8 pad_140[0x4];
    s32 field_140;
} R5Obj_00284c48_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284c48_self, field_00) == 0x0, "R5Obj_00284c48_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284c48_self, field_138) == 0x138, "R5Obj_00284c48_self field_138");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284c48_self, field_140) == 0x140, "R5Obj_00284c48_self field_140");
#endif

typedef struct R5Obj_00284d0c_self {
    s32 field_00;
    u8 pad_13c[0x138];
    s32 field_13c;
    s32 field_140;
} R5Obj_00284d0c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284d0c_self, field_00) == 0x0, "R5Obj_00284d0c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284d0c_self, field_13c) == 0x13c, "R5Obj_00284d0c_self field_13c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284d0c_self, field_140) == 0x140, "R5Obj_00284d0c_self field_140");
#endif

typedef struct R5Obj_00284d50_value {
    u8 pad_18[0x18];
    u32 field_18;
    u8 pad_138[0x11c];
    u32 field_138;
    u32 field_13c;
    union {
        u32 m_u32;
        s32 m_s32;
    } field_140;
} R5Obj_00284d50_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284d50_value, field_18) == 0x18, "R5Obj_00284d50_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284d50_value, field_138) == 0x138, "R5Obj_00284d50_value field_138");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284d50_value, field_13c) == 0x13c, "R5Obj_00284d50_value field_13c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284d50_value, field_140) == 0x140, "R5Obj_00284d50_value field_140");
#endif

typedef struct R5Obj_00284da4_self {
    s32 field_00;
    u8 pad_14[0x10];
    s32 field_14;
    u8 pad_13c[0x124];
    s32 field_13c;
    s32 field_140;
} R5Obj_00284da4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284da4_self, field_00) == 0x0, "R5Obj_00284da4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284da4_self, field_14) == 0x14, "R5Obj_00284da4_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284da4_self, field_13c) == 0x13c, "R5Obj_00284da4_self field_13c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284da4_self, field_140) == 0x140, "R5Obj_00284da4_self field_140");
#endif

typedef struct R5Obj_00284e4c_value {
    u8 pad_14[0x14];
    u32 field_14;
    u8 pad_138[0x120];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_138;
    u32 field_13c;
    union {
        u32 m_u32;
        s32 m_s32;
    } field_140;
} R5Obj_00284e4c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284e4c_value, field_14) == 0x14, "R5Obj_00284e4c_value field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284e4c_value, field_138) == 0x138, "R5Obj_00284e4c_value field_138");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284e4c_value, field_13c) == 0x13c, "R5Obj_00284e4c_value field_13c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284e4c_value, field_140) == 0x140, "R5Obj_00284e4c_value field_140");
#endif

typedef struct R5Obj_00284f54_self {
    s32 field_00;
    u8 pad_18[0x14];
    s32 field_18;
    u8 pad_13c[0x120];
    s32 field_13c;
    s32 field_140;
} R5Obj_00284f54_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284f54_self, field_00) == 0x0, "R5Obj_00284f54_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284f54_self, field_18) == 0x18, "R5Obj_00284f54_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284f54_self, field_13c) == 0x13c, "R5Obj_00284f54_self field_13c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284f54_self, field_140) == 0x140, "R5Obj_00284f54_self field_140");
#endif

typedef struct R5Obj_00284fc4_other {
    s32 field_00;
} R5Obj_00284fc4_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00284fc4_other, field_00) == 0x0, "R5Obj_00284fc4_other field_00");
#endif

typedef struct R5Obj_0028517c_other {
    s32 field_00;
} R5Obj_0028517c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028517c_other, field_00) == 0x0, "R5Obj_0028517c_other field_00");
#endif

typedef struct R5Obj_0028517c_self {
    s32 field_00;
    u8 pad_14[0x10];
    s32 field_14;
    s32 field_18;
} R5Obj_0028517c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028517c_self, field_00) == 0x0, "R5Obj_0028517c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028517c_self, field_14) == 0x14, "R5Obj_0028517c_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028517c_self, field_18) == 0x18, "R5Obj_0028517c_self field_18");
#endif

typedef struct R5Obj_00285258_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_1c[0x18];
    u32 field_1c;
    u8 pad_138[0x118];
    u32 field_138;
    u8 pad_144[0x8];
    s8 field_144;
} R5Obj_00285258_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00285258_self, field_00) == 0x0, "R5Obj_00285258_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00285258_self, field_1c) == 0x1c, "R5Obj_00285258_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00285258_self, field_138) == 0x138, "R5Obj_00285258_self field_138");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00285258_self, field_144) == 0x144, "R5Obj_00285258_self field_144");
#endif

typedef struct R5Obj_00285308_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_1c[0x18];
    u32 field_1c;
    u8 pad_138[0x118];
    u32 field_138;
    u8 pad_144[0x8];
    s8 field_144;
} R5Obj_00285308_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00285308_self, field_00) == 0x0, "R5Obj_00285308_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00285308_self, field_1c) == 0x1c, "R5Obj_00285308_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00285308_self, field_138) == 0x138, "R5Obj_00285308_self field_138");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00285308_self, field_144) == 0x144, "R5Obj_00285308_self field_144");
#endif

typedef struct R5Obj_002853a8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_1c[0x18];
    u32 field_1c;
    u8 pad_138[0x118];
    u32 field_138;
    u8 pad_144[0x8];
    s8 field_144;
} R5Obj_002853a8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002853a8_self, field_00) == 0x0, "R5Obj_002853a8_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002853a8_self, field_1c) == 0x1c, "R5Obj_002853a8_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002853a8_self, field_138) == 0x138, "R5Obj_002853a8_self field_138");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002853a8_self, field_144) == 0x144, "R5Obj_002853a8_self field_144");
#endif

typedef struct R5Obj_00285448_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_1c[0x18];
    u32 field_1c;
    u8 pad_138[0x118];
    u32 field_138;
    u32 field_13c;
    u32 field_140;
    u8 field_144;
} R5Obj_00285448_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00285448_self, field_00) == 0x0, "R5Obj_00285448_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00285448_self, field_1c) == 0x1c, "R5Obj_00285448_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00285448_self, field_138) == 0x138, "R5Obj_00285448_self field_138");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00285448_self, field_13c) == 0x13c, "R5Obj_00285448_self field_13c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00285448_self, field_140) == 0x140, "R5Obj_00285448_self field_140");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00285448_self, field_144) == 0x144, "R5Obj_00285448_self field_144");
#endif

typedef struct R5Obj_002855cc_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_1c[0x18];
    u32 field_1c;
    u8 pad_138[0x118];
    u32 field_138;
    u32 field_13c;
    u32 field_140;
    u8 field_144;
} R5Obj_002855cc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002855cc_self, field_00) == 0x0, "R5Obj_002855cc_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002855cc_self, field_1c) == 0x1c, "R5Obj_002855cc_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002855cc_self, field_138) == 0x138, "R5Obj_002855cc_self field_138");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002855cc_self, field_13c) == 0x13c, "R5Obj_002855cc_self field_13c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002855cc_self, field_140) == 0x140, "R5Obj_002855cc_self field_140");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002855cc_self, field_144) == 0x144, "R5Obj_002855cc_self field_144");
#endif

typedef struct R5Obj_00285750_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u32 m_u32;
        void * m_ptr;
    } field_04;
} R5Obj_00285750_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00285750_fourth, field_00) == 0x0, "R5Obj_00285750_fourth field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00285750_fourth, field_04) == 0x4, "R5Obj_00285750_fourth field_04");
#endif

typedef struct R5Obj_00285d64_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00285d64_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00285d64_self, field_00) == 0x0, "R5Obj_00285d64_self field_00");
#endif

typedef struct R5Obj_00285f10_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00285f10_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00285f10_self, field_00) == 0x0, "R5Obj_00285f10_self field_00");
#endif

typedef struct R5Obj_00286034_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00286034_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286034_fourth, field_00) == 0x0, "R5Obj_00286034_fourth field_00");
#endif

typedef struct R5Obj_00286278_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00286278_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286278_self, field_00) == 0x0, "R5Obj_00286278_self field_00");
#endif

typedef struct R5Obj_0028634c_other {
    s32 field_00;
} R5Obj_0028634c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028634c_other, field_00) == 0x0, "R5Obj_0028634c_other field_00");
#endif

typedef struct R5Obj_002863b8_other {
    s32 field_00;
} R5Obj_002863b8_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002863b8_other, field_00) == 0x0, "R5Obj_002863b8_other field_00");
#endif

typedef struct R5Obj_00286464_value {
    u8 pad_18[0x18];
    void * field_18;
} R5Obj_00286464_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286464_value, field_18) == 0x18, "R5Obj_00286464_value field_18");
#endif

typedef struct R5Obj_002864e0_value {
    u8 pad_18[0x18];
    void * field_18;
} R5Obj_002864e0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002864e0_value, field_18) == 0x18, "R5Obj_002864e0_value field_18");
#endif

typedef struct R5Obj_00286650_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00286650_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286650_self, field_00) == 0x0, "R5Obj_00286650_self field_00");
#endif

typedef struct R5Obj_00286690_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00286690_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286690_self, field_00) == 0x0, "R5Obj_00286690_self field_00");
#endif

typedef struct R5Obj_002866d0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002866d0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002866d0_self, field_00) == 0x0, "R5Obj_002866d0_self field_00");
#endif

typedef struct R5Obj_00286838_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_18[0x14];
    u32 field_18;
    u32 field_1c;
} R5Obj_00286838_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286838_self, field_00) == 0x0, "R5Obj_00286838_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286838_self, field_18) == 0x18, "R5Obj_00286838_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286838_self, field_1c) == 0x1c, "R5Obj_00286838_self field_1c");
#endif

typedef struct R5Obj_00286888_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_18[0x14];
    u32 field_18;
    u32 field_1c;
} R5Obj_00286888_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286888_self, field_00) == 0x0, "R5Obj_00286888_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286888_self, field_18) == 0x18, "R5Obj_00286888_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286888_self, field_1c) == 0x1c, "R5Obj_00286888_self field_1c");
#endif

typedef struct R5Obj_002868d8_extra {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_002868d8_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002868d8_extra, field_18) == 0x18, "R5Obj_002868d8_extra field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002868d8_extra, field_1c) == 0x1c, "R5Obj_002868d8_extra field_1c");
#endif

typedef struct R5Obj_002868d8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_18[0x14];
    u32 field_18;
    u32 field_1c;
} R5Obj_002868d8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002868d8_self, field_00) == 0x0, "R5Obj_002868d8_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002868d8_self, field_18) == 0x18, "R5Obj_002868d8_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002868d8_self, field_1c) == 0x1c, "R5Obj_002868d8_self field_1c");
#endif

typedef struct R5Obj_00286924_extra {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_00286924_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286924_extra, field_18) == 0x18, "R5Obj_00286924_extra field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286924_extra, field_1c) == 0x1c, "R5Obj_00286924_extra field_1c");
#endif

typedef struct R5Obj_00286924_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_18[0x14];
    u32 field_18;
    u32 field_1c;
} R5Obj_00286924_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286924_self, field_00) == 0x0, "R5Obj_00286924_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286924_self, field_18) == 0x18, "R5Obj_00286924_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286924_self, field_1c) == 0x1c, "R5Obj_00286924_self field_1c");
#endif

typedef struct R5Obj_00286970_extra {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_00286970_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286970_extra, field_18) == 0x18, "R5Obj_00286970_extra field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286970_extra, field_1c) == 0x1c, "R5Obj_00286970_extra field_1c");
#endif

typedef struct R5Obj_00286970_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_00286970_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286970_value, field_18) == 0x18, "R5Obj_00286970_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286970_value, field_1c) == 0x1c, "R5Obj_00286970_value field_1c");
#endif

typedef struct R5Obj_002869dc_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_002869dc_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002869dc_value, field_18) == 0x18, "R5Obj_002869dc_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002869dc_value, field_1c) == 0x1c, "R5Obj_002869dc_value field_1c");
#endif

typedef struct R5Obj_00286a48_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_00286a48_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286a48_value, field_18) == 0x18, "R5Obj_00286a48_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286a48_value, field_1c) == 0x1c, "R5Obj_00286a48_value field_1c");
#endif

typedef struct R5Obj_00286a6c_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_00286a6c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286a6c_value, field_18) == 0x18, "R5Obj_00286a6c_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286a6c_value, field_1c) == 0x1c, "R5Obj_00286a6c_value field_1c");
#endif

typedef struct R5Obj_00286a90_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_00286a90_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286a90_value, field_18) == 0x18, "R5Obj_00286a90_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286a90_value, field_1c) == 0x1c, "R5Obj_00286a90_value field_1c");
#endif

typedef struct R5Obj_00286ab0_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_00286ab0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286ab0_value, field_18) == 0x18, "R5Obj_00286ab0_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286ab0_value, field_1c) == 0x1c, "R5Obj_00286ab0_value field_1c");
#endif

typedef struct R5Obj_00286ad0_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_00286ad0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286ad0_value, field_18) == 0x18, "R5Obj_00286ad0_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286ad0_value, field_1c) == 0x1c, "R5Obj_00286ad0_value field_1c");
#endif

typedef struct R5Obj_00286af4_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_00286af4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286af4_value, field_18) == 0x18, "R5Obj_00286af4_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286af4_value, field_1c) == 0x1c, "R5Obj_00286af4_value field_1c");
#endif

typedef struct R5Obj_00286b18_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_00286b18_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286b18_value, field_18) == 0x18, "R5Obj_00286b18_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286b18_value, field_1c) == 0x1c, "R5Obj_00286b18_value field_1c");
#endif

typedef struct R5Obj_00286b38_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_00286b38_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286b38_value, field_18) == 0x18, "R5Obj_00286b38_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286b38_value, field_1c) == 0x1c, "R5Obj_00286b38_value field_1c");
#endif

typedef struct R5Obj_00286b58_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_00286b58_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286b58_value, field_18) == 0x18, "R5Obj_00286b58_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286b58_value, field_1c) == 0x1c, "R5Obj_00286b58_value field_1c");
#endif

typedef struct R5Obj_00286b84_self {
    s32 field_00;
} R5Obj_00286b84_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286b84_self, field_00) == 0x0, "R5Obj_00286b84_self field_00");
#endif

typedef struct R5Obj_00286bd4_self {
    s32 field_00;
} R5Obj_00286bd4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286bd4_self, field_00) == 0x0, "R5Obj_00286bd4_self field_00");
#endif

typedef struct R5Obj_00286cec_extra {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_00286cec_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286cec_extra, field_18) == 0x18, "R5Obj_00286cec_extra field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286cec_extra, field_1c) == 0x1c, "R5Obj_00286cec_extra field_1c");
#endif

typedef struct R5Obj_00286d68_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00286d68_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286d68_other, field_00) == 0x0, "R5Obj_00286d68_other field_00");
#endif

typedef struct R5Obj_00286ef0_other {
    s32 field_00;
} R5Obj_00286ef0_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286ef0_other, field_00) == 0x0, "R5Obj_00286ef0_other field_00");
#endif

typedef struct R5Obj_00286f5c_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00286f5c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286f5c_fourth, field_00) == 0x0, "R5Obj_00286f5c_fourth field_00");
#endif

typedef struct R5Obj_00287108_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00287108_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00287108_third, field_00) == 0x0, "R5Obj_00287108_third field_00");
#endif

typedef struct R5Obj_00287180_extra {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_00287180_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00287180_extra, field_18) == 0x18, "R5Obj_00287180_extra field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00287180_extra, field_1c) == 0x1c, "R5Obj_00287180_extra field_1c");
#endif

typedef struct R5Obj_002871d8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002871d8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002871d8_self, field_00) == 0x0, "R5Obj_002871d8_self field_00");
#endif

typedef struct R5Obj_00287224_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00287224_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00287224_fourth, field_00) == 0x0, "R5Obj_00287224_fourth field_00");
#endif

typedef struct R5Obj_00287224_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_00287224_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00287224_value, field_18) == 0x18, "R5Obj_00287224_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00287224_value, field_1c) == 0x1c, "R5Obj_00287224_value field_1c");
#endif

typedef struct R5Obj_002872c8_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002872c8_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002872c8_fourth, field_00) == 0x0, "R5Obj_002872c8_fourth field_00");
#endif

typedef struct R5Obj_002872c8_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_002872c8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002872c8_value, field_18) == 0x18, "R5Obj_002872c8_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002872c8_value, field_1c) == 0x1c, "R5Obj_002872c8_value field_1c");
#endif

typedef struct R5Obj_0028736c_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0028736c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028736c_fourth, field_00) == 0x0, "R5Obj_0028736c_fourth field_00");
#endif

typedef struct R5Obj_0028736c_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_0028736c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028736c_value, field_18) == 0x18, "R5Obj_0028736c_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028736c_value, field_1c) == 0x1c, "R5Obj_0028736c_value field_1c");
#endif

typedef struct R5Obj_00287410_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00287410_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00287410_fourth, field_00) == 0x0, "R5Obj_00287410_fourth field_00");
#endif

typedef struct R5Obj_00287410_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_00287410_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00287410_value, field_18) == 0x18, "R5Obj_00287410_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00287410_value, field_1c) == 0x1c, "R5Obj_00287410_value field_1c");
#endif

typedef struct R5Obj_002874e4_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002874e4_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002874e4_fourth, field_00) == 0x0, "R5Obj_002874e4_fourth field_00");
#endif

typedef struct R5Obj_002874e4_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_002874e4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002874e4_value, field_18) == 0x18, "R5Obj_002874e4_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002874e4_value, field_1c) == 0x1c, "R5Obj_002874e4_value field_1c");
#endif

typedef struct R5Obj_002875d4_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002875d4_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002875d4_fourth, field_00) == 0x0, "R5Obj_002875d4_fourth field_00");
#endif

typedef struct R5Obj_002875d4_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_002875d4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002875d4_value, field_18) == 0x18, "R5Obj_002875d4_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002875d4_value, field_1c) == 0x1c, "R5Obj_002875d4_value field_1c");
#endif

typedef struct R5Obj_00287678_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00287678_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00287678_fourth, field_00) == 0x0, "R5Obj_00287678_fourth field_00");
#endif

typedef struct R5Obj_00287678_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_00287678_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00287678_value, field_18) == 0x18, "R5Obj_00287678_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00287678_value, field_1c) == 0x1c, "R5Obj_00287678_value field_1c");
#endif

typedef struct R5Obj_00287718_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00287718_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00287718_fourth, field_00) == 0x0, "R5Obj_00287718_fourth field_00");
#endif

typedef struct R5Obj_00287718_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_00287718_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00287718_value, field_18) == 0x18, "R5Obj_00287718_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00287718_value, field_1c) == 0x1c, "R5Obj_00287718_value field_1c");
#endif

typedef struct R5Obj_002877b8_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002877b8_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002877b8_fourth, field_00) == 0x0, "R5Obj_002877b8_fourth field_00");
#endif

typedef struct R5Obj_002877b8_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_002877b8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002877b8_value, field_18) == 0x18, "R5Obj_002877b8_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002877b8_value, field_1c) == 0x1c, "R5Obj_002877b8_value field_1c");
#endif

typedef struct R5Obj_00287858_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00287858_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00287858_fourth, field_00) == 0x0, "R5Obj_00287858_fourth field_00");
#endif

typedef struct R5Obj_00287858_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_00287858_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00287858_value, field_18) == 0x18, "R5Obj_00287858_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00287858_value, field_1c) == 0x1c, "R5Obj_00287858_value field_1c");
#endif

typedef struct R5Obj_002878fc_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002878fc_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002878fc_fourth, field_00) == 0x0, "R5Obj_002878fc_fourth field_00");
#endif

typedef struct R5Obj_002878fc_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_002878fc_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002878fc_value, field_18) == 0x18, "R5Obj_002878fc_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002878fc_value, field_1c) == 0x1c, "R5Obj_002878fc_value field_1c");
#endif

typedef struct R5Obj_0028799c_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0028799c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028799c_fourth, field_00) == 0x0, "R5Obj_0028799c_fourth field_00");
#endif

typedef struct R5Obj_0028799c_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_0028799c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028799c_value, field_18) == 0x18, "R5Obj_0028799c_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028799c_value, field_1c) == 0x1c, "R5Obj_0028799c_value field_1c");
#endif

typedef struct R5Obj_00287a3c_self {
    s32 field_00;
} R5Obj_00287a3c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00287a3c_self, field_00) == 0x0, "R5Obj_00287a3c_self field_00");
#endif

typedef struct R5Obj_00287a90_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_00287a90_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00287a90_value, field_18) == 0x18, "R5Obj_00287a90_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00287a90_value, field_1c) == 0x1c, "R5Obj_00287a90_value field_1c");
#endif

typedef struct R5Obj_00287ae4_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_00287ae4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00287ae4_value, field_18) == 0x18, "R5Obj_00287ae4_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00287ae4_value, field_1c) == 0x1c, "R5Obj_00287ae4_value field_1c");
#endif

typedef struct R5Obj_00287f00_other {
    s32 field_00;
} R5Obj_00287f00_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00287f00_other, field_00) == 0x0, "R5Obj_00287f00_other field_00");
#endif

typedef struct R5Obj_00288104_other {
    s32 field_00;
} R5Obj_00288104_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00288104_other, field_00) == 0x0, "R5Obj_00288104_other field_00");
#endif

typedef struct R5Obj_00288104_value {
    u8 pad_78[0x78];
    u32 field_78;
} R5Obj_00288104_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00288104_value, field_78) == 0x78, "R5Obj_00288104_value field_78");
#endif

typedef struct R5Obj_00288174_value {
    u8 pad_18[0x18];
    s32 field_18;
} R5Obj_00288174_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00288174_value, field_18) == 0x18, "R5Obj_00288174_value field_18");
#endif

typedef struct R5Obj_002881ec_other {
    s32 field_00;
} R5Obj_002881ec_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002881ec_other, field_00) == 0x0, "R5Obj_002881ec_other field_00");
#endif

typedef struct R5Obj_00288318_other {
    s32 field_00;
} R5Obj_00288318_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00288318_other, field_00) == 0x0, "R5Obj_00288318_other field_00");
#endif

typedef struct R5Obj_00288384_value {
    u8 pad_30[0x30];
    s32 field_30;
} R5Obj_00288384_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00288384_value, field_30) == 0x30, "R5Obj_00288384_value field_30");
#endif

typedef struct R5Obj_00288424_value {
    u8 pad_30[0x30];
    s32 field_30;
    u8 pad_50[0x1c];
    s32 field_50;
} R5Obj_00288424_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00288424_value, field_30) == 0x30, "R5Obj_00288424_value field_30");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00288424_value, field_50) == 0x50, "R5Obj_00288424_value field_50");
#endif

typedef struct R5Obj_002884f8_value {
    u8 pad_30[0x30];
    s32 field_30;
    u8 pad_50[0x1c];
    s32 field_50;
} R5Obj_002884f8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002884f8_value, field_30) == 0x30, "R5Obj_002884f8_value field_30");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002884f8_value, field_50) == 0x50, "R5Obj_002884f8_value field_50");
#endif

typedef struct R5Obj_002885d0_value {
    u8 pad_30[0x30];
    s32 field_30;
} R5Obj_002885d0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002885d0_value, field_30) == 0x30, "R5Obj_002885d0_value field_30");
#endif

typedef struct R5Obj_00288628_other {
    s32 field_00;
} R5Obj_00288628_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00288628_other, field_00) == 0x0, "R5Obj_00288628_other field_00");
#endif

typedef struct R5Obj_00288628_value {
    u8 pad_30[0x30];
    s32 field_30;
    u8 pad_78[0x44];
    u32 field_78;
} R5Obj_00288628_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00288628_value, field_30) == 0x30, "R5Obj_00288628_value field_30");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00288628_value, field_78) == 0x78, "R5Obj_00288628_value field_78");
#endif

typedef struct R5Obj_00288688_value {
    u8 pad_30[0x30];
    s32 field_30;
} R5Obj_00288688_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00288688_value, field_30) == 0x30, "R5Obj_00288688_value field_30");
#endif

typedef struct R5Obj_0028872c_value {
    u8 pad_38[0x38];
    s32 field_38;
} R5Obj_0028872c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028872c_value, field_38) == 0x38, "R5Obj_0028872c_value field_38");
#endif

typedef struct R5Obj_00288828_value {
    u8 pad_40[0x40];
    s32 field_40;
} R5Obj_00288828_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00288828_value, field_40) == 0x40, "R5Obj_00288828_value field_40");
#endif

typedef struct R5Obj_00288924_value {
    u8 pad_38[0x38];
    s32 field_38;
} R5Obj_00288924_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00288924_value, field_38) == 0x38, "R5Obj_00288924_value field_38");
#endif

typedef struct R5Obj_00288a60_other {
    s32 field_00;
} R5Obj_00288a60_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00288a60_other, field_00) == 0x0, "R5Obj_00288a60_other field_00");
#endif

typedef struct R5Obj_00288a60_self {
    s32 field_00;
    u8 pad_3c[0x38];
    union {
        s32 m_s32;
        void * m_ptr;
    } field_3c;
    union {
        s32 m_s32;
        void * m_ptr;
    } field_40;
} R5Obj_00288a60_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00288a60_self, field_00) == 0x0, "R5Obj_00288a60_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00288a60_self, field_3c) == 0x3c, "R5Obj_00288a60_self field_3c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00288a60_self, field_40) == 0x40, "R5Obj_00288a60_self field_40");
#endif

typedef struct R5Obj_00288ba8_other {
    s32 field_00;
} R5Obj_00288ba8_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00288ba8_other, field_00) == 0x0, "R5Obj_00288ba8_other field_00");
#endif

typedef struct R5Obj_00288ba8_self {
    s32 field_00;
    u8 pad_34[0x30];
    union {
        s32 m_s32;
        void * m_ptr;
    } field_34;
    union {
        s32 m_s32;
        void * m_ptr;
    } field_38;
} R5Obj_00288ba8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00288ba8_self, field_00) == 0x0, "R5Obj_00288ba8_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00288ba8_self, field_34) == 0x34, "R5Obj_00288ba8_self field_34");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00288ba8_self, field_38) == 0x38, "R5Obj_00288ba8_self field_38");
#endif

typedef struct R5Obj_00288cf0_value {
    u8 pad_40[0x40];
    s32 field_40;
} R5Obj_00288cf0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00288cf0_value, field_40) == 0x40, "R5Obj_00288cf0_value field_40");
#endif

typedef struct R5Obj_00288e2c_extra {
    u8 pad_20[0x20];
    u32 field_20;
    u32 field_24;
} R5Obj_00288e2c_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00288e2c_extra, field_20) == 0x20, "R5Obj_00288e2c_extra field_20");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00288e2c_extra, field_24) == 0x24, "R5Obj_00288e2c_extra field_24");
#endif

typedef struct R5Obj_00288e2c_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_00288e2c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00288e2c_self, field_00) == 0x0, "R5Obj_00288e2c_self field_00");
#endif

typedef struct R5Obj_00288e2c_third {
    s32 field_00;
    s32 field_04;
} R5Obj_00288e2c_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00288e2c_third, field_00) == 0x0, "R5Obj_00288e2c_third field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00288e2c_third, field_04) == 0x4, "R5Obj_00288e2c_third field_04");
#endif

typedef struct R5Obj_00289308_extra {
    u8 pad_78[0x78];
    u32 field_78;
} R5Obj_00289308_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00289308_extra, field_78) == 0x78, "R5Obj_00289308_extra field_78");
#endif

typedef struct R5Obj_00289308_third {
    s32 field_00;
} R5Obj_00289308_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00289308_third, field_00) == 0x0, "R5Obj_00289308_third field_00");
#endif

typedef struct R5Obj_00289574_other {
    s32 field_00;
    s32 field_04;
} R5Obj_00289574_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00289574_other, field_00) == 0x0, "R5Obj_00289574_other field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00289574_other, field_04) == 0x4, "R5Obj_00289574_other field_04");
#endif

typedef struct R5Obj_00289574_value {
    u8 pad_20[0x20];
    u32 field_20;
    u32 field_24;
} R5Obj_00289574_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00289574_value, field_20) == 0x20, "R5Obj_00289574_value field_20");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00289574_value, field_24) == 0x24, "R5Obj_00289574_value field_24");
#endif

typedef struct R5Obj_00289ab4_value {
    u8 pad_18[0x18];
    s32 field_18;
    s32 field_1c;
} R5Obj_00289ab4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00289ab4_value, field_18) == 0x18, "R5Obj_00289ab4_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00289ab4_value, field_1c) == 0x1c, "R5Obj_00289ab4_value field_1c");
#endif

typedef struct R5Obj_00289b8c_value {
    u8 pad_18[0x18];
    s32 field_18;
    s32 field_1c;
} R5Obj_00289b8c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00289b8c_value, field_18) == 0x18, "R5Obj_00289b8c_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00289b8c_value, field_1c) == 0x1c, "R5Obj_00289b8c_value field_1c");
#endif

typedef struct R5Obj_00289cb8_other {
    s32 field_00;
} R5Obj_00289cb8_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00289cb8_other, field_00) == 0x0, "R5Obj_00289cb8_other field_00");
#endif

typedef struct R5Obj_00289cb8_value {
    u8 pad_74[0x74];
    s32 field_74;
    u32 field_78;
} R5Obj_00289cb8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00289cb8_value, field_74) == 0x74, "R5Obj_00289cb8_value field_74");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00289cb8_value, field_78) == 0x78, "R5Obj_00289cb8_value field_78");
#endif

typedef struct R5Obj_00289e58_extra {
    u8 pad_28[0x28];
    s32 field_28;
    s32 field_2c;
    u8 pad_44[0x14];
    s32 field_44;
    s32 field_48;
    u8 pad_50[0x4];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_50;
    u8 pad_58[0x4];
    u32 field_58;
    u8 pad_60[0x4];
    u32 field_60;
    u8 pad_68[0x4];
    u32 field_68;
} R5Obj_00289e58_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00289e58_extra, field_28) == 0x28, "R5Obj_00289e58_extra field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00289e58_extra, field_2c) == 0x2c, "R5Obj_00289e58_extra field_2c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00289e58_extra, field_44) == 0x44, "R5Obj_00289e58_extra field_44");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00289e58_extra, field_48) == 0x48, "R5Obj_00289e58_extra field_48");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00289e58_extra, field_50) == 0x50, "R5Obj_00289e58_extra field_50");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00289e58_extra, field_58) == 0x58, "R5Obj_00289e58_extra field_58");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00289e58_extra, field_60) == 0x60, "R5Obj_00289e58_extra field_60");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00289e58_extra, field_68) == 0x68, "R5Obj_00289e58_extra field_68");
#endif

typedef struct R5Obj_00289fc8_value {
    u8 pad_44[0x44];
    s32 field_44;
    s32 field_48;
    u8 pad_50[0x4];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_50;
    u8 pad_60[0xc];
    s32 field_60;
} R5Obj_00289fc8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00289fc8_value, field_44) == 0x44, "R5Obj_00289fc8_value field_44");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00289fc8_value, field_48) == 0x48, "R5Obj_00289fc8_value field_48");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00289fc8_value, field_50) == 0x50, "R5Obj_00289fc8_value field_50");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00289fc8_value, field_60) == 0x60, "R5Obj_00289fc8_value field_60");
#endif

typedef struct R5Obj_0028a090_value {
    u8 pad_58[0x58];
    u32 field_58;
    u8 pad_60[0x4];
    s32 field_60;
} R5Obj_0028a090_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a090_value, field_58) == 0x58, "R5Obj_0028a090_value field_58");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a090_value, field_60) == 0x60, "R5Obj_0028a090_value field_60");
#endif

typedef struct R5Obj_0028a0e8_value {
    u8 pad_48[0x48];
    union {
        s32 m_s32;
        void * m_ptr;
    } field_48;
    void * field_4c;
    union {
        u32 m_u32;
        s32 m_s32;
    } field_50;
} R5Obj_0028a0e8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a0e8_value, field_48) == 0x48, "R5Obj_0028a0e8_value field_48");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a0e8_value, field_4c) == 0x4c, "R5Obj_0028a0e8_value field_4c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a0e8_value, field_50) == 0x50, "R5Obj_0028a0e8_value field_50");
#endif

typedef struct R5Obj_0028a1a4_value {
    u8 pad_50[0x50];
    u32 field_50;
    u8 pad_60[0xc];
    s32 field_60;
} R5Obj_0028a1a4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a1a4_value, field_50) == 0x50, "R5Obj_0028a1a4_value field_50");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a1a4_value, field_60) == 0x60, "R5Obj_0028a1a4_value field_60");
#endif

typedef struct R5Obj_0028a20c_value {
    u8 pad_2c[0x2c];
    s32 field_2c;
    s32 field_30;
    u8 pad_48[0x14];
    union {
        u32 m_u32;
        s32 m_s32;
        void * m_ptr;
    } field_48;
    void * field_4c;
    u32 field_50;
} R5Obj_0028a20c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a20c_value, field_2c) == 0x2c, "R5Obj_0028a20c_value field_2c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a20c_value, field_30) == 0x30, "R5Obj_0028a20c_value field_30");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a20c_value, field_48) == 0x48, "R5Obj_0028a20c_value field_48");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a20c_value, field_4c) == 0x4c, "R5Obj_0028a20c_value field_4c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a20c_value, field_50) == 0x50, "R5Obj_0028a20c_value field_50");
#endif

typedef struct R5Obj_0028a85c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u8 pad_28[0x4];
    u32 field_28;
    u32 field_2c;
    u8 pad_34[0x4];
    u32 field_34;
    u32 field_38;
    u32 field_3c;
    u32 field_40;
    u32 field_44;
    u32 field_48;
    u32 field_4c;
    u32 field_50;
    u32 field_54;
    u32 field_58;
    u32 field_5c;
    u32 field_60;
    u32 field_64;
    u32 field_68;
    u32 field_6c;
    u32 field_70;
    u32 field_74;
    u32 field_78;
} R5Obj_0028a85c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a85c_self, field_00) == 0x0, "R5Obj_0028a85c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a85c_self, field_14) == 0x14, "R5Obj_0028a85c_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a85c_self, field_18) == 0x18, "R5Obj_0028a85c_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a85c_self, field_1c) == 0x1c, "R5Obj_0028a85c_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a85c_self, field_20) == 0x20, "R5Obj_0028a85c_self field_20");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a85c_self, field_28) == 0x28, "R5Obj_0028a85c_self field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a85c_self, field_2c) == 0x2c, "R5Obj_0028a85c_self field_2c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a85c_self, field_34) == 0x34, "R5Obj_0028a85c_self field_34");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a85c_self, field_38) == 0x38, "R5Obj_0028a85c_self field_38");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a85c_self, field_3c) == 0x3c, "R5Obj_0028a85c_self field_3c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a85c_self, field_40) == 0x40, "R5Obj_0028a85c_self field_40");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a85c_self, field_44) == 0x44, "R5Obj_0028a85c_self field_44");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a85c_self, field_48) == 0x48, "R5Obj_0028a85c_self field_48");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a85c_self, field_4c) == 0x4c, "R5Obj_0028a85c_self field_4c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a85c_self, field_50) == 0x50, "R5Obj_0028a85c_self field_50");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a85c_self, field_54) == 0x54, "R5Obj_0028a85c_self field_54");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a85c_self, field_58) == 0x58, "R5Obj_0028a85c_self field_58");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a85c_self, field_5c) == 0x5c, "R5Obj_0028a85c_self field_5c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a85c_self, field_60) == 0x60, "R5Obj_0028a85c_self field_60");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a85c_self, field_64) == 0x64, "R5Obj_0028a85c_self field_64");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a85c_self, field_68) == 0x68, "R5Obj_0028a85c_self field_68");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a85c_self, field_6c) == 0x6c, "R5Obj_0028a85c_self field_6c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a85c_self, field_70) == 0x70, "R5Obj_0028a85c_self field_70");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a85c_self, field_74) == 0x74, "R5Obj_0028a85c_self field_74");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028a85c_self, field_78) == 0x78, "R5Obj_0028a85c_self field_78");
#endif

typedef struct R5Obj_0028aa78_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u8 pad_44[0x24];
    u32 field_44;
    u32 field_48;
    u32 field_4c;
    u8 pad_74[0x24];
    u32 field_74;
} R5Obj_0028aa78_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028aa78_self, field_00) == 0x0, "R5Obj_0028aa78_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028aa78_self, field_14) == 0x14, "R5Obj_0028aa78_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028aa78_self, field_18) == 0x18, "R5Obj_0028aa78_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028aa78_self, field_1c) == 0x1c, "R5Obj_0028aa78_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028aa78_self, field_44) == 0x44, "R5Obj_0028aa78_self field_44");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028aa78_self, field_48) == 0x48, "R5Obj_0028aa78_self field_48");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028aa78_self, field_4c) == 0x4c, "R5Obj_0028aa78_self field_4c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028aa78_self, field_74) == 0x74, "R5Obj_0028aa78_self field_74");
#endif

typedef struct R5Obj_0028ac08_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u8 pad_44[0x24];
    u32 field_44;
    u32 field_48;
    u32 field_4c;
    u8 pad_74[0x24];
    u32 field_74;
} R5Obj_0028ac08_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028ac08_self, field_00) == 0x0, "R5Obj_0028ac08_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028ac08_self, field_14) == 0x14, "R5Obj_0028ac08_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028ac08_self, field_18) == 0x18, "R5Obj_0028ac08_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028ac08_self, field_1c) == 0x1c, "R5Obj_0028ac08_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028ac08_self, field_44) == 0x44, "R5Obj_0028ac08_self field_44");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028ac08_self, field_48) == 0x48, "R5Obj_0028ac08_self field_48");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028ac08_self, field_4c) == 0x4c, "R5Obj_0028ac08_self field_4c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028ac08_self, field_74) == 0x74, "R5Obj_0028ac08_self field_74");
#endif

typedef struct R5Obj_0028ad98_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u8 pad_44[0x24];
    u32 field_44;
    u32 field_48;
    u32 field_4c;
    u8 pad_74[0x24];
    u32 field_74;
} R5Obj_0028ad98_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028ad98_self, field_00) == 0x0, "R5Obj_0028ad98_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028ad98_self, field_14) == 0x14, "R5Obj_0028ad98_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028ad98_self, field_18) == 0x18, "R5Obj_0028ad98_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028ad98_self, field_1c) == 0x1c, "R5Obj_0028ad98_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028ad98_self, field_44) == 0x44, "R5Obj_0028ad98_self field_44");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028ad98_self, field_48) == 0x48, "R5Obj_0028ad98_self field_48");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028ad98_self, field_4c) == 0x4c, "R5Obj_0028ad98_self field_4c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028ad98_self, field_74) == 0x74, "R5Obj_0028ad98_self field_74");
#endif

typedef struct R5Obj_0028c034_fifth {
    s32 field_00;
} R5Obj_0028c034_fifth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028c034_fifth, field_00) == 0x0, "R5Obj_0028c034_fifth field_00");
#endif

typedef struct R5Obj_0028c034_fourth {
    s32 field_00;
} R5Obj_0028c034_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028c034_fourth, field_00) == 0x0, "R5Obj_0028c034_fourth field_00");
#endif

typedef struct R5Obj_0028c034_value {
    u8 pad_20[0x20];
    s32 field_20;
    u8 pad_70[0x4c];
    s32 field_70;
} R5Obj_0028c034_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028c034_value, field_20) == 0x20, "R5Obj_0028c034_value field_20");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028c034_value, field_70) == 0x70, "R5Obj_0028c034_value field_70");
#endif

typedef struct R5Obj_0028c488_other {
    s32 field_00;
} R5Obj_0028c488_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028c488_other, field_00) == 0x0, "R5Obj_0028c488_other field_00");
#endif

typedef struct R5Obj_0028c5b4_value {
    u8 pad_30[0x30];
    s32 field_30;
} R5Obj_0028c5b4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028c5b4_value, field_30) == 0x30, "R5Obj_0028c5b4_value field_30");
#endif

typedef struct R5Obj_0028c644_third {
    s32 field_00;
} R5Obj_0028c644_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028c644_third, field_00) == 0x0, "R5Obj_0028c644_third field_00");
#endif

typedef struct R5Obj_0028c644_value {
    u8 pad_30[0x30];
    s32 field_30;
} R5Obj_0028c644_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028c644_value, field_30) == 0x30, "R5Obj_0028c644_value field_30");
#endif

typedef struct R5Obj_0028c950_self {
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
    u32 field_2c;
} R5Obj_0028c950_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028c950_self, field_00) == 0x0, "R5Obj_0028c950_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028c950_self, field_14) == 0x14, "R5Obj_0028c950_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028c950_self, field_18) == 0x18, "R5Obj_0028c950_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028c950_self, field_1c) == 0x1c, "R5Obj_0028c950_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028c950_self, field_20) == 0x20, "R5Obj_0028c950_self field_20");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028c950_self, field_24) == 0x24, "R5Obj_0028c950_self field_24");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028c950_self, field_28) == 0x28, "R5Obj_0028c950_self field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028c950_self, field_2c) == 0x2c, "R5Obj_0028c950_self field_2c");
#endif

typedef struct R5Obj_0028ca3c_self {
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
    u32 field_2c;
} R5Obj_0028ca3c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028ca3c_self, field_00) == 0x0, "R5Obj_0028ca3c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028ca3c_self, field_14) == 0x14, "R5Obj_0028ca3c_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028ca3c_self, field_18) == 0x18, "R5Obj_0028ca3c_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028ca3c_self, field_1c) == 0x1c, "R5Obj_0028ca3c_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028ca3c_self, field_20) == 0x20, "R5Obj_0028ca3c_self field_20");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028ca3c_self, field_24) == 0x24, "R5Obj_0028ca3c_self field_24");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028ca3c_self, field_28) == 0x28, "R5Obj_0028ca3c_self field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028ca3c_self, field_2c) == 0x2c, "R5Obj_0028ca3c_self field_2c");
#endif

typedef struct R5Obj_0028cb18_self {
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
    u32 field_2c;
} R5Obj_0028cb18_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028cb18_self, field_00) == 0x0, "R5Obj_0028cb18_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028cb18_self, field_14) == 0x14, "R5Obj_0028cb18_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028cb18_self, field_18) == 0x18, "R5Obj_0028cb18_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028cb18_self, field_1c) == 0x1c, "R5Obj_0028cb18_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028cb18_self, field_20) == 0x20, "R5Obj_0028cb18_self field_20");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028cb18_self, field_24) == 0x24, "R5Obj_0028cb18_self field_24");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028cb18_self, field_28) == 0x28, "R5Obj_0028cb18_self field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028cb18_self, field_2c) == 0x2c, "R5Obj_0028cb18_self field_2c");
#endif

typedef struct R5Obj_0028cc48_extra {
    u8 pad_18[0x18];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_18;
    union {
        u32 m_u32;
        s32 m_s32;
    } field_1c;
    u8 pad_24[0x4];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_24;
    union {
        u32 m_u32;
        s32 m_s32;
    } field_28;
} R5Obj_0028cc48_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028cc48_extra, field_18) == 0x18, "R5Obj_0028cc48_extra field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028cc48_extra, field_1c) == 0x1c, "R5Obj_0028cc48_extra field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028cc48_extra, field_24) == 0x24, "R5Obj_0028cc48_extra field_24");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028cc48_extra, field_28) == 0x28, "R5Obj_0028cc48_extra field_28");
#endif

typedef struct R5Obj_0028cc48_self {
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
    u32 field_2c;
} R5Obj_0028cc48_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028cc48_self, field_00) == 0x0, "R5Obj_0028cc48_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028cc48_self, field_14) == 0x14, "R5Obj_0028cc48_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028cc48_self, field_18) == 0x18, "R5Obj_0028cc48_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028cc48_self, field_1c) == 0x1c, "R5Obj_0028cc48_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028cc48_self, field_20) == 0x20, "R5Obj_0028cc48_self field_20");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028cc48_self, field_24) == 0x24, "R5Obj_0028cc48_self field_24");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028cc48_self, field_28) == 0x28, "R5Obj_0028cc48_self field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028cc48_self, field_2c) == 0x2c, "R5Obj_0028cc48_self field_2c");
#endif

typedef struct R5Obj_0028ce90_extra {
    u8 pad_30[0x30];
    u32 field_30;
} R5Obj_0028ce90_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028ce90_extra, field_30) == 0x30, "R5Obj_0028ce90_extra field_30");
#endif

typedef struct R5Obj_0028ce90_value {
    u8 pad_14[0x14];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_14;
} R5Obj_0028ce90_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028ce90_value, field_14) == 0x14, "R5Obj_0028ce90_value field_14");
#endif

typedef struct R5Obj_0028cf2c_self {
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
    u32 field_2c;
    u32 field_30;
} R5Obj_0028cf2c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028cf2c_self, field_00) == 0x0, "R5Obj_0028cf2c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028cf2c_self, field_14) == 0x14, "R5Obj_0028cf2c_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028cf2c_self, field_18) == 0x18, "R5Obj_0028cf2c_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028cf2c_self, field_1c) == 0x1c, "R5Obj_0028cf2c_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028cf2c_self, field_20) == 0x20, "R5Obj_0028cf2c_self field_20");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028cf2c_self, field_24) == 0x24, "R5Obj_0028cf2c_self field_24");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028cf2c_self, field_28) == 0x28, "R5Obj_0028cf2c_self field_28");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028cf2c_self, field_2c) == 0x2c, "R5Obj_0028cf2c_self field_2c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028cf2c_self, field_30) == 0x30, "R5Obj_0028cf2c_self field_30");
#endif

typedef struct R5Obj_0028d914_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_0028d914_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028d914_value, field_14) == 0x14, "R5Obj_0028d914_value field_14");
#endif

typedef struct R5Obj_0028d934_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_0028d934_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028d934_value, field_14) == 0x14, "R5Obj_0028d934_value field_14");
#endif

typedef struct R5Obj_0028d9f4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0028d9f4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028d9f4_self, field_00) == 0x0, "R5Obj_0028d9f4_self field_00");
#endif

typedef struct R5Obj_0028daa8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0028daa8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028daa8_self, field_00) == 0x0, "R5Obj_0028daa8_self field_00");
#endif

typedef struct R5Obj_0028daec_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_0028daec_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028daec_value, field_14) == 0x14, "R5Obj_0028daec_value field_14");
#endif

typedef struct R5Obj_0028ded0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0028ded0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028ded0_self, field_00) == 0x0, "R5Obj_0028ded0_self field_00");
#endif

typedef struct R5Obj_0028df40_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0028df40_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028df40_self, field_00) == 0x0, "R5Obj_0028df40_self field_00");
#endif

typedef struct R5Obj_0028df88_extra {
    u8 pad_14[0x14];
    void * field_14;
} R5Obj_0028df88_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028df88_extra, field_14) == 0x14, "R5Obj_0028df88_extra field_14");
#endif

typedef struct R5Obj_0028e114_self {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
} R5Obj_0028e114_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028e114_self, field_00) == 0x0, "R5Obj_0028e114_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028e114_self, field_04) == 0x4, "R5Obj_0028e114_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028e114_self, field_08) == 0x8, "R5Obj_0028e114_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028e114_self, field_0c) == 0xc, "R5Obj_0028e114_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028e114_self, field_10) == 0x10, "R5Obj_0028e114_self field_10");
#endif

typedef struct R5Obj_0028e23c_other {
    s32 field_00;
} R5Obj_0028e23c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028e23c_other, field_00) == 0x0, "R5Obj_0028e23c_other field_00");
#endif

typedef struct R5Obj_0028e23c_third {
    s32 field_00;
} R5Obj_0028e23c_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028e23c_third, field_00) == 0x0, "R5Obj_0028e23c_third field_00");
#endif

typedef struct R5Obj_0028e3f4_extra {
    u8 pad_0c[0xc];
    s32 field_0c;
    u8 pad_38[0x28];
    s32 field_38;
} R5Obj_0028e3f4_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028e3f4_extra, field_0c) == 0xc, "R5Obj_0028e3f4_extra field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028e3f4_extra, field_38) == 0x38, "R5Obj_0028e3f4_extra field_38");
#endif

typedef struct R5Obj_0028e3f4_self {
    s32 field_00;
} R5Obj_0028e3f4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028e3f4_self, field_00) == 0x0, "R5Obj_0028e3f4_self field_00");
#endif

typedef struct R5Obj_0028e588_other {
    s32 field_00;
} R5Obj_0028e588_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028e588_other, field_00) == 0x0, "R5Obj_0028e588_other field_00");
#endif

typedef struct R5Obj_0028e588_third {
    s32 field_00;
} R5Obj_0028e588_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028e588_third, field_00) == 0x0, "R5Obj_0028e588_third field_00");
#endif

typedef struct R5Obj_0028e588_value {
    u8 pad_38[0x38];
    union {
        s32 m_s32;
        void * m_ptr;
    } field_38;
} R5Obj_0028e588_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028e588_value, field_38) == 0x38, "R5Obj_0028e588_value field_38");
#endif

typedef struct R5Obj_0028e8e8_self {
    s32 field_00;
} R5Obj_0028e8e8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028e8e8_self, field_00) == 0x0, "R5Obj_0028e8e8_self field_00");
#endif

typedef struct R5Obj_0028ea18_value {
    u8 pad_38[0x38];
    union {
        u32 m_u32;
        s32 m_s32;
    } field_38;
} R5Obj_0028ea18_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028ea18_value, field_38) == 0x38, "R5Obj_0028ea18_value field_38");
#endif

typedef struct R5Obj_0028ea9c_fourth {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_0028ea9c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028ea9c_fourth, field_00) == 0x0, "R5Obj_0028ea9c_fourth field_00");
#endif

typedef struct R5Obj_0028ea9c_value {
    u8 pad_38[0x38];
    union {
        s32 m_s32;
        void * m_ptr;
    } field_38;
} R5Obj_0028ea9c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028ea9c_value, field_38) == 0x38, "R5Obj_0028ea9c_value field_38");
#endif

typedef struct R5Obj_0028f0e8_fourth {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_0028f0e8_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028f0e8_fourth, field_00) == 0x0, "R5Obj_0028f0e8_fourth field_00");
#endif

typedef struct R5Obj_0028f0e8_value {
    u8 pad_38[0x38];
    union {
        s32 m_s32;
        void * m_ptr;
    } field_38;
} R5Obj_0028f0e8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028f0e8_value, field_38) == 0x38, "R5Obj_0028f0e8_value field_38");
#endif

typedef struct R5Obj_0028f4c4_value {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_0028f4c4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028f4c4_value, field_04) == 0x4, "R5Obj_0028f4c4_value field_04");
#endif

typedef struct R5Obj_0028f500_extra {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_0028f500_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028f500_extra, field_04) == 0x4, "R5Obj_0028f500_extra field_04");
#endif

typedef struct R5Obj_0028f500_self {
    s32 field_00;
} R5Obj_0028f500_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028f500_self, field_00) == 0x0, "R5Obj_0028f500_self field_00");
#endif

typedef struct R5Obj_0028f578_extra {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_0028f578_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028f578_extra, field_04) == 0x4, "R5Obj_0028f578_extra field_04");
#endif

typedef struct R5Obj_0028f578_self {
    s32 field_00;
} R5Obj_0028f578_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028f578_self, field_00) == 0x0, "R5Obj_0028f578_self field_00");
#endif

typedef struct R5Obj_0028f704_value {
    u8 pad_24[0x24];
    u32 field_24;
} R5Obj_0028f704_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028f704_value, field_24) == 0x24, "R5Obj_0028f704_value field_24");
#endif

typedef struct R5Obj_0028f838_value {
    u8 pad_20[0x20];
    void * field_20;
    union {
        u32 m_u32;
        s32 m_s32;
    } field_24;
} R5Obj_0028f838_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028f838_value, field_20) == 0x20, "R5Obj_0028f838_value field_20");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028f838_value, field_24) == 0x24, "R5Obj_0028f838_value field_24");
#endif

typedef struct R5Obj_0028f944_other {
    s32 field_00;
} R5Obj_0028f944_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028f944_other, field_00) == 0x0, "R5Obj_0028f944_other field_00");
#endif

typedef struct R5Obj_0028f9b0_value {
    u8 pad_1c[0x1c];
    void * field_1c;
} R5Obj_0028f9b0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028f9b0_value, field_1c) == 0x1c, "R5Obj_0028f9b0_value field_1c");
#endif

typedef struct R5Obj_0028fb7c_other {
    s32 field_00;
} R5Obj_0028fb7c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028fb7c_other, field_00) == 0x0, "R5Obj_0028fb7c_other field_00");
#endif

typedef struct R5Obj_0028fcc8_other {
    s32 field_00;
} R5Obj_0028fcc8_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028fcc8_other, field_00) == 0x0, "R5Obj_0028fcc8_other field_00");
#endif

typedef struct R5Obj_0028fcc8_self {
    s32 field_00;
    u8 pad_14[0x10];
    s32 field_14;
    s32 field_18;
} R5Obj_0028fcc8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028fcc8_self, field_00) == 0x0, "R5Obj_0028fcc8_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028fcc8_self, field_14) == 0x14, "R5Obj_0028fcc8_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028fcc8_self, field_18) == 0x18, "R5Obj_0028fcc8_self field_18");
#endif

typedef struct R5Obj_0028fd24_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_24[0x20];
    u32 field_24;
} R5Obj_0028fd24_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028fd24_self, field_00) == 0x0, "R5Obj_0028fd24_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028fd24_self, field_24) == 0x24, "R5Obj_0028fd24_self field_24");
#endif

typedef struct R5Obj_0028fd7c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_24[0x20];
    u32 field_24;
} R5Obj_0028fd7c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028fd7c_self, field_00) == 0x0, "R5Obj_0028fd7c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028fd7c_self, field_24) == 0x24, "R5Obj_0028fd7c_self field_24");
#endif

typedef struct R5Obj_0028fdd4_self {
    s32 field_00;
    u8 pad_14[0x10];
    s32 field_14;
    s32 field_18;
    u8 pad_20[0x4];
    s32 field_20;
} R5Obj_0028fdd4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028fdd4_self, field_00) == 0x0, "R5Obj_0028fdd4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028fdd4_self, field_14) == 0x14, "R5Obj_0028fdd4_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028fdd4_self, field_18) == 0x18, "R5Obj_0028fdd4_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028fdd4_self, field_20) == 0x20, "R5Obj_0028fdd4_self field_20");
#endif

typedef struct R5Obj_0028fe5c_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0028fe5c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028fe5c_fourth, field_00) == 0x0, "R5Obj_0028fe5c_fourth field_00");
#endif

typedef struct R5Obj_0028ff44_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0028ff44_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028ff44_fourth, field_00) == 0x0, "R5Obj_0028ff44_fourth field_00");
#endif

extern u8 r5_sym_0048b614[];
extern u8 r5_sym_0048b77c[];
extern u8 r5_sym_004ad824[];
extern u8 r5_sym_004ad850[];
extern u8 r5_sym_004ad91c[];
extern u8 r5_sym_004ad9bc[];
extern u8 r5_sym_004adee0[];
extern u8 r5_sym_004adf04[];
extern u8 r5_sym_004adf10[];
extern u8 r5_sym_004f2ed8[];
extern u8 r5_sym_004f2f04[];
extern u8 r5_sym_004f2f08[];
extern u8 r5_sym_004f2f14[];
extern u8 r5_sym_004f2f18[];
extern u8 r5_sym_004f2f24[];
extern u8 r5_sym_004f2fa0[];
extern u8 r5_sym_004f2fdc[];
extern u8 r5_sym_004f3014[];
extern u8 r5_sym_004fb4d0[];
extern u8 r5_sym_004fb4ec[];
extern u8 r5_sym_004fb508[];
extern u8 r5_sym_004fb528[];
extern u8 r5_sym_004fb544[];
extern u8 r5_sym_004fb560[];
extern u8 r5_sym_004fb574[];
extern u8 r5_sym_004fb57c[];
extern u8 r5_sym_004fb598[];
extern u8 r5_sym_004fb5b4[];
extern u8 r5_sym_004fb5d0[];
extern u8 r5_sym_004fb5ec[];
extern u8 r5_sym_004fb614[];
extern u8 r5_sym_004fb634[];
extern u8 r5_sym_004fb648[];
extern u8 r5_sym_00570fd0[];
extern u8 r5_sym_00570fdc[];
extern u8 r5_sym_00284c10[];
extern u8 r5_sym_0028f660[];
extern u8 r5_sym_002804d8[];
extern u8 r5_sym_002804fc[];
extern u8 r5_sym_00280c80[];
extern u8 r5_sym_00280ca0[];
extern u8 r5_sym_00280cc4[];
extern u8 r5_sym_00280ed4[];
extern u8 r5_sym_0028145c[];
extern u8 r5_sym_00281480[];
extern u8 r5_sym_00282ab0[];
extern u8 r5_sym_00282d94[];
extern u8 r5_sym_00282db8[];
extern u8 r5_sym_00283678[];
extern u8 r5_sym_00283698[];
extern u8 r5_sym_002836bc[];
extern u8 r5_sym_00284b74[];
extern u8 r5_sym_00284c34[];
extern u8 r5_sym_00285744[];
extern u8 r5_sym_002858dc[];
extern u8 r5_sym_00285900[];
extern u8 r5_sym_00285c90[];
extern u8 r5_sym_00286180[];
extern u8 r5_sym_002861a4[];
extern u8 r5_sym_002867e8[];
extern u8 r5_sym_00286808[];
extern u8 r5_sym_0028682c[];
extern u8 r5_sym_00287ef4[];
extern u8 r5_sym_00287f98[];
extern u8 r5_sym_00287fbc[];
extern u8 r5_sym_0028a634[];
extern u8 r5_sym_0028c370[];
extern u8 r5_sym_0028c394[];
extern u8 r5_sym_0028c7c0[];
extern u8 r5_sym_0028e1b0[];
extern u8 r5_sym_0028e1d4[];
extern u8 r5_sym_0028ef54[];
extern u8 r5_sym_0028f684[];
extern u8 r5_sym_00290448[];
extern u8 r5_dataptr_004b2c98[];
extern u8 r5_dataptr_004b3218[];
extern u8 r5_dataptr_004b4578[];
extern u8 r5_dataptr_004b7f20[];
extern u8 r5_dataptr_004baa58[];
extern u8 r5_dataptr_004baf70[];
extern u8 r5_dataptr_004c9480[];
extern u8 r5_dataptr_004cb110[];
extern u8 r5_dataptr_004cdf30[];
extern u8 r5_dataptr_004ce648[];
extern u8 r5_dataptr_004cf300[];
extern u8 r5_dataptr_004cf438[];
extern u8 r5_dataptr_004cfb28[];
extern u8 r5_dataptr_004d0168[];
extern u8 r5_dataptr_004d02b8[];
extern u8 r5_dataptr_004d03d8[];
extern u8 r5_dataptr_004d1618[];
extern u8 r5_sym_00000000[];
extern u8 r5_str_004adc98[];
extern u8 r5_str_004add6c[];
extern u8 r5_str_004adf14[];
extern u8 r5_str_004adfa8[];
extern u8 r5_str_004ae0a0[];
extern u8 r5_str_004ae0fc[];
extern u8 r5_str_004adea8[];
extern u8 r5_str_004adfb0[];
extern u8 r5_str_004adcc0[];
extern u8 r5_str_004adc50[];
extern u8 r5_str_004adb60[];
extern u8 r5_str_004ada54[];
extern u8 r5_str_004ad9c4[];
extern u8 r5_str_004ad8b4[];
extern u8 r5_str_004ad90c[];
extern u8 r5_str_004adcc8[];
extern u8 r5_str_004ade08[];
extern u8 r5_str_004ae04c[];
extern u8 r5_str_004ad810[];
extern u8 r5_str_004add74[];
extern u8 r5_str_004adee4[];
extern u8 r5_str_004aded8[];
extern u8 r5_str_004ad68c[];
extern u8 r5_str_004ad720[];
extern u8 r5_str_004ad81c[];
extern u8 r5_str_004ad95c[];
extern u8 r5_str_004ad9dc[];
extern u8 r5_str_004adad4[];
extern u8 r5_str_004adb8c[];
extern u8 r5_str_004adbe8[];
extern u8 r5_str_004adf74[];
extern u8 r5_str_004ae08c[];
extern u8 r5_str_004ad808[];
extern u8 r5_str_004ad8c4[];
extern u8 r5_str_004aded0[];
extern u8 r5_str_004add54[];
extern u8 r5_str_004add60[];
extern u8 r5_str_004adef4[];
extern u8 r5_str_004ad8f8[];
extern u8 r5_str_004adc48[];
extern u8 r5_str_004adfd0[];
extern u8 r5_str_004adf08[];
extern u8 r5_str_004ae074[];
extern u8 r5_str_004ae080[];
extern u8 r5_str_004add14[];
extern u8 r5_str_004add38[];
extern u8 r5_str_004ae094[];
extern u8 r5_str_004adf48[];
extern u8 r5_str_004addd4[];
extern u8 r5_str_004adc68[];
extern u8 r5_str_004adbf0[];
extern u8 r5_str_004adb78[];
extern u8 r5_str_004adaa4[];
extern u8 r5_str_004ad9e4[];
extern u8 r5_str_004ad964[];
extern u8 r5_str_004ad8a4[];
extern u8 r5_str_004ad794[];
extern u8 r5_str_004ad710[];

void r5_fn_00280048(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002800f4(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002801a4(u8 *value, u8 *other);
u32 r5_fn_002803a0(u8 *value);
u32 r5_fn_00280440(u8 *value, u8 *other);
void r5_fn_00280510(s32 value, s32 extra);
void r5_fn_00280560(void);
void r5_vtable_init_002805c8(u8 *self, u32 extra, u8 *count, u8 *flags);
u8 r5_fn_00280644(u8 *value, u8 *other);
void r5_fn_002806f0(u8 *value, u8 *extra);
void r5_fn_00280730(u8 *value, u8 *extra);
u32 r5_fn_00280770(u8 *value, u8 *other);
void r5_fn_002807dc(u8 *value, u32 extra2);
void r5_fn_00280890(u8 *value, u32 extra, u32 count, u32 flags);
void r5_getter_00280990(u8 *value, u8 *extra);
void r5_fn_002809b0(u8 *value, u8 *other);
void r5_fn_002809cc(u8 *value);
void r5_vtable_init_00280a58(u8 *self);
void r5_vtable_init_00280a98(u8 *self);
void r5_vtable_init_00280ad8(u8 *self);
void r5_vtable_init_00280cd0(u8 *self, u32 extra);
void r5_vtable_init_00280d10(u8 *self, u32 extra);
void r5_getter_00280d50(u8 *value);
void r5_fn_00280d94(s32 value, s32 extra);
void r5_fn_00280de4(void);
u32 r5_fn_00280ef0(u8 *value, u32 extra);
void r5_fn_00281088(u8 *value, u8 *extra);
void r5_fn_002810c8(u8 *self, u8 *other);
void r5_fn_0028116c(u8 *value, u32 extra);
void r5_fn_002811cc(u8 *value, u32 extra);
void r5_vtable_init_0028122c(u8 *self);
void r5_vtable_init_00281278(u8 *self);
void r5_vtable_init_002812c4(u8 *self);
void r5_fn_00281320(u8 *self, u32 extra2);
void r5_fn_002813d0(u8 *self, u32 extra);
void r5_vtable_init_0028148c(u8 *self, u32 extra);
void r5_vtable_init_0028150c(u8 *self, u8 *extra);
void r5_vtable_init_00281550(u8 *self, u8 *extra);
s32 r5_getter_00281594(u8 *value, u8 *extra);
float r5_ret_0028164c(u8 *value);
void r5_getter_00281658(u8 *value);
void r5_getter_00281674(u8 *value, u8 *extra);
s32 r5_fn_002816b4(u8 *self, u32 extra);
void r5_fn_00281704(u8 *self, u32 extra, u8 *count, u32 flags);
void r5_fn_002817c0(s32 value, s32 extra);
void r5_fn_00281810(void);
void r5_getter_0028183c(u8 *value, u8 *other);
void r5_fn_00281980(u32 value, u32 extra, s32 count, u8 *fourth);
void r5_fn_00281a10(u8 *value, u8 *extra);
u32 r5_fn_00281a50(u8 *value, u8 *other);
void r5_fn_00281abc(u8 *value, u32 extra);
u32 r5_fn_00281b7c(u8 *value, u32 extra, u8 *third);
u32 r5_getter_00281bf0(u8 *value, u8 *extra);
void r5_fn_00281c34(u8 *value);
void r5_fn_00281c88(u8 *value);
void r5_vtable_init_00281d2c(u8 *self);
void r5_fn_00281d78(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_00281df8(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_00281e78(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_00281efc(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_00281fbc(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_00282078(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_00282110(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_00282194(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_00282218(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_00282298(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_0028231c(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_0028239c(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_00282420(u8 *value, u8 *other);
void r5_fn_00282468(u8 *value, u8 *other);
void r5_getter_002824b0(u8 *value, u8 *other);
void r5_fn_002824f8(u8 *value, u8 *other);
void r5_fn_0028254c(u8 *value, u8 *other);
void r5_fn_002825a0(u8 *value, u8 *other);
void r5_fn_002825f4(u8 *value, u8 *other);
void r5_fn_00282648(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002826c8(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_00282748(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002827c8(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_00282848(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002828c8(u8 *value, u8 *other);
u32 r5_getter_00282abc(u8 *value, u8 *extra);
u32 r5_fn_00282b58(u8 *value, u8 *other);
void r5_vtable_init_00282c0c(u8 *self, u32 extra2);
void r5_fn_00282c50(u32 value, u32 extra);
void r5_fn_00282c7c(u32 value, u8 *other);
void r5_vtable_init_00282d34(u8 *self);
void r5_fn_00282dc4(s32 value, s32 extra);
void r5_fn_00282e14(void);
u8 r5_fn_00282e20(u8 *value, u8 *other);
u32 r5_fn_00282e70(u8 *value, u8 *extra);
u8 r5_fn_00282f58(u8 *value, u8 *other);
void r5_vtable_init_00282fa8(u8 *self, u32 extra);
void r5_vtable_init_00282ff4(u8 *self, u32 extra);
void r5_vtable_init_00283084(u8 *self, u8 *extra);
void r5_fn_002830c8(u8 *value, u32 extra2);
u32 r5_vtable_init_0028312c(u32 value, u32 extra, u32 count, u32 flags);
u32 r5_fn_00283208(u8 *value, u8 *other);
void r5_fn_002833c0(u8 *value, u32 extra, u32 count, u32 flags);
void r5_vtable_init_00283510(u8 *self);
void r5_vtable_init_002836c8(u32 value, u8 *other);
void r5_vtable_init_00283748(u8 *self, u8 *extra);
void r5_vtable_init_0028378c(u8 *self, u8 *extra);
s32 r5_getter_002837d0(u8 *value, u8 *extra);
void r5_getter_00283814(u32 value, u8 *extra);
u32 r5_fn_0028382c(u8 *value);
s32 r5_ret_0028386c(u8 *value);
s32 r5_ret_00283880(u8 *value);
s32 r5_ret_00283894(u8 *value);
void r5_getter_002838a4(u8 *value);
u32 r5_fn_002838c0(u8 *value);
u32 r5_fn_002838f8(u8 *value);
u32 r5_fn_00283930(u8 *value);
void r5_getter_00283968(u8 *value);
u32 r5_ret_00283984(u8 *value);
void r5_getter_0028398c(u8 *value);
void r5_getter_002839a8(u8 *value, u8 *extra);
s32 r5_fn_002839e8(u8 *self, u32 extra);
void r5_fn_00283a38(u8 *self, u32 extra, u8 *count, u32 flags);
void r5_fn_00283af4(s32 value, s32 extra);
void r5_fn_00283b44(void);
u32 r5_getter_00283b50(u8 *value, u8 *extra, u32 count, u32 flags);
void r5_getter_00283bd4(u8 *value, u8 *other);
u8 r5_fn_00283c28(u8 *value, u8 *other);
void r5_fn_00283cd8(u8 *value, u8 *extra);
void r5_fn_00283d18(u8 *value, u8 *extra);
u32 r5_fn_00283d58(u8 *value, u8 *other);
void r5_fn_00283dc4(u8 *self, u32 extra, s32 count, u8 *fourth);
void r5_fn_00283e8c(u32 value, u8 *extra);
u32 r5_fn_00283f4c(u8 *value, u32 extra, u8 *third);
u32 r5_getter_00283fc0(u8 *value, u8 *extra);
void r5_vtable_init_00284014(u8 *self);
void r5_fn_00284060(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002840e0(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_00284160(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002841e0(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_002842a0(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_0028436c(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002843f8(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_00284488(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_00284518(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002845a8(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_00284638(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002846c8(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_00284758(u8 *self, u8 *other);
void r5_fn_002847ac(u8 *value, u8 *other);
void r5_getter_002847f4(u8 *value, u8 *other);
void r5_fn_00284838(u8 *value, u8 *other);
void r5_fn_00284894(u8 *value, u8 *other);
void r5_fn_002848f0(u8 *value, u8 *other);
void r5_fn_00284948(u8 *value, u8 *other);
u32 r5_fn_00284b80(u8 *value, u8 *other);
void r5_fn_00284c10(void);
u32 r5_fn_00284c48(u8 *self, s32 extra, u32 count);
s32 r5_fn_00284d0c(u8 *self);
void r5_getter_00284d50(u8 *value);
void r5_fn_00284da4(u8 *self);
void r5_fn_00284de8(u32 extra1);
void r5_fn_00284df0(s32 value, s32 extra);
void r5_fn_00284e40(void);
u32 r5_getter_00284e4c(u8 *value, s32 extra, u32 count);
void r5_fn_00284f54(u8 *self, u32 extra);
u32 r5_fn_00284fc4(u8 *value, u8 *other);
void r5_fn_0028511c(u8 *value, u8 *extra);
u32 r5_fn_0028517c(u8 *self, u8 *other, u32 count);
void r5_vtable_init_00285258(u8 *self);
void r5_vtable_init_00285308(u8 *self);
void r5_vtable_init_002853a8(u8 *self);
void r5_vtable_init_00285448(u8 *self, s32 extra);
void r5_fn_002854c8(u8 *value, u32 extra);
void r5_fn_00285528(u8 *self);
void r5_fn_0028556c(u8 *value, u32 extra);
void r5_vtable_init_002855cc(u8 *self, s32 extra);
void r5_fn_00285750(u8 *self, u32 extra, s32 count, u8 *fourth);
void r5_fn_0028590c(s32 value, s32 extra);
void r5_fn_0028595c(void);
void r5_fn_00285aa0(u8 *value, u8 *extra);
void r5_fn_00285ae0(u8 *value, u8 *extra);
u32 r5_fn_00285b20(u8 *value, s32 extra);
u32 r5_fn_00285b4c(u8 *value, s32 extra);
void r5_vtable_init_00285d64(u8 *self, u8 *extra);
void r5_fn_00285da8(u8 *value, u32 extra);
void r5_fn_00285e08(u8 *self);
void r5_fn_00285eb0(u8 *value, u32 extra);
void r5_vtable_init_00285f10(u8 *self, u8 *extra);
void r5_fn_00285f54(s32 value, u32 extra2);
void r5_fn_00286034(u32 value, u32 extra, s32 count, u8 *fourth);
void r5_fn_002861b8(s32 value, s32 extra);
void r5_fn_00286208(void);
void r5_vtable_init_00286278(u8 *self, u8 *extra, u8 *count);
void r5_fn_002862dc(u8 *value, u32 extra, u32 count);
u32 r5_fn_0028634c(u8 *value, u8 *other);
u8 r5_fn_002863b8(u8 *value, u8 *other);
void r5_fn_00286464(u8 *value, u8 *other);
void r5_fn_002864e0(u8 *value, u32 extra);
void r5_fn_002865a0(u8 *value, u8 *extra);
void r5_fn_002865e0(u8 *value, u32 extra, u32 count);
void r5_vtable_init_00286650(u8 *self);
void r5_vtable_init_00286690(u8 *self);
void r5_vtable_init_002866d0(u8 *self);
void r5_vtable_init_00286838(u8 *self, u32 extra, u32 count, u32 flags);
void r5_vtable_init_00286888(u8 *self, u32 extra, u32 count, u32 flags);
void r5_vtable_init_002868d8(u8 *self, u8 *extra);
void r5_vtable_init_00286924(u8 *self, u8 *extra);
s32 r5_getter_00286970(u8 *value, u8 *extra);
u32 r5_getter_002869dc(u8 *value);
s32 r5_getter_00286a48(u8 *value);
s32 r5_getter_00286a6c(u8 *value);
void r5_getter_00286a90(u8 *value);
void r5_getter_00286ab0(u8 *value);
u8 r5_getter_00286ad0(u8 *value);
u16 r5_getter_00286af4(u8 *value);
void r5_getter_00286b18(u8 *value);
void r5_getter_00286b38(u8 *value);
void r5_getter_00286b58(u8 *value);
s32 r5_fn_00286b84(u8 *self, u32 extra);
void r5_fn_00286bd4(u8 *self, u32 extra, u8 *count, u32 flags);
void r5_fn_00286c90(s32 value, s32 extra);
void r5_fn_00286ce0(void);
u32 r5_getter_00286cec(u8 *value, u8 *extra, u32 count, u32 flags);
void r5_getter_00286d68(u8 *value, u8 *other);
void r5_fn_00286e70(u8 *value, u8 *extra);
void r5_fn_00286eb0(u8 *value, u8 *extra);
u32 r5_fn_00286ef0(u8 *value, u8 *other);
void r5_fn_00286f5c(u8 *self, u32 extra, s32 count, u8 *fourth);
void r5_fn_00287028(u8 *value, u32 extra2, u32 extra3, u32 extra4);
void r5_fn_00287098(u8 *value, u32 extra2, u32 extra3, u32 extra4);
u32 r5_fn_00287108(u8 *value, u32 extra, u8 *third, u32 extra4);
u32 r5_getter_00287180(u8 *value, u8 *extra);
void r5_vtable_init_002871d8(u8 *self);
void r5_getter_00287224(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_002872c8(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_0028736c(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_00287410(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_002874e4(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_002875d4(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_00287678(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_00287718(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_002877b8(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_00287858(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_002878fc(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_0028799c(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_00287a3c(u8 *self, u8 *other);
void r5_getter_00287a90(u8 *value, u8 *other);
void r5_getter_00287ae4(u8 *value, u8 *other);
void r5_getter_00287b2c(u8 *value, u8 *other, u32 extra3, u32 extra4);
void r5_getter_00287b9c(u8 *value, u8 *other, u32 extra3, u32 extra4);
void r5_getter_00287c0c(u8 *value, u8 *other, u32 extra3, u32 extra4);
void r5_getter_00287c94(u8 *value, u8 *other, u32 extra3, u32 extra4);
void r5_fn_00287d1c(u8 *self, u32 extra);
u32 r5_fn_00287f00(u8 *value, u8 *other);
void r5_fn_00288010(s32 value, s32 extra);
void r5_fn_00288060(void);
void r5_getter_002880b4(s32 value, u8 extra);
void r5_getter_00288104(u8 *value, u8 *other);
void r5_getter_00288174(u8 *value);
u8 r5_fn_002881ec(u8 *value, u8 *other);
void r5_fn_00288298(u8 *value, u8 *extra);
void r5_fn_002882d8(u8 *value, u8 *extra);
u32 r5_fn_00288318(u8 *value, u8 *other);
s32 r5_fn_00288384(u8 *value, u32 extra2);
s32 r5_getter_00288424(u8 *value, u32 extra2);
void r5_getter_002884f8(u8 *value, s32 extra);
void r5_fn_002885d0(u8 *value, u32 extra, u8 *count);
void r5_getter_00288628(u8 *value, u8 *other);
s32 r5_fn_00288688(u8 *value, u32 extra2);
void r5_fn_002886e4(u8 *self);
void r5_getter_0028872c(u8 *value, u32 extra);
void r5_getter_00288828(u8 *value, u32 extra);
void r5_getter_00288924(u8 *value, u8 *extra);
void r5_getter_00288a60(u8 *self, u8 *other);
void r5_getter_00288ba8(u8 *self, u8 *other);
void r5_getter_00288cf0(u8 *value, u8 *extra);
u8 * r5_getter_00288e2c(u8 *self, u8 *extra, u8 *third);
void r5_fn_0028914c(u32 value, u8 *extra);
void r5_fn_002891e0(u32 value, u32 extra, u8 *count);
u32 r5_vtable_init_00289308(u8 *value, u8 *extra, u8 *third, u8 *flags, s32 kind);
void r5_getter_00289574(u8 *value, u8 *other, u32 count);
void r5_fn_00289ab4(u8 *value, u8 *extra, u32 count);
void r5_fn_00289b4c(u32 value, u32 extra2);
void r5_fn_00289b8c(u8 *value, u8 *extra);
u32 r5_fn_00289b94(u32 value, s32 extra, u32 count, u32 flags);
void r5_fn_00289bc8(u32 value, u32 extra);
void r5_fn_00289bf8(u32 value, u32 extra);
void r5_fn_00289c28(u32 value, u32 extra);
void r5_fn_00289c58(u32 value, u32 extra);
void r5_fn_00289c88(u32 value, u32 extra);
void r5_getter_00289cb8(u8 *value, u8 *other);
u32 r5_getter_00289e58(u8 *value, u8 *extra);
void r5_getter_00289fc8(u8 *value);
void r5_getter_0028a090(u8 *value);
void r5_getter_0028a0e8(u8 *value, u8 extra);
void r5_getter_0028a1a4(u8 *value);
void r5_getter_0028a20c(u8 *value, u32 extra2);
void r5_vtable_init_0028a85c(u8 *self);
void r5_vtable_init_0028aa78(u8 *self);
void r5_vtable_init_0028ac08(u8 *self);
void r5_vtable_init_0028ad98(u8 *self);
void r5_getter_0028c034(u8 *value, s8 extra, u8 *count, u8 *fourth, u8 *fifth);
void r5_fn_0028c32c(u32 value, u32 extra, u8 *count, u8 *flags);
void r5_fn_0028c3a0(s32 value, s32 extra);
void r5_fn_0028c3f0(void);
u8 r5_fn_0028c488(u8 *value, u8 *other);
void r5_fn_0028c534(u8 *value, u8 *extra);
void r5_fn_0028c574(u8 *value, u8 *extra);
void r5_fn_0028c5b4(u8 *value, s32 extra);
void r5_fn_0028c644(u8 *value, s32 extra, u8 *third);
void r5_vtable_init_0028c950(u8 *self);
void r5_vtable_init_0028ca3c(u8 *self);
void r5_vtable_init_0028cb18(u8 *self);
void r5_vtable_init_0028cc48(u8 *self, u8 *extra);
s32 r5_getter_0028ce90(u8 *value, u8 *extra);
void r5_vtable_init_0028cf2c(u8 *self, u32 extra);
void r5_getter_0028d914(u8 *value, u8 *extra);
void r5_fn_0028d934(u8 *value, u32 extra);
void r5_fn_0028d984(u8 *value);
void r5_vtable_init_0028d9f4(u8 *self, u32 extra, u8 *count);
void r5_fn_0028da38(u8 *value, u32 extra, u32 count);
void r5_vtable_init_0028daa8(u8 *self, u32 extra, u8 *count);
void r5_fn_0028daec(u8 *value, u32 extra);
void r5_fn_0028de1c(u8 *value, u32 extra, u32 count);
void r5_fn_0028de60(u8 *value, u32 extra, u32 count);
void r5_vtable_init_0028ded0(u8 *self);
void r5_vtable_init_0028df40(u8 *self);
u32 r5_fn_0028df88(u8 *value, u8 *extra);
void r5_fn_0028e114(u8 *self, u32 extra, u32 count, u32 flags, u32 kind, u32 index);
u32 r5_fn_0028e12c(u32 extra1, u32 extra2);
void r5_fn_0028e1e0(s32 value, s32 extra);
void r5_fn_0028e230(void);
void r5_fn_0028e23c(u8 *value, u8 *other, u8 *third);
u8 * r5_fn_0028e3f4(u8 *self, u8 *extra);
void r5_fn_0028e588(u8 *value, u8 *other, u8 *third);
void r5_fn_0028e734(u8 *self, u32 extra2);
void r5_fn_0028e7b8(u8 *self, u32 extra, u32 count, u32 flags);
void r5_fn_0028e850(u8 *self, u32 extra, u32 count, u32 flags);
void r5_fn_0028e8e8(u8 *self, u32 extra, u32 count, u32 flags);
void r5_getter_0028ea18(u8 *value);
void r5_fn_0028ea9c(u8 *value, u32 extra, s32 count, u8 *fourth);
void r5_fn_0028f0e8(u8 *value, u32 extra, s32 count, u8 *fourth);
u32 r5_getter_0028f4c4(u8 *value, u32 extra2);
u8 * r5_fn_0028f500(u8 *self, u8 *extra);
u8 * r5_fn_0028f578(u8 *self, u8 *extra);
void r5_fn_0028f660(void);
void r5_fn_0028f6a8(s32 value, s32 extra);
void r5_fn_0028f6f8(void);
void r5_getter_0028f704(u8 *value);
void r5_fn_0028f78c(u32 extra1);
u32 r5_fn_0028f804(u8 *value);
s32 r5_getter_0028f838(u8 *value, s32 extra, s32 count);
u32 r5_fn_0028f944(u8 *value, u8 *other);
void r5_fn_0028f9b0(u8 *value, u32 extra2);
u8 r5_fn_0028fb7c(u8 *value, u8 *other);
u32 r5_fn_0028fcc8(u8 *self, u8 *other);
void r5_vtable_init_0028fd24(u8 *self, u8 *extra);
void r5_vtable_init_0028fd7c(u8 *self, u8 *extra);
u32 r5_fn_0028fdd4(u8 *self);
void r5_fn_0028fe5c(u32 value, u32 extra, s32 count, u8 *fourth);
void r5_fn_0028ff44(u32 value, u32 extra, s32 count, u8 *fourth);

/* callees */
u32 callee_00257930(u8 * a0); /* 0x00257930 */
u32 callee_002579ec(u8 * a0); /* 0x002579ec */
u32 callee_00257a08(s32 a0); /* 0x00257a08 */
u32 callee_00257a78(u8 * a0, u8 * a1); /* 0x00257a78 */
u32 callee_00257ab8(u8 * a0, u8 * a1); /* 0x00257ab8 */
u32 callee_00257ad8(u8 * a0, s32 a1); /* 0x00257ad8 */
u32 callee_00257b7c(u32 a0, u32 a1); /* 0x00257b7c */
u32 callee_00257c20(u32 a0, u32 a1); /* 0x00257c20 */
u32 callee_00258fb8(u8 * a0, u32 a1); /* 0x00258fb8 */
u32 callee_00259354(u8 * a0); /* 0x00259354 */
u32 callee_00259438(u32 a0); /* 0x00259438 */
s32 callee_00259444(s32 a0); /* 0x00259444 */
u32 callee_00259454(s32 a0); /* 0x00259454 */
u32 callee_002594a0(s32 a0, s32 a1); /* 0x002594a0 */
u32 callee_002595a0(u8 * a0, u32 a1); /* 0x002595a0 */
u32 callee_00259638(u8 * a0); /* 0x00259638 */
u32 callee_002596d0(s32 a0); /* 0x002596d0 */
u32 callee_0025d584(s32 a0, u8 * a1); /* 0x0025d584 */
u32 callee_0025eab8(u32 a0); /* 0x0025eab8 */
u32 callee_002601f4(s32 a0, u8 * a1, u32 a2, u32 a3); /* 0x002601f4 */
u32 callee_00261a54(u32 a0); /* 0x00261a54 */
u32 callee_00263270(u32 a0); /* 0x00263270 */
u32 callee_00263de4(u32 a0, u32 a1); /* 0x00263de4 */
u32 callee_00265654(u8 * a0, u32 a1); /* 0x00265654 */
u32 callee_002656e4(u8 * a0); /* 0x002656e4 */
u32 callee_0026572c(u8 * a0, u8 * a1); /* 0x0026572c */
u32 callee_00265d68(u8 * a0); /* 0x00265d68 */
u8 * callee_0026623c(u8 * a0, u8 * a1); /* 0x0026623c */
u32 callee_0026d9f0(u8 * a0); /* 0x0026d9f0 */
u32 callee_0026e308(u8 * a0); /* 0x0026e308 */
s32 callee_002719bc(u8 * a0); /* 0x002719bc */
u32 callee_002719e0(u32 a0, u8 * a1, s32 a2); /* 0x002719e0 */
u32 callee_00271a88(u8 * a0); /* 0x00271a88 */
u32 callee_00271bdc(u8 * a0, u32 a1); /* 0x00271bdc */
u32 callee_00272724(u8 * a0, u32 a1); /* 0x00272724 */
u32 callee_00272aa0(u32 a0); /* 0x00272aa0 */
u32 callee_00272acc(u8 * a0); /* 0x00272acc */
u32 callee_00272f20(u8 * a0, s32 a1); /* 0x00272f20 */
u32 callee_002734b0(u8 * a0, u32 a1, u32 a2); /* 0x002734b0 */
u32 callee_00273ff8(s32 a0); /* 0x00273ff8 */
u32 callee_002740b0(u8 * a0); /* 0x002740b0 */
s32 callee_002741d4(s32 a0, s32 a1); /* 0x002741d4 */
u32 callee_002742d8(u8 * a0, s32 a1); /* 0x002742d8 */
u32 callee_002763d4(s32 a0, s32 a1); /* 0x002763d4 */
u32 callee_00277544(u32 a0, u32 a1, u32 a2); /* 0x00277544 */
s32 callee_00277cc0(s32 a0); /* 0x00277cc0 */
u32 callee_00277db0(s32 a0); /* 0x00277db0 */
u32 callee_00277e18(s32 a0, s32 a1); /* 0x00277e18 */
u32 callee_00277ebc(u32 a0, u32 a1, u32 a2); /* 0x00277ebc */
u8 callee_00277fd0(u8 * a0, u32 a1, u32 a2); /* 0x00277fd0 */
u32 callee_002791f8(s32 a0, u32 a1); /* 0x002791f8 */
u32 callee_00279398(u32 a0); /* 0x00279398 */
u32 callee_002795fc(s32 a0, u8 * a1, u32 a2); /* 0x002795fc */
u32 callee_0027a7e8(u32 a0, u8 * a1, u32 a2); /* 0x0027a7e8 */
u32 callee_0027ad20(u32 a0, u8 * a1, u32 a2, u8 * a3); /* 0x0027ad20 */
u32 callee_0027b3d0(u32 a0, u32 a1, u32 a2, u8 * a3); /* 0x0027b3d0 */
u8 * callee_0027b8e8(u8 * a0, u32 a1, s32 a2, u32 a3); /* 0x0027b8e8 */
u32 callee_0027f160(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x0027f160 */
u32 callee_002804c4(u32 a0, u32 a1); /* 0x002804c4 */
u32 callee_00280510(s32 a0, s32 a1); /* 0x00280510 */
u32 callee_002805c8(u8 * a0, u32 a1, u32 a2, u32 a3); /* 0x002805c8 */
u8 callee_00280644(u32 a0, u8 * a1); /* 0x00280644 */
u32 callee_00280d10(u8 * a0, u32 a1); /* 0x00280d10 */
u32 callee_00280d94(s32 a0, s32 a1); /* 0x00280d94 */
u8 callee_00280f9c(u32 a0, u8 * a1); /* 0x00280f9c */
u32 callee_00281048(u32 a0, u32 a1); /* 0x00281048 */
u32 callee_002811cc(u32 a0, u32 a1); /* 0x002811cc */
u32 callee_00281448(void); /* 0x00281448 */
u32 callee_002814cc(u8 * a0, u32 a1); /* 0x002814cc */
u32 callee_002815d8(s32 a0, u32 a1); /* 0x002815d8 */
u32 callee_002817c0(s32 a0, s32 a1); /* 0x002817c0 */
u8 callee_00281890(u32 a0, u8 * a1); /* 0x00281890 */
u32 callee_00281940(u32 a0, u32 a1); /* 0x00281940 */
u32 callee_00281b1c(u32 a0, u32 a1); /* 0x00281b1c */
u32 callee_00282d80(void); /* 0x00282d80 */
u32 callee_00282dc4(s32 a0, s32 a1); /* 0x00282dc4 */
u32 callee_00282fa8(u8 * a0, u32 a1); /* 0x00282fa8 */
u32 callee_00283684(u32 a0, u32 a1); /* 0x00283684 */
u32 callee_00283708(u32 a0, u8 * a1); /* 0x00283708 */
u32 callee_00283814(u32 a0, s32 a1); /* 0x00283814 */
u32 callee_00283af4(s32 a0, s32 a1); /* 0x00283af4 */
u8 callee_00283c28(u32 a0, u8 * a1); /* 0x00283c28 */
u32 callee_00283cd8(u32 a0, u32 a1); /* 0x00283cd8 */
u32 callee_00283eec(u32 a0, u32 a1); /* 0x00283eec */
u32 callee_00284c04(void); /* 0x00284c04 */
u32 callee_00284da4(u8 * a0); /* 0x00284da4 */
u32 callee_00284df0(s32 a0, s32 a1); /* 0x00284df0 */
u8 callee_00285030(u32 a0, u8 * a1); /* 0x00285030 */
u32 callee_002850dc(u32 a0, u32 a1); /* 0x002850dc */
u32 callee_0028517c(u8 * a0, u8 * a1, u32 a2); /* 0x0028517c */
u32 callee_00285448(u8 * a0, s32 a1); /* 0x00285448 */
u32 callee_002854c8(u32 a0, u32 a1); /* 0x002854c8 */
u32 callee_0028590c(s32 a0, s32 a1); /* 0x0028590c */
u8 callee_002859f4(u32 a0, u8 * a1); /* 0x002859f4 */
u32 callee_00285aa0(u32 a0, u32 a1); /* 0x00285aa0 */
u32 callee_00285d64(u8 * a0, u32 a1); /* 0x00285d64 */
u32 callee_00285da8(u32 a0, u32 a1); /* 0x00285da8 */
u32 callee_00285f54(s32 a0, u32 a1); /* 0x00285f54 */
u32 callee_0028616c(u32 a0, u32 a1); /* 0x0028616c */
u32 callee_002861b8(s32 a0, s32 a1); /* 0x002861b8 */
u32 callee_00286278(u8 * a0, u32 a1, u32 a2); /* 0x00286278 */
u8 callee_002863b8(u32 a0, u8 * a1); /* 0x002863b8 */
u32 callee_002867f4(void); /* 0x002867f4 */
u32 callee_00286888(u8 * a0, u32 a1, u32 a2, u32 a3); /* 0x00286888 */
u32 callee_002869bc(s32 a0, u32 a1, u32 a2, u32 a3); /* 0x002869bc */
u32 callee_00286c90(s32 a0, s32 a1); /* 0x00286c90 */
u8 callee_00286dc0(u32 a0, u8 * a1); /* 0x00286dc0 */
u32 callee_00286e70(u32 a0, u32 a1); /* 0x00286e70 */
u32 callee_00287098(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x00287098 */
u32 callee_00287f84(u32 a0, u32 a1); /* 0x00287f84 */
u32 callee_00287fe8(s32 a0); /* 0x00287fe8 */
u32 callee_00288010(s32 a0, s32 a1); /* 0x00288010 */
u32 callee_00288174(s32 a0); /* 0x00288174 */
u8 callee_002881ec(u32 a0, u8 * a1); /* 0x002881ec */
u32 callee_002885d0(s32 a0, u32 a1, u32 a2); /* 0x002885d0 */
u32 callee_00288628(s32 a0, u8 * a1); /* 0x00288628 */
s32 callee_00288688(s32 a0); /* 0x00288688 */
u8 * callee_00288e2c(u8 * a0, s32 a1, u8 * a2); /* 0x00288e2c */
u32 callee_00289308(u32 a0, s32 a1, u8 * a2, u32 a3, s32 a4); /* 0x00289308 */
u32 callee_00289574(s32 a0, u8 * a1, u32 a2); /* 0x00289574 */
u32 callee_00289ab4(s32 a0, u32 a1, u32 a2); /* 0x00289ab4 */
u32 callee_00289b4c(u32 a0, u32 a1); /* 0x00289b4c */
u32 callee_00289b94(u32 a0, s32 a1, u32 a2, u32 a3); /* 0x00289b94 */
u32 callee_00289bf8(u32 a0, u32 a1); /* 0x00289bf8 */
u32 callee_00289fc8(s32 a0); /* 0x00289fc8 */
u32 callee_0028a0e8(s32 a0, u8 a1); /* 0x0028a0e8 */
u32 callee_0028ba4c(s32 a0, u32 a1, u32 a2); /* 0x0028ba4c */
u32 callee_0028c034(s32 a0, s8 a1, u32 a2, u8 * a3, u8 * a4); /* 0x0028c034 */
u32 callee_0028c32c(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x0028c32c */
u32 callee_0028c35c(u32 a0, u32 a1); /* 0x0028c35c */
u32 callee_0028c3a0(s32 a0, s32 a1); /* 0x0028c3a0 */
u8 callee_0028c488(u32 a0, u8 * a1); /* 0x0028c488 */
u32 callee_0028c644(s32 a0, s32 a1, u8 * a2); /* 0x0028c644 */
s32 callee_0028c7cc(s32 a0, u32 a1); /* 0x0028c7cc */
u32 callee_0028c888(s32 a0); /* 0x0028c888 */
u32 callee_0028cfe4(u8 * a0, u32 a1); /* 0x0028cfe4 */
u32 callee_0028d9f4(u8 * a0, u32 a1, u32 a2); /* 0x0028d9f4 */
u32 callee_0028da38(u32 a0, u32 a1, u32 a2); /* 0x0028da38 */
s32 callee_0028e0e0(s32 a0); /* 0x0028e0e0 */
u32 callee_0028e114(u8 * a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5); /* 0x0028e114 */
u32 callee_0028e12c(void); /* 0x0028e12c */
u32 callee_0028e1e0(s32 a0, s32 a1); /* 0x0028e1e0 */
u8 * callee_0028e3f4(u8 * a0, s32 a1); /* 0x0028e3f4 */
u32 callee_0028e548(u32 a0, u32 a1); /* 0x0028e548 */
u32 callee_0028f654(u32 a0, u32 a1); /* 0x0028f654 */
u32 callee_0028f6a8(s32 a0, s32 a1); /* 0x0028f6a8 */
u32 callee_0028f704(s32 a0); /* 0x0028f704 */
u32 callee_0028fc88(u32 a0, u32 a1); /* 0x0028fc88 */
u32 callee_0028fcc8(u8 * a0, u8 * a1); /* 0x0028fcc8 */
u32 callee_0028fdd4(u8 * a0); /* 0x0028fdd4 */
u32 callee_00290a28(s32 a0, u32 a1, s32 a2); /* 0x00290a28 */
u32 callee_00290ce8(u32 a0); /* 0x00290ce8 */
u32 callee_002911b8(u32 a0, u32 a1); /* 0x002911b8 */
u32 callee_00293a6c(u32 a0, u8 a1); /* 0x00293a6c */
s32 callee_00297c30(s32 a0); /* 0x00297c30 */
u8 * callee_002980a8(u8 * a0, s32 a1, s8 a2); /* 0x002980a8 */
u32 callee_00298d70(u32 a0, u32 a1, u8 * a2); /* 0x00298d70 */
u32 callee_00299d14(u32 a0); /* 0x00299d14 */
u32 callee_0029e2bc(u32 a0, u8 * a1); /* 0x0029e2bc */
u32 callee_002a7540(u32 a0); /* 0x002a7540 */
u32 callee_002a75dc(u8 * a0); /* 0x002a75dc */
u32 callee_002a7710(u32 a0, u32 a1); /* 0x002a7710 */
u32 callee_002a78a0(u32 a0, u32 a1); /* 0x002a78a0 */
u32 callee_002a7940(u32 a0); /* 0x002a7940 */
u32 callee_002a7a8c(u32 a0, u32 a1); /* 0x002a7a8c */
u32 callee_002aa358(u32 a0, s32 a1); /* 0x002aa358 */
u32 callee_002aa5f0(s32 a0, u32 a1); /* 0x002aa5f0 */
u32 callee_002aa678(s32 a0, u32 a1, u32 a2); /* 0x002aa678 */
u32 callee_002aab30(u8 * a0, u8 * a1, u32 a2, u32 a3, u32 a4, u32 a5); /* 0x002aab30 */
u32 callee_002aabf0(u8 * a0, u8 * a1, u32 a2, u32 a3, u32 a4, u32 a5); /* 0x002aabf0 */
u32 callee_002b10fc(u8 * a0); /* 0x002b10fc */
u32 callee_00308508(u32 a0, u32 a1); /* 0x00308508 */
u64 callee_0030856c(u32 a0); /* 0x0030856c */
u64 callee_003085c0(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x003085c0 */
u32 callee_00308650(u32 a0, u32 a1); /* 0x00308650 */
u32 callee_00308778(s32 a0); /* 0x00308778 */
u32 callee_00308808(u8 * a0); /* 0x00308808 */
u32 callee_0030899c(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x0030899c */
u32 callee_00308c04(u8 * a0); /* 0x00308c04 */
u32 callee_00331254(s32 a0, u32 a1, u32 a2); /* 0x00331254 */
s32 callee_00331f60(u8 * a0); /* 0x00331f60 */
s32 callee_00332170(u8 * a0, u8 * a1, s32 a2); /* 0x00332170 */
u32 callee_0033367c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5); /* 0x0033367c */
u32 callee_00358078(u8 * a0, s32 a1); /* 0x00358078 */
u32 callee_00358094(u8 * a0); /* 0x00358094 */
s32 callee_0035b100(s32 a0); /* 0x0035b100 */
s32 callee_0035c804(u8 * a0, s32 a1); /* 0x0035c804 */
u32 callee_0035e344(s32 a0); /* 0x0035e344 */
u32 callee_0036061c(u32 a0); /* 0x0036061c */
u32 callee_00360654(s32 a0); /* 0x00360654 */
u64 callee_0036283c(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x0036283c */
u32 callee_0036328c(u32 a0, float a1); /* 0x0036328c */
float callee_00363720(float a0, float a1); /* 0x00363720 */
s32 callee_0036b110(u32 a0, u32 a1); /* 0x0036b110 */
u64 callee_0036b1b8(u32 a0, u32 a1); /* 0x0036b1b8 */
u32 callee_0036b300(u32 a0, u32 a1); /* 0x0036b300 */
u64 callee_0036b37c(u32 a0); /* 0x0036b37c */
u32 callee_0036b4d0(float a0); /* 0x0036b4d0 */
u32 callee_0036cf28(u32 a0); /* 0x0036cf28 */
u32 callee_0036d2b0(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x0036d2b0 */
u32 callee_0036d328(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x0036d328 */
u32 callee_0036d394(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x0036d394 */
u32 callee_0036d720(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x0036d720 */
u32 callee_0036d980(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x0036d980 */
u32 callee_0036da08(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x0036da08 */
u32 callee_0036da90(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x0036da90 */
u32 callee_0036db30(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x0036db30 */
u32 callee_0036dbd0(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x0036dbd0 */
u32 callee_0036dc58(u32 a0, u32 a1, u32 a2, u32 a3); /* 0x0036dc58 */
u32 callee_0036dce0(u32 a0); /* 0x0036dce0 */
u32 callee_0036ddc8(u32 a0, u32 a1); /* 0x0036ddc8 */
u32 callee_0036dec8(u32 a0, u32 a1); /* 0x0036dec8 */
u8 * callee_00375a88(u8 * a0, u8 * a1, u32 a2); /* 0x00375a88 */
u32 callee_0038142c(s32 a0, u32 a1); /* 0x0038142c */
u8 * callee_003815e0(u8 * a0, u8 * a1); /* 0x003815e0 */
u32 callee_00381eb8(u8 * a0, s32 a1, u32 a2); /* 0x00381eb8 */
u32 callee_00384f44(u8 * a0, u8 * a1); /* 0x00384f44 */
u8 * callee_003864c0(u8 * a0, u8 * a1, u32 a2); /* 0x003864c0 */
s32 callee_003fa7d0(s32 a0, u8 * a1); /* 0x003fa7d0 */
s32 callee_003fabac(s32 a0, s32 a1, u8 * a2); /* 0x003fabac */
u32 callee_003fc860(u32 a0, s32 a1); /* 0x003fc860 */
u32 callee_00426a30(s32 a0, s32 a1, u32 a2); /* 0x00426a30 */
u32 callee_00426a40(s32 a0, s32 a1, u32 a2); /* 0x00426a40 */
u8 * callee_00426a50(u8 * a0, u8 * a1, u8 * a2, u32 a3); /* 0x00426a50 */
u32 callee_00426b00(u8 * a0); /* 0x00426b00 */
u32 callee_00426b4c(u8 * a0); /* 0x00426b4c */
u32 callee_00426b98(u8 * a0); /* 0x00426b98 */
u32 callee_00426be4(u8 * a0, u8 * a1, u8 * a2); /* 0x00426be4 */
u32 callee_00426d44(s32 a0, s32 a1, u32 a2); /* 0x00426d44 */
u32 callee_00426e8c(s32 a0, s32 a1, u32 a2); /* 0x00426e8c */
s32 callee_00426ed8(s32 a0, s32 a1, s32 a2, u32 a3); /* 0x00426ed8 */
u32 callee_00426f5c(u8 * a0); /* 0x00426f5c */
s32 callee_00427010(s32 a0, u8 * a1); /* 0x00427010 */
u32 callee_004270d4(u8 * a0, u8 * a1, u8 * a2); /* 0x004270d4 */
u32 callee_00427298(u8 * a0, u8 * a1, u32 a2); /* 0x00427298 */
u32 callee_00427458(u8 * a0); /* 0x00427458 */
u8 * callee_0042754c(u8 * a0, u8 * a1); /* 0x0042754c */
u32 callee_00427a70(u32 a0, s32 a1); /* 0x00427a70 */

#endif /* R5_28_H */
