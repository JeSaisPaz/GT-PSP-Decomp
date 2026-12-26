#ifndef R5_LEAVES_H
#define R5_LEAVES_H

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

typedef struct R5Obj_00261288_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
    u32 field_08;
} R5Obj_00261288_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261288_self, field_00) == 0x0, "R5Obj_00261288_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261288_self, field_04) == 0x4, "R5Obj_00261288_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261288_self, field_08) == 0x8, "R5Obj_00261288_self field_08");
#endif

typedef struct R5Obj_00261304_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00261304_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261304_self, field_00) == 0x0, "R5Obj_00261304_self field_00");
#endif

typedef struct R5Obj_00261560_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
} R5Obj_00261560_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261560_self, field_00) == 0x0, "R5Obj_00261560_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261560_self, field_04) == 0x4, "R5Obj_00261560_self field_04");
#endif

typedef struct R5Obj_00261600_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00261600_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261600_self, field_00) == 0x0, "R5Obj_00261600_self field_00");
#endif

typedef struct R5Obj_002616d4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002616d4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002616d4_self, field_00) == 0x0, "R5Obj_002616d4_self field_00");
#endif

typedef struct R5Obj_00261964_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
    u32 field_08;
} R5Obj_00261964_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261964_self, field_00) == 0x0, "R5Obj_00261964_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261964_self, field_04) == 0x4, "R5Obj_00261964_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261964_self, field_08) == 0x8, "R5Obj_00261964_self field_08");
#endif

typedef struct R5Obj_002619e0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002619e0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002619e0_self, field_00) == 0x0, "R5Obj_002619e0_self field_00");
#endif

typedef struct R5Obj_00261a2c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
    u32 field_08;
} R5Obj_00261a2c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261a2c_self, field_00) == 0x0, "R5Obj_00261a2c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261a2c_self, field_04) == 0x4, "R5Obj_00261a2c_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261a2c_self, field_08) == 0x8, "R5Obj_00261a2c_self field_08");
#endif

typedef struct R5Obj_00261aa8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00261aa8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261aa8_self, field_00) == 0x0, "R5Obj_00261aa8_self field_00");
#endif

typedef struct R5Obj_00261af4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
    u32 field_08;
} R5Obj_00261af4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261af4_self, field_00) == 0x0, "R5Obj_00261af4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261af4_self, field_04) == 0x4, "R5Obj_00261af4_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261af4_self, field_08) == 0x8, "R5Obj_00261af4_self field_08");
#endif

typedef struct R5Obj_00261b70_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00261b70_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261b70_self, field_00) == 0x0, "R5Obj_00261b70_self field_00");
#endif

typedef struct R5Obj_00261bbc_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
    u32 field_08;
} R5Obj_00261bbc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261bbc_self, field_00) == 0x0, "R5Obj_00261bbc_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261bbc_self, field_04) == 0x4, "R5Obj_00261bbc_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261bbc_self, field_08) == 0x8, "R5Obj_00261bbc_self field_08");
#endif

typedef struct R5Obj_00261c38_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00261c38_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261c38_self, field_00) == 0x0, "R5Obj_00261c38_self field_00");
#endif

typedef struct R5Obj_00261c84_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
    u32 field_08;
} R5Obj_00261c84_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261c84_self, field_00) == 0x0, "R5Obj_00261c84_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261c84_self, field_04) == 0x4, "R5Obj_00261c84_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261c84_self, field_08) == 0x8, "R5Obj_00261c84_self field_08");
#endif

typedef struct R5Obj_00261d00_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00261d00_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261d00_self, field_00) == 0x0, "R5Obj_00261d00_self field_00");
#endif

typedef struct R5Obj_00261d4c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
    u32 field_08;
} R5Obj_00261d4c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261d4c_self, field_00) == 0x0, "R5Obj_00261d4c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261d4c_self, field_04) == 0x4, "R5Obj_00261d4c_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261d4c_self, field_08) == 0x8, "R5Obj_00261d4c_self field_08");
#endif

typedef struct R5Obj_00261dc8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00261dc8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261dc8_self, field_00) == 0x0, "R5Obj_00261dc8_self field_00");
#endif

typedef struct R5Obj_00261e14_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
    u32 field_08;
} R5Obj_00261e14_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261e14_self, field_00) == 0x0, "R5Obj_00261e14_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261e14_self, field_04) == 0x4, "R5Obj_00261e14_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261e14_self, field_08) == 0x8, "R5Obj_00261e14_self field_08");
#endif

typedef struct R5Obj_00261e90_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00261e90_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261e90_self, field_00) == 0x0, "R5Obj_00261e90_self field_00");
#endif

typedef struct R5Obj_0026203c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
} R5Obj_0026203c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026203c_self, field_00) == 0x0, "R5Obj_0026203c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026203c_self, field_04) == 0x4, "R5Obj_0026203c_self field_04");
#endif

typedef struct R5Obj_002620a4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002620a4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002620a4_self, field_00) == 0x0, "R5Obj_002620a4_self field_00");
#endif

typedef struct R5Obj_002620ec_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
} R5Obj_002620ec_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002620ec_self, field_00) == 0x0, "R5Obj_002620ec_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002620ec_self, field_04) == 0x4, "R5Obj_002620ec_self field_04");
#endif

typedef struct R5Obj_0026218c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026218c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026218c_self, field_00) == 0x0, "R5Obj_0026218c_self field_00");
#endif

typedef struct R5Obj_002621e0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
} R5Obj_002621e0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002621e0_self, field_00) == 0x0, "R5Obj_002621e0_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002621e0_self, field_04) == 0x4, "R5Obj_002621e0_self field_04");
#endif

typedef struct R5Obj_00262280_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00262280_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262280_self, field_00) == 0x0, "R5Obj_00262280_self field_00");
#endif

typedef struct R5Obj_002622d8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
    u32 field_08;
} R5Obj_002622d8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002622d8_self, field_00) == 0x0, "R5Obj_002622d8_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002622d8_self, field_04) == 0x4, "R5Obj_002622d8_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002622d8_self, field_08) == 0x8, "R5Obj_002622d8_self field_08");
#endif

typedef struct R5Obj_00262354_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00262354_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262354_self, field_00) == 0x0, "R5Obj_00262354_self field_00");
#endif

typedef struct R5Obj_0026239c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
} R5Obj_0026239c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026239c_self, field_00) == 0x0, "R5Obj_0026239c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026239c_self, field_04) == 0x4, "R5Obj_0026239c_self field_04");
#endif

typedef struct R5Obj_00262404_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00262404_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262404_self, field_00) == 0x0, "R5Obj_00262404_self field_00");
#endif

typedef struct R5Obj_00262450_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
    u32 field_08;
} R5Obj_00262450_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262450_self, field_00) == 0x0, "R5Obj_00262450_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262450_self, field_04) == 0x4, "R5Obj_00262450_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262450_self, field_08) == 0x8, "R5Obj_00262450_self field_08");
#endif

typedef struct R5Obj_002624cc_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002624cc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002624cc_self, field_00) == 0x0, "R5Obj_002624cc_self field_00");
#endif

typedef struct R5Obj_00262728_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
    u32 field_08;
} R5Obj_00262728_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262728_self, field_00) == 0x0, "R5Obj_00262728_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262728_self, field_04) == 0x4, "R5Obj_00262728_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262728_self, field_08) == 0x8, "R5Obj_00262728_self field_08");
#endif

typedef struct R5Obj_002627a4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002627a4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002627a4_self, field_00) == 0x0, "R5Obj_002627a4_self field_00");
#endif

typedef struct R5Obj_002627ec_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
} R5Obj_002627ec_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002627ec_self, field_00) == 0x0, "R5Obj_002627ec_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002627ec_self, field_04) == 0x4, "R5Obj_002627ec_self field_04");
#endif

typedef struct R5Obj_00262854_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00262854_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262854_self, field_00) == 0x0, "R5Obj_00262854_self field_00");
#endif

typedef struct R5Obj_002628a0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
    u32 field_08;
} R5Obj_002628a0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002628a0_self, field_00) == 0x0, "R5Obj_002628a0_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002628a0_self, field_04) == 0x4, "R5Obj_002628a0_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002628a0_self, field_08) == 0x8, "R5Obj_002628a0_self field_08");
#endif

typedef struct R5Obj_0026291c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026291c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026291c_self, field_00) == 0x0, "R5Obj_0026291c_self field_00");
#endif

typedef struct R5Obj_00263718_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
    u32 field_08;
} R5Obj_00263718_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263718_self, field_00) == 0x0, "R5Obj_00263718_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263718_self, field_04) == 0x4, "R5Obj_00263718_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263718_self, field_08) == 0x8, "R5Obj_00263718_self field_08");
#endif

typedef struct R5Obj_00263794_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00263794_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263794_self, field_00) == 0x0, "R5Obj_00263794_self field_00");
#endif

typedef struct R5Obj_002637e4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
    u32 field_08;
    u32 field_0c;
} R5Obj_002637e4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002637e4_self, field_00) == 0x0, "R5Obj_002637e4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002637e4_self, field_04) == 0x4, "R5Obj_002637e4_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002637e4_self, field_08) == 0x8, "R5Obj_002637e4_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002637e4_self, field_0c) == 0xc, "R5Obj_002637e4_self field_0c");
#endif

typedef struct R5Obj_00263874_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00263874_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263874_self, field_00) == 0x0, "R5Obj_00263874_self field_00");
#endif

typedef struct R5Obj_002638bc_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
} R5Obj_002638bc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002638bc_self, field_00) == 0x0, "R5Obj_002638bc_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002638bc_self, field_04) == 0x4, "R5Obj_002638bc_self field_04");
#endif

typedef struct R5Obj_0026395c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026395c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026395c_self, field_00) == 0x0, "R5Obj_0026395c_self field_00");
#endif

typedef struct R5Obj_002639b8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
    u32 field_08;
    u8 field_0c;
} R5Obj_002639b8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002639b8_self, field_00) == 0x0, "R5Obj_002639b8_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002639b8_self, field_04) == 0x4, "R5Obj_002639b8_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002639b8_self, field_08) == 0x8, "R5Obj_002639b8_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002639b8_self, field_0c) == 0xc, "R5Obj_002639b8_self field_0c");
#endif

typedef struct R5Obj_00263a48_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00263a48_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263a48_self, field_00) == 0x0, "R5Obj_00263a48_self field_00");
#endif

typedef struct R5Obj_00263a94_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
    u32 field_08;
} R5Obj_00263a94_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263a94_self, field_00) == 0x0, "R5Obj_00263a94_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263a94_self, field_04) == 0x4, "R5Obj_00263a94_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263a94_self, field_08) == 0x8, "R5Obj_00263a94_self field_08");
#endif

typedef struct R5Obj_00263b10_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00263b10_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263b10_self, field_00) == 0x0, "R5Obj_00263b10_self field_00");
#endif

typedef struct R5Obj_00263b58_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
} R5Obj_00263b58_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263b58_self, field_00) == 0x0, "R5Obj_00263b58_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263b58_self, field_04) == 0x4, "R5Obj_00263b58_self field_04");
#endif

typedef struct R5Obj_00263bf8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00263bf8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263bf8_self, field_00) == 0x0, "R5Obj_00263bf8_self field_00");
#endif

typedef struct R5Obj_00263db8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
    u32 field_08;
    u32 field_0c;
} R5Obj_00263db8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263db8_self, field_00) == 0x0, "R5Obj_00263db8_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263db8_self, field_04) == 0x4, "R5Obj_00263db8_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263db8_self, field_08) == 0x8, "R5Obj_00263db8_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263db8_self, field_0c) == 0xc, "R5Obj_00263db8_self field_0c");
#endif

typedef struct R5Obj_00263e48_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00263e48_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263e48_self, field_00) == 0x0, "R5Obj_00263e48_self field_00");
#endif

typedef struct R5Obj_00263e94_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
    u32 field_08;
} R5Obj_00263e94_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263e94_self, field_00) == 0x0, "R5Obj_00263e94_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263e94_self, field_04) == 0x4, "R5Obj_00263e94_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263e94_self, field_08) == 0x8, "R5Obj_00263e94_self field_08");
#endif

typedef struct R5Obj_00263f10_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00263f10_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263f10_self, field_00) == 0x0, "R5Obj_00263f10_self field_00");
#endif

typedef struct R5Obj_00263f58_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
} R5Obj_00263f58_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263f58_self, field_00) == 0x0, "R5Obj_00263f58_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263f58_self, field_04) == 0x4, "R5Obj_00263f58_self field_04");
#endif

typedef struct R5Obj_00263ff8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00263ff8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263ff8_self, field_00) == 0x0, "R5Obj_00263ff8_self field_00");
#endif

typedef struct R5Obj_0026404c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
} R5Obj_0026404c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026404c_self, field_00) == 0x0, "R5Obj_0026404c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026404c_self, field_04) == 0x4, "R5Obj_0026404c_self field_04");
#endif

typedef struct R5Obj_002640b4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002640b4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002640b4_self, field_00) == 0x0, "R5Obj_002640b4_self field_00");
#endif

typedef struct R5Obj_002640fc_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
} R5Obj_002640fc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002640fc_self, field_00) == 0x0, "R5Obj_002640fc_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002640fc_self, field_04) == 0x4, "R5Obj_002640fc_self field_04");
#endif

typedef struct R5Obj_0026419c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026419c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026419c_self, field_00) == 0x0, "R5Obj_0026419c_self field_00");
#endif

typedef struct R5Obj_002641f0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
} R5Obj_002641f0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002641f0_self, field_00) == 0x0, "R5Obj_002641f0_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002641f0_self, field_04) == 0x4, "R5Obj_002641f0_self field_04");
#endif

typedef struct R5Obj_00264290_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00264290_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264290_self, field_00) == 0x0, "R5Obj_00264290_self field_00");
#endif

typedef struct R5Obj_002642e8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
    u32 field_08;
} R5Obj_002642e8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002642e8_self, field_00) == 0x0, "R5Obj_002642e8_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002642e8_self, field_04) == 0x4, "R5Obj_002642e8_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002642e8_self, field_08) == 0x8, "R5Obj_002642e8_self field_08");
#endif

typedef struct R5Obj_00264364_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00264364_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264364_self, field_00) == 0x0, "R5Obj_00264364_self field_00");
#endif

typedef struct R5Obj_002643ac_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
} R5Obj_002643ac_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002643ac_self, field_00) == 0x0, "R5Obj_002643ac_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002643ac_self, field_04) == 0x4, "R5Obj_002643ac_self field_04");
#endif

typedef struct R5Obj_00264414_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00264414_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264414_self, field_00) == 0x0, "R5Obj_00264414_self field_00");
#endif

typedef struct R5Obj_0026445c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
} R5Obj_0026445c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026445c_self, field_00) == 0x0, "R5Obj_0026445c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026445c_self, field_04) == 0x4, "R5Obj_0026445c_self field_04");
#endif

typedef struct R5Obj_002644fc_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002644fc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002644fc_self, field_00) == 0x0, "R5Obj_002644fc_self field_00");
#endif

typedef struct R5Obj_00264554_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
    u32 field_08;
} R5Obj_00264554_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264554_self, field_00) == 0x0, "R5Obj_00264554_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264554_self, field_04) == 0x4, "R5Obj_00264554_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264554_self, field_08) == 0x8, "R5Obj_00264554_self field_08");
#endif

typedef struct R5Obj_002645d0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002645d0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002645d0_self, field_00) == 0x0, "R5Obj_002645d0_self field_00");
#endif

typedef struct R5Obj_00264620_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
    u32 field_08;
    u32 field_0c;
} R5Obj_00264620_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264620_self, field_00) == 0x0, "R5Obj_00264620_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264620_self, field_04) == 0x4, "R5Obj_00264620_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264620_self, field_08) == 0x8, "R5Obj_00264620_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264620_self, field_0c) == 0xc, "R5Obj_00264620_self field_0c");
#endif

typedef struct R5Obj_002646b0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002646b0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002646b0_self, field_00) == 0x0, "R5Obj_002646b0_self field_00");
#endif

typedef struct R5Obj_00264700_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
    u32 field_08;
    u32 field_0c;
} R5Obj_00264700_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264700_self, field_00) == 0x0, "R5Obj_00264700_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264700_self, field_04) == 0x4, "R5Obj_00264700_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264700_self, field_08) == 0x8, "R5Obj_00264700_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264700_self, field_0c) == 0xc, "R5Obj_00264700_self field_0c");
#endif

typedef struct R5Obj_00264790_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00264790_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264790_self, field_00) == 0x0, "R5Obj_00264790_self field_00");
#endif

typedef struct R5Obj_002647d8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
} R5Obj_002647d8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002647d8_self, field_00) == 0x0, "R5Obj_002647d8_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002647d8_self, field_04) == 0x4, "R5Obj_002647d8_self field_04");
#endif

typedef struct R5Obj_00264878_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00264878_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264878_self, field_00) == 0x0, "R5Obj_00264878_self field_00");
#endif

typedef struct R5Obj_002648cc_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
} R5Obj_002648cc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002648cc_self, field_00) == 0x0, "R5Obj_002648cc_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002648cc_self, field_04) == 0x4, "R5Obj_002648cc_self field_04");
#endif

typedef struct R5Obj_0026496c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026496c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026496c_self, field_00) == 0x0, "R5Obj_0026496c_self field_00");
#endif

typedef struct R5Obj_002649c4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
    u32 field_08;
} R5Obj_002649c4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002649c4_self, field_00) == 0x0, "R5Obj_002649c4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002649c4_self, field_04) == 0x4, "R5Obj_002649c4_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002649c4_self, field_08) == 0x8, "R5Obj_002649c4_self field_08");
#endif

typedef struct R5Obj_00264a40_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00264a40_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264a40_self, field_00) == 0x0, "R5Obj_00264a40_self field_00");
#endif

typedef struct R5Obj_00264a8c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
    u32 field_08;
} R5Obj_00264a8c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264a8c_self, field_00) == 0x0, "R5Obj_00264a8c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264a8c_self, field_04) == 0x4, "R5Obj_00264a8c_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264a8c_self, field_08) == 0x8, "R5Obj_00264a8c_self field_08");
#endif

typedef struct R5Obj_00264b08_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00264b08_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264b08_self, field_00) == 0x0, "R5Obj_00264b08_self field_00");
#endif

typedef struct R5Obj_00264b54_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
    u8 field_08;
} R5Obj_00264b54_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264b54_self, field_00) == 0x0, "R5Obj_00264b54_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264b54_self, field_04) == 0x4, "R5Obj_00264b54_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264b54_self, field_08) == 0x8, "R5Obj_00264b54_self field_08");
#endif

typedef struct R5Obj_00264bd0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00264bd0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264bd0_self, field_00) == 0x0, "R5Obj_00264bd0_self field_00");
#endif

typedef struct R5Obj_00264c18_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
} R5Obj_00264c18_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264c18_self, field_00) == 0x0, "R5Obj_00264c18_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264c18_self, field_04) == 0x4, "R5Obj_00264c18_self field_04");
#endif

typedef struct R5Obj_00264cb8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00264cb8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264cb8_self, field_00) == 0x0, "R5Obj_00264cb8_self field_00");
#endif

typedef struct R5Obj_00266cec_value {
    u8 pad_20[0x20];
    u32 field_20;
} R5Obj_00266cec_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00266cec_value, field_20) == 0x20, "R5Obj_00266cec_value field_20");
#endif

typedef struct R5Obj_00266cf4_value {
    u8 pad_20[0x20];
    u32 field_20;
} R5Obj_00266cf4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00266cf4_value, field_20) == 0x20, "R5Obj_00266cf4_value field_20");
#endif

typedef struct R5Obj_00266d58_value {
    u8 pad_1c[0x1c];
    s32 field_1c;
} R5Obj_00266d58_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00266d58_value, field_1c) == 0x1c, "R5Obj_00266d58_value field_1c");
#endif

typedef struct R5Obj_00266d64_value {
    u8 pad_1c[0x1c];
    s32 field_1c;
} R5Obj_00266d64_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00266d64_value, field_1c) == 0x1c, "R5Obj_00266d64_value field_1c");
#endif

typedef struct R5Obj_00267fcc_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00267fcc_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00267fcc_value, field_14) == 0x14, "R5Obj_00267fcc_value field_14");
#endif

typedef struct R5Obj_00267fd8_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00267fd8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00267fd8_value, field_14) == 0x14, "R5Obj_00267fd8_value field_14");
#endif

typedef struct R5Obj_00267fe4_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00267fe4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00267fe4_value, field_14) == 0x14, "R5Obj_00267fe4_value field_14");
#endif

typedef struct R5Obj_0026e780_self {
    s32 field_00;
} R5Obj_0026e780_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026e780_self, field_00) == 0x0, "R5Obj_0026e780_self field_00");
#endif

typedef struct R5Obj_0026ee44_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_0026ee44_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ee44_value, field_14) == 0x14, "R5Obj_0026ee44_value field_14");
#endif

typedef struct R5Obj_0026ee5c_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_0026ee5c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ee5c_value, field_14) == 0x14, "R5Obj_0026ee5c_value field_14");
#endif

typedef struct R5Obj_0026ee68_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_0026ee68_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ee68_value, field_14) == 0x14, "R5Obj_0026ee68_value field_14");
#endif

typedef struct R5Obj_0026ee70_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_0026ee70_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ee70_value, field_14) == 0x14, "R5Obj_0026ee70_value field_14");
#endif

typedef struct R5Obj_0026ee78_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_0026ee78_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ee78_value, field_14) == 0x14, "R5Obj_0026ee78_value field_14");
#endif

typedef struct R5Obj_0026ee80_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_0026ee80_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ee80_value, field_14) == 0x14, "R5Obj_0026ee80_value field_14");
#endif

typedef struct R5Obj_0026ee90_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_0026ee90_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ee90_value, field_14) == 0x14, "R5Obj_0026ee90_value field_14");
#endif

typedef struct R5Obj_0026ee98_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_0026ee98_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ee98_value, field_14) == 0x14, "R5Obj_0026ee98_value field_14");
#endif

typedef struct R5Obj_0026eea0_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_0026eea0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026eea0_value, field_14) == 0x14, "R5Obj_0026eea0_value field_14");
#endif

typedef struct R5Obj_0026eea8_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_0026eea8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026eea8_value, field_14) == 0x14, "R5Obj_0026eea8_value field_14");
#endif

typedef struct R5Obj_002719bc_self {
    s32 field_00;
    s32 field_04;
} R5Obj_002719bc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002719bc_self, field_00) == 0x0, "R5Obj_002719bc_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002719bc_self, field_04) == 0x4, "R5Obj_002719bc_self field_04");
#endif

typedef struct R5Obj_002728cc_self {
    s32 field_00;
} R5Obj_002728cc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002728cc_self, field_00) == 0x0, "R5Obj_002728cc_self field_00");
#endif

typedef struct R5Obj_002728e0_self {
    s32 field_00;
} R5Obj_002728e0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002728e0_self, field_00) == 0x0, "R5Obj_002728e0_self field_00");
#endif

typedef struct R5Obj_00272e88_value {
    u8 pad_10[0x10];
    s32 field_10;
} R5Obj_00272e88_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00272e88_value, field_10) == 0x10, "R5Obj_00272e88_value field_10");
#endif

typedef struct R5Obj_0027cf84_value {
    u8 pad_28[0x28];
    u32 field_28;
} R5Obj_0027cf84_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027cf84_value, field_28) == 0x28, "R5Obj_0027cf84_value field_28");
#endif

typedef struct R5Obj_0027ec24_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_0027ec24_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027ec24_value, field_18) == 0x18, "R5Obj_0027ec24_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027ec24_value, field_1c) == 0x1c, "R5Obj_0027ec24_value field_1c");
#endif

typedef struct R5Obj_0027ec44_value {
    u8 pad_18[0x18];
    s32 field_18;
    s32 field_1c;
} R5Obj_0027ec44_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027ec44_value, field_18) == 0x18, "R5Obj_0027ec44_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027ec44_value, field_1c) == 0x1c, "R5Obj_0027ec44_value field_1c");
#endif

typedef struct R5Obj_0027ec58_value {
    u8 pad_18[0x18];
    s8 field_18;
} R5Obj_0027ec58_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027ec58_value, field_18) == 0x18, "R5Obj_0027ec58_value field_18");
#endif

typedef struct R5Obj_0027ec60_value {
    u8 pad_18[0x18];
    s16 field_18;
} R5Obj_0027ec60_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027ec60_value, field_18) == 0x18, "R5Obj_0027ec60_value field_18");
#endif

typedef struct R5Obj_0027ec68_value {
    u8 pad_18[0x18];
    u32 field_18;
} R5Obj_0027ec68_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027ec68_value, field_18) == 0x18, "R5Obj_0027ec68_value field_18");
#endif

typedef struct R5Obj_0027ec70_value {
    u8 pad_18[0x18];
    u64 field_18;
} R5Obj_0027ec70_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027ec70_value, field_18) == 0x18, "R5Obj_0027ec70_value field_18");
#endif

typedef struct R5Obj_0027ec7c_value {
    u8 pad_18[0x18];
    u8 field_18;
} R5Obj_0027ec7c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027ec7c_value, field_18) == 0x18, "R5Obj_0027ec7c_value field_18");
#endif

typedef struct R5Obj_0027ec84_value {
    u8 pad_18[0x18];
    u16 field_18;
} R5Obj_0027ec84_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027ec84_value, field_18) == 0x18, "R5Obj_0027ec84_value field_18");
#endif

typedef struct R5Obj_0027ec8c_value {
    u8 pad_18[0x18];
    u32 field_18;
} R5Obj_0027ec8c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027ec8c_value, field_18) == 0x18, "R5Obj_0027ec8c_value field_18");
#endif

typedef struct R5Obj_0027ec94_value {
    u8 pad_18[0x18];
    u64 field_18;
} R5Obj_0027ec94_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0027ec94_value, field_18) == 0x18, "R5Obj_0027ec94_value field_18");
#endif

typedef struct R5Obj_002815f0_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_002815f0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002815f0_value, field_14) == 0x14, "R5Obj_002815f0_value field_14");
#endif

typedef struct R5Obj_002815fc_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_002815fc_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002815fc_value, field_14) == 0x14, "R5Obj_002815fc_value field_14");
#endif

typedef struct R5Obj_00281604_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_00281604_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00281604_value, field_14) == 0x14, "R5Obj_00281604_value field_14");
#endif

typedef struct R5Obj_0028160c_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_0028160c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028160c_value, field_14) == 0x14, "R5Obj_0028160c_value field_14");
#endif

typedef struct R5Obj_00281614_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00281614_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00281614_value, field_14) == 0x14, "R5Obj_00281614_value field_14");
#endif

typedef struct R5Obj_00281624_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_00281624_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00281624_value, field_14) == 0x14, "R5Obj_00281624_value field_14");
#endif

typedef struct R5Obj_0028162c_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_0028162c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028162c_value, field_14) == 0x14, "R5Obj_0028162c_value field_14");
#endif

typedef struct R5Obj_00281634_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00281634_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00281634_value, field_14) == 0x14, "R5Obj_00281634_value field_14");
#endif

typedef struct R5Obj_0028163c_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_0028163c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028163c_value, field_14) == 0x14, "R5Obj_0028163c_value field_14");
#endif

typedef struct R5Obj_002869bc_value {
    u8 pad_18[0x18];
    u32 field_18;
    u32 field_1c;
} R5Obj_002869bc_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002869bc_value, field_18) == 0x18, "R5Obj_002869bc_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002869bc_value, field_1c) == 0x1c, "R5Obj_002869bc_value field_1c");
#endif

typedef struct R5Obj_00286b78_value {
    u8 pad_18[0x18];
    u64 field_18;
} R5Obj_00286b78_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00286b78_value, field_18) == 0x18, "R5Obj_00286b78_value field_18");
#endif

typedef struct R5Obj_00287fe8_value {
    u8 pad_50[0x50];
    s32 field_50;
} R5Obj_00287fe8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00287fe8_value, field_50) == 0x50, "R5Obj_00287fe8_value field_50");
#endif

typedef struct R5Obj_0028f698_value {
    u8 pad_24[0x24];
    u32 field_24;
} R5Obj_0028f698_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028f698_value, field_24) == 0x24, "R5Obj_0028f698_value field_24");
#endif

typedef struct R5Obj_0028f6a0_value {
    u8 pad_24[0x24];
    u32 field_24;
} R5Obj_0028f6a0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0028f6a0_value, field_24) == 0x24, "R5Obj_0028f6a0_value field_24");
#endif

typedef struct R5Obj_00291bd0_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_00291bd0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00291bd0_value, field_14) == 0x14, "R5Obj_00291bd0_value field_14");
#endif

typedef struct R5Obj_00291bdc_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_00291bdc_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00291bdc_value, field_14) == 0x14, "R5Obj_00291bdc_value field_14");
#endif

typedef struct R5Obj_00291be4_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_00291be4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00291be4_value, field_14) == 0x14, "R5Obj_00291be4_value field_14");
#endif

typedef struct R5Obj_00291bec_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_00291bec_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00291bec_value, field_14) == 0x14, "R5Obj_00291bec_value field_14");
#endif

typedef struct R5Obj_00291bf4_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_00291bf4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00291bf4_value, field_14) == 0x14, "R5Obj_00291bf4_value field_14");
#endif

typedef struct R5Obj_00291c04_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_00291c04_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00291c04_value, field_14) == 0x14, "R5Obj_00291c04_value field_14");
#endif

typedef struct R5Obj_00291c0c_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_00291c0c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00291c0c_value, field_14) == 0x14, "R5Obj_00291c0c_value field_14");
#endif

typedef struct R5Obj_00291c14_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_00291c14_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00291c14_value, field_14) == 0x14, "R5Obj_00291c14_value field_14");
#endif

typedef struct R5Obj_00291c1c_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_00291c1c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00291c1c_value, field_14) == 0x14, "R5Obj_00291c1c_value field_14");
#endif

typedef struct R5Obj_002934d0_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_002934d0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002934d0_value, field_14) == 0x14, "R5Obj_002934d0_value field_14");
#endif

typedef struct R5Obj_002934dc_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_002934dc_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002934dc_value, field_14) == 0x14, "R5Obj_002934dc_value field_14");
#endif

typedef struct R5Obj_002934e4_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002934e4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002934e4_value, field_14) == 0x14, "R5Obj_002934e4_value field_14");
#endif

typedef struct R5Obj_002934ec_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002934ec_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002934ec_value, field_14) == 0x14, "R5Obj_002934ec_value field_14");
#endif

typedef struct R5Obj_002934f4_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002934f4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002934f4_value, field_14) == 0x14, "R5Obj_002934f4_value field_14");
#endif

typedef struct R5Obj_00293500_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_00293500_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00293500_value, field_14) == 0x14, "R5Obj_00293500_value field_14");
#endif

typedef struct R5Obj_00293508_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_00293508_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00293508_value, field_14) == 0x14, "R5Obj_00293508_value field_14");
#endif

typedef struct R5Obj_00293510_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_00293510_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00293510_value, field_14) == 0x14, "R5Obj_00293510_value field_14");
#endif

typedef struct R5Obj_00293518_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_00293518_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00293518_value, field_14) == 0x14, "R5Obj_00293518_value field_14");
#endif

typedef struct R5Obj_0029a17c_value {
    u8 pad_24[0x24];
    void * field_24;
} R5Obj_0029a17c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a17c_value, field_24) == 0x24, "R5Obj_0029a17c_value field_24");
#endif

typedef struct R5Obj_0029a190_value {
    u8 pad_24[0x24];
    union {
        s32 m_s32;
        void * m_ptr;
    } field_24;
} R5Obj_0029a190_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a190_value, field_24) == 0x24, "R5Obj_0029a190_value field_24");
#endif

typedef struct R5Obj_0029a1e4_value {
    u8 pad_24[0x24];
    union {
        s32 m_s32;
        void * m_ptr;
    } field_24;
} R5Obj_0029a1e4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a1e4_value, field_24) == 0x24, "R5Obj_0029a1e4_value field_24");
#endif

typedef struct R5Obj_0029a820_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_1c[0x18];
    u32 field_1c;
} R5Obj_0029a820_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a820_self, field_00) == 0x0, "R5Obj_0029a820_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a820_self, field_1c) == 0x1c, "R5Obj_0029a820_self field_1c");
#endif

typedef struct R5Obj_0029a848_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029a848_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a848_self, field_00) == 0x0, "R5Obj_0029a848_self field_00");
#endif

typedef struct R5Obj_0029a858_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0029a858_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a858_self, field_00) == 0x0, "R5Obj_0029a858_self field_00");
#endif

typedef struct R5Obj_0029a8d8_value {
    u8 pad_04[0x4];
    u32 field_04;
    u32 field_08;
} R5Obj_0029a8d8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a8d8_value, field_04) == 0x4, "R5Obj_0029a8d8_value field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029a8d8_value, field_08) == 0x8, "R5Obj_0029a8d8_value field_08");
#endif

typedef struct R5Obj_0029f034_self {
    u32 field_00;
    u32 field_04;
} R5Obj_0029f034_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029f034_self, field_00) == 0x0, "R5Obj_0029f034_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0029f034_self, field_04) == 0x4, "R5Obj_0029f034_self field_04");
#endif

typedef struct R5Obj_002a75dc_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002a75dc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002a75dc_self, field_00) == 0x0, "R5Obj_002a75dc_self field_00");
#endif

typedef struct R5Obj_002abd04_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002abd04_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002abd04_value, field_14) == 0x14, "R5Obj_002abd04_value field_14");
#endif

typedef struct R5Obj_002abd1c_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_002abd1c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002abd1c_value, field_14) == 0x14, "R5Obj_002abd1c_value field_14");
#endif

typedef struct R5Obj_002abd28_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_002abd28_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002abd28_value, field_14) == 0x14, "R5Obj_002abd28_value field_14");
#endif

typedef struct R5Obj_002abd30_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_002abd30_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002abd30_value, field_14) == 0x14, "R5Obj_002abd30_value field_14");
#endif

typedef struct R5Obj_002abd38_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002abd38_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002abd38_value, field_14) == 0x14, "R5Obj_002abd38_value field_14");
#endif

typedef struct R5Obj_002abd40_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002abd40_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002abd40_value, field_14) == 0x14, "R5Obj_002abd40_value field_14");
#endif

typedef struct R5Obj_002abd4c_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002abd4c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002abd4c_value, field_14) == 0x14, "R5Obj_002abd4c_value field_14");
#endif

typedef struct R5Obj_002abd54_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002abd54_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002abd54_value, field_14) == 0x14, "R5Obj_002abd54_value field_14");
#endif

typedef struct R5Obj_002abd5c_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002abd5c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002abd5c_value, field_14) == 0x14, "R5Obj_002abd5c_value field_14");
#endif

typedef struct R5Obj_002abd64_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_002abd64_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002abd64_value, field_14) == 0x14, "R5Obj_002abd64_value field_14");
#endif

typedef struct R5Obj_002ad4a0_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_002ad4a0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ad4a0_value, field_14) == 0x14, "R5Obj_002ad4a0_value field_14");
#endif

typedef struct R5Obj_002ad4ac_value {
    u8 pad_14[0x14];
    s8 field_14;
} R5Obj_002ad4ac_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ad4ac_value, field_14) == 0x14, "R5Obj_002ad4ac_value field_14");
#endif

typedef struct R5Obj_002ad4b4_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002ad4b4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ad4b4_value, field_14) == 0x14, "R5Obj_002ad4b4_value field_14");
#endif

typedef struct R5Obj_002ad4bc_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002ad4bc_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ad4bc_value, field_14) == 0x14, "R5Obj_002ad4bc_value field_14");
#endif

typedef struct R5Obj_002ad4c4_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002ad4c4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ad4c4_value, field_14) == 0x14, "R5Obj_002ad4c4_value field_14");
#endif

typedef struct R5Obj_002ad4d0_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002ad4d0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ad4d0_value, field_14) == 0x14, "R5Obj_002ad4d0_value field_14");
#endif

typedef struct R5Obj_002ad4d8_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002ad4d8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ad4d8_value, field_14) == 0x14, "R5Obj_002ad4d8_value field_14");
#endif

typedef struct R5Obj_002ad4e0_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002ad4e0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ad4e0_value, field_14) == 0x14, "R5Obj_002ad4e0_value field_14");
#endif

typedef struct R5Obj_002ad4e8_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002ad4e8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002ad4e8_value, field_14) == 0x14, "R5Obj_002ad4e8_value field_14");
#endif

typedef struct R5Obj_002b4720_self {
    s32 field_00;
} R5Obj_002b4720_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4720_self, field_00) == 0x0, "R5Obj_002b4720_self field_00");
#endif

typedef struct R5Obj_002b4858_self {
    s32 field_00;
} R5Obj_002b4858_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4858_self, field_00) == 0x0, "R5Obj_002b4858_self field_00");
#endif

typedef struct R5Obj_002b4864_self {
    s32 field_00;
} R5Obj_002b4864_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4864_self, field_00) == 0x0, "R5Obj_002b4864_self field_00");
#endif

typedef struct R5Obj_002b4870_self {
    s32 field_00;
} R5Obj_002b4870_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4870_self, field_00) == 0x0, "R5Obj_002b4870_self field_00");
#endif

typedef struct R5Obj_002b4888_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b4888_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4888_self, field_00) == 0x0, "R5Obj_002b4888_self field_00");
#endif

typedef struct R5Obj_002b4940_self {
    s32 field_00;
} R5Obj_002b4940_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b4940_self, field_00) == 0x0, "R5Obj_002b4940_self field_00");
#endif

typedef struct R5Obj_002b5120_other {
    u32 field_00;
    u32 field_04;
} R5Obj_002b5120_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5120_other, field_00) == 0x0, "R5Obj_002b5120_other field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5120_other, field_04) == 0x4, "R5Obj_002b5120_other field_04");
#endif

typedef struct R5Obj_002b5120_self {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
} R5Obj_002b5120_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5120_self, field_00) == 0x0, "R5Obj_002b5120_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5120_self, field_04) == 0x4, "R5Obj_002b5120_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5120_self, field_08) == 0x8, "R5Obj_002b5120_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5120_self, field_0c) == 0xc, "R5Obj_002b5120_self field_0c");
#endif

typedef struct R5Obj_002b5168_value {
    u8 pad_08[0x8];
    s32 field_08;
    s32 field_0c;
} R5Obj_002b5168_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5168_value, field_08) == 0x8, "R5Obj_002b5168_value field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5168_value, field_0c) == 0xc, "R5Obj_002b5168_value field_0c");
#endif

typedef struct R5Obj_002b5270_self {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
} R5Obj_002b5270_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5270_self, field_00) == 0x0, "R5Obj_002b5270_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5270_self, field_04) == 0x4, "R5Obj_002b5270_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5270_self, field_08) == 0x8, "R5Obj_002b5270_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5270_self, field_0c) == 0xc, "R5Obj_002b5270_self field_0c");
#endif

typedef struct R5Obj_002b54a4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u32 field_04;
    u32 field_08;
    u8 field_0c;
} R5Obj_002b54a4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b54a4_self, field_00) == 0x0, "R5Obj_002b54a4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b54a4_self, field_04) == 0x4, "R5Obj_002b54a4_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b54a4_self, field_08) == 0x8, "R5Obj_002b54a4_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b54a4_self, field_0c) == 0xc, "R5Obj_002b54a4_self field_0c");
#endif

typedef struct R5Obj_002b54c4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u32 field_04;
    u32 field_08;
    u8 field_0c;
} R5Obj_002b54c4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b54c4_self, field_00) == 0x0, "R5Obj_002b54c4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b54c4_self, field_04) == 0x4, "R5Obj_002b54c4_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b54c4_self, field_08) == 0x8, "R5Obj_002b54c4_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b54c4_self, field_0c) == 0xc, "R5Obj_002b54c4_self field_0c");
#endif

typedef struct R5Obj_002b54e4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b54e4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b54e4_self, field_00) == 0x0, "R5Obj_002b54e4_self field_00");
#endif

typedef struct R5Obj_002b54f4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b54f4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b54f4_self, field_00) == 0x0, "R5Obj_002b54f4_self field_00");
#endif

typedef struct R5Obj_002b5e30_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b5e30_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5e30_self, field_00) == 0x0, "R5Obj_002b5e30_self field_00");
#endif

typedef struct R5Obj_002b5e40_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b5e40_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b5e40_self, field_00) == 0x0, "R5Obj_002b5e40_self field_00");
#endif

typedef struct R5Obj_002b6404_self {
    u32 field_00;
    u32 field_04;
} R5Obj_002b6404_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b6404_self, field_00) == 0x0, "R5Obj_002b6404_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b6404_self, field_04) == 0x4, "R5Obj_002b6404_self field_04");
#endif

typedef struct R5Obj_002b6848_self {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u8 field_10;
    u8 pad_14[0x3];
    u32 field_14;
    u32 field_18;
} R5Obj_002b6848_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b6848_self, field_00) == 0x0, "R5Obj_002b6848_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b6848_self, field_04) == 0x4, "R5Obj_002b6848_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b6848_self, field_08) == 0x8, "R5Obj_002b6848_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b6848_self, field_0c) == 0xc, "R5Obj_002b6848_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b6848_self, field_10) == 0x10, "R5Obj_002b6848_self field_10");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b6848_self, field_14) == 0x14, "R5Obj_002b6848_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b6848_self, field_18) == 0x18, "R5Obj_002b6848_self field_18");
#endif

typedef struct R5Obj_002b7390_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b7390_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b7390_self, field_00) == 0x0, "R5Obj_002b7390_self field_00");
#endif

typedef struct R5Obj_002b73a0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b73a0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b73a0_self, field_00) == 0x0, "R5Obj_002b73a0_self field_00");
#endif

typedef struct R5Obj_002b7b90_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u32 field_04;
    u32 field_08;
} R5Obj_002b7b90_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b7b90_self, field_00) == 0x0, "R5Obj_002b7b90_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b7b90_self, field_04) == 0x4, "R5Obj_002b7b90_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b7b90_self, field_08) == 0x8, "R5Obj_002b7b90_self field_08");
#endif

typedef struct R5Obj_002b7cd8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b7cd8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b7cd8_self, field_00) == 0x0, "R5Obj_002b7cd8_self field_00");
#endif

typedef struct R5Obj_002b7ce8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b7ce8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b7ce8_self, field_00) == 0x0, "R5Obj_002b7ce8_self field_00");
#endif

typedef struct R5Obj_002b7d64_fourth {
    u32 field_00;
} R5Obj_002b7d64_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b7d64_fourth, field_00) == 0x0, "R5Obj_002b7d64_fourth field_00");
#endif

typedef struct R5Obj_002b7d64_third {
    u32 field_00;
} R5Obj_002b7d64_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b7d64_third, field_00) == 0x0, "R5Obj_002b7d64_third field_00");
#endif

typedef struct R5Obj_002b85e0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u32 field_04;
    u32 field_08;
} R5Obj_002b85e0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b85e0_self, field_00) == 0x0, "R5Obj_002b85e0_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b85e0_self, field_04) == 0x4, "R5Obj_002b85e0_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b85e0_self, field_08) == 0x8, "R5Obj_002b85e0_self field_08");
#endif

typedef struct R5Obj_002b875c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b875c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b875c_self, field_00) == 0x0, "R5Obj_002b875c_self field_00");
#endif

typedef struct R5Obj_002b876c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002b876c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b876c_self, field_00) == 0x0, "R5Obj_002b876c_self field_00");
#endif

typedef struct R5Obj_002b8d64_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u32 field_04;
    u32 field_08;
} R5Obj_002b8d64_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b8d64_self, field_00) == 0x0, "R5Obj_002b8d64_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b8d64_self, field_04) == 0x4, "R5Obj_002b8d64_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b8d64_self, field_08) == 0x8, "R5Obj_002b8d64_self field_08");
#endif

typedef struct R5Obj_002b8f98_value {
    u8 pad_84[0x84];
    u8 field_84;
} R5Obj_002b8f98_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b8f98_value, field_84) == 0x84, "R5Obj_002b8f98_value field_84");
#endif

typedef struct R5Obj_002b902c_value {
    u8 pad_14[0x14];
    u8 field_14;
} R5Obj_002b902c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002b902c_value, field_14) == 0x14, "R5Obj_002b902c_value field_14");
#endif

typedef struct R5Obj_002bb694_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
} R5Obj_002bb694_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bb694_self, field_00) == 0x0, "R5Obj_002bb694_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bb694_self, field_04) == 0x4, "R5Obj_002bb694_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bb694_self, field_08) == 0x8, "R5Obj_002bb694_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bb694_self, field_0c) == 0xc, "R5Obj_002bb694_self field_0c");
#endif

typedef struct R5Obj_002bb6c0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002bb6c0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bb6c0_self, field_00) == 0x0, "R5Obj_002bb6c0_self field_00");
#endif

typedef struct R5Obj_002bb6e0_value {
    u8 pad_04[0x4];
    u32 field_04;
    u32 field_08;
    u32 field_0c;
} R5Obj_002bb6e0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bb6e0_value, field_04) == 0x4, "R5Obj_002bb6e0_value field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bb6e0_value, field_08) == 0x8, "R5Obj_002bb6e0_value field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bb6e0_value, field_0c) == 0xc, "R5Obj_002bb6e0_value field_0c");
#endif

typedef struct R5Obj_002bb6f0_value {
    u8 pad_0c[0xc];
    s32 field_0c;
} R5Obj_002bb6f0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bb6f0_value, field_0c) == 0xc, "R5Obj_002bb6f0_value field_0c");
#endif

typedef struct R5Obj_002bc640_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u32 field_04;
    u32 field_08;
    u8 field_0c;
    u8 pad_10[0x3];
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1c;
} R5Obj_002bc640_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc640_self, field_00) == 0x0, "R5Obj_002bc640_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc640_self, field_04) == 0x4, "R5Obj_002bc640_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc640_self, field_08) == 0x8, "R5Obj_002bc640_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc640_self, field_0c) == 0xc, "R5Obj_002bc640_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc640_self, field_10) == 0x10, "R5Obj_002bc640_self field_10");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc640_self, field_14) == 0x14, "R5Obj_002bc640_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc640_self, field_18) == 0x18, "R5Obj_002bc640_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bc640_self, field_1c) == 0x1c, "R5Obj_002bc640_self field_1c");
#endif

typedef struct R5Obj_002bd42c_value {
    u8 pad_3c[0x3c];
    u16 field_3c;
} R5Obj_002bd42c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bd42c_value, field_3c) == 0x3c, "R5Obj_002bd42c_value field_3c");
#endif

typedef struct R5Obj_002bda8c_value {
    u8 pad_38[0x38];
    s32 field_38;
} R5Obj_002bda8c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bda8c_value, field_38) == 0x38, "R5Obj_002bda8c_value field_38");
#endif

typedef struct R5Obj_002be21c_value {
    u8 pad_10[0x10];
    u32 field_10;
    u8 pad_24[0x10];
    s32 field_24;
    s32 field_28;
} R5Obj_002be21c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be21c_value, field_10) == 0x10, "R5Obj_002be21c_value field_10");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be21c_value, field_24) == 0x24, "R5Obj_002be21c_value field_24");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be21c_value, field_28) == 0x28, "R5Obj_002be21c_value field_28");
#endif

typedef struct R5Obj_002be230_value {
    u8 pad_20[0x20];
    u32 field_20;
} R5Obj_002be230_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be230_value, field_20) == 0x20, "R5Obj_002be230_value field_20");
#endif

typedef struct R5Obj_002be63c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_08[0x4];
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u32 field_20;
} R5Obj_002be63c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be63c_self, field_00) == 0x0, "R5Obj_002be63c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be63c_self, field_08) == 0x8, "R5Obj_002be63c_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be63c_self, field_0c) == 0xc, "R5Obj_002be63c_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be63c_self, field_10) == 0x10, "R5Obj_002be63c_self field_10");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be63c_self, field_14) == 0x14, "R5Obj_002be63c_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be63c_self, field_18) == 0x18, "R5Obj_002be63c_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be63c_self, field_1c) == 0x1c, "R5Obj_002be63c_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be63c_self, field_20) == 0x20, "R5Obj_002be63c_self field_20");
#endif

typedef struct R5Obj_002be680_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002be680_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be680_self, field_00) == 0x0, "R5Obj_002be680_self field_00");
#endif

typedef struct R5Obj_002be6bc_self {
    s32 field_00;
} R5Obj_002be6bc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be6bc_self, field_00) == 0x0, "R5Obj_002be6bc_self field_00");
#endif

typedef struct R5Obj_002be6c8_self {
    s32 field_00;
} R5Obj_002be6c8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be6c8_self, field_00) == 0x0, "R5Obj_002be6c8_self field_00");
#endif

typedef struct R5Obj_002be900_self {
    s32 field_00;
} R5Obj_002be900_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002be900_self, field_00) == 0x0, "R5Obj_002be900_self field_00");
#endif

typedef struct R5Obj_002beb64_self {
    u32 field_00;
    u32 field_04;
} R5Obj_002beb64_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002beb64_self, field_00) == 0x0, "R5Obj_002beb64_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002beb64_self, field_04) == 0x4, "R5Obj_002beb64_self field_04");
#endif

typedef struct R5Obj_002beedc_self {
    u32 field_00;
    u32 field_04;
    u8 field_08;
} R5Obj_002beedc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002beedc_self, field_00) == 0x0, "R5Obj_002beedc_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002beedc_self, field_04) == 0x4, "R5Obj_002beedc_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002beedc_self, field_08) == 0x8, "R5Obj_002beedc_self field_08");
#endif

typedef struct R5Obj_002bf270_value {
    u8 pad_08[0x8];
    u32 field_08;
} R5Obj_002bf270_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002bf270_value, field_08) == 0x8, "R5Obj_002bf270_value field_08");
#endif

typedef struct R5Obj_002c4620_value {
    u8 pad_18[0x18];
    u32 field_18;
} R5Obj_002c4620_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c4620_value, field_18) == 0x18, "R5Obj_002c4620_value field_18");
#endif

typedef struct R5Obj_002c4964_other {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
} R5Obj_002c4964_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c4964_other, field_00) == 0x0, "R5Obj_002c4964_other field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c4964_other, field_04) == 0x4, "R5Obj_002c4964_other field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c4964_other, field_08) == 0x8, "R5Obj_002c4964_other field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c4964_other, field_0c) == 0xc, "R5Obj_002c4964_other field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c4964_other, field_10) == 0x10, "R5Obj_002c4964_other field_10");
#endif

typedef struct R5Obj_002c4e20_extra {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002c4e20_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c4e20_extra, field_04) == 0x4, "R5Obj_002c4e20_extra field_04");
#endif

typedef struct R5Obj_002c5104_extra {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002c5104_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c5104_extra, field_04) == 0x4, "R5Obj_002c5104_extra field_04");
#endif

typedef struct R5Obj_002c5110_extra {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002c5110_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c5110_extra, field_04) == 0x4, "R5Obj_002c5110_extra field_04");
#endif

typedef struct R5Obj_002c5528_extra {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002c5528_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c5528_extra, field_04) == 0x4, "R5Obj_002c5528_extra field_04");
#endif

typedef struct R5Obj_002c6300_value {
    u8 pad_220[0x220];
    u32 field_220;
} R5Obj_002c6300_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c6300_value, field_220) == 0x220, "R5Obj_002c6300_value field_220");
#endif

typedef struct R5Obj_002c63b8_self {
    u32 field_00;
    u32 field_04;
} R5Obj_002c63b8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c63b8_self, field_00) == 0x0, "R5Obj_002c63b8_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c63b8_self, field_04) == 0x4, "R5Obj_002c63b8_self field_04");
#endif

typedef struct R5Obj_002c63c8_self {
    u32 field_00;
} R5Obj_002c63c8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c63c8_self, field_00) == 0x0, "R5Obj_002c63c8_self field_00");
#endif

typedef struct R5Obj_002c63d4_value {
    u8 pad_04[0x4];
    u32 field_04;
} R5Obj_002c63d4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c63d4_value, field_04) == 0x4, "R5Obj_002c63d4_value field_04");
#endif

typedef struct R5Obj_002c63e0_value {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_002c63e0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c63e0_value, field_04) == 0x4, "R5Obj_002c63e0_value field_04");
#endif

typedef struct R5Obj_002c64bc_self {
    s32 field_00;
} R5Obj_002c64bc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c64bc_self, field_00) == 0x0, "R5Obj_002c64bc_self field_00");
#endif

typedef struct R5Obj_002c8c60_value {
    u8 pad_32c[0x32c];
    s32 field_32c;
} R5Obj_002c8c60_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8c60_value, field_32c) == 0x32c, "R5Obj_002c8c60_value field_32c");
#endif

typedef struct R5Obj_002c8c80_value {
    u8 pad_320[0x320];
    u32 field_320;
} R5Obj_002c8c80_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8c80_value, field_320) == 0x320, "R5Obj_002c8c80_value field_320");
#endif

typedef struct R5Obj_002c8c8c_value {
    u8 pad_324[0x324];
    u32 field_324;
} R5Obj_002c8c8c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8c8c_value, field_324) == 0x324, "R5Obj_002c8c8c_value field_324");
#endif

typedef struct R5Obj_002c8ca8_value {
    u8 pad_162[0x162];
    u8 field_162;
} R5Obj_002c8ca8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002c8ca8_value, field_162) == 0x162, "R5Obj_002c8ca8_value field_162");
#endif

extern u8 r5_sym_0048c5f4[];
extern u8 r5_sym_004b036c[];
extern u8 r5_sym_004b077c[];
extern u8 r5_sym_004b08e8[];
extern u8 r5_sym_004b0914[];
extern u8 r5_sym_004d8588[];
extern u8 r5_sym_004d858c[];
extern u8 r5_sym_004fb428[];
extern u8 r5_sym_004fbca0[];
extern u8 r5_sym_004fbca4[];
extern u8 r5_sym_004fbca8[];
extern u8 r5_sym_004fbec8[];
extern u8 r5_sym_004fbecc[];
extern u8 r5_sym_004fbed0[];
extern u8 r5_sym_004fbed4[];
extern u8 r5_sym_004fbed8[];
extern u8 r5_sym_004fbf94[];
extern u8 r5_sym_004fc108[];
extern u8 r5_sym_004fc10c[];
extern u8 r5_sym_00570fdc[];
extern u8 r5_sym_00573188[];
extern u8 r5_sym_0057318c[];
extern u8 r5_sym_00573190[];
extern u8 r5_dataptr_004bf000[];
extern u8 r5_dataptr_004ce980[];
extern u8 r5_dataptr_004ce9d0[];
extern u8 r5_dataptr_004cea70[];
extern u8 r5_dataptr_004cea98[];
extern u8 r5_dataptr_004ceac0[];
extern u8 r5_dataptr_004ceae8[];
extern u8 r5_dataptr_004ceb10[];
extern u8 r5_dataptr_004ceb60[];
extern u8 r5_dataptr_004ceb88[];
extern u8 r5_dataptr_004cec00[];
extern u8 r5_dataptr_004cec28[];
extern u8 r5_dataptr_004cec50[];
extern u8 r5_dataptr_004cec78[];
extern u8 r5_dataptr_004ceca0[];
extern u8 r5_dataptr_004cecc8[];
extern u8 r5_dataptr_004ced40[];
extern u8 r5_dataptr_004ced68[];
extern u8 r5_dataptr_004ced90[];
extern u8 r5_dataptr_004cef20[];
extern u8 r5_dataptr_004cef48[];
extern u8 r5_dataptr_004cef70[];
extern u8 r5_dataptr_004cef98[];
extern u8 r5_dataptr_004cefc0[];
extern u8 r5_dataptr_004cefe8[];
extern u8 r5_dataptr_004cf038[];
extern u8 r5_dataptr_004cf060[];
extern u8 r5_dataptr_004cf088[];
extern u8 r5_dataptr_004cf0b0[];
extern u8 r5_dataptr_004cf0d8[];
extern u8 r5_dataptr_004cf100[];
extern u8 r5_dataptr_004cf128[];
extern u8 r5_dataptr_004cf260[];
extern u8 r5_dataptr_004cf288[];
extern u8 r5_dataptr_004cf2b0[];
extern u8 r5_dataptr_004cf2d8[];
extern u8 r5_dataptr_004cf410[];
extern u8 r5_dataptr_004cf548[];
extern u8 r5_dataptr_004cf570[];
extern u8 r5_dataptr_004cf598[];
extern u8 r5_dataptr_004cf5c0[];
extern u8 r5_dataptr_004cf5e8[];
extern u8 r5_dataptr_004cf610[];
extern u8 r5_dataptr_004cf638[];
extern u8 r5_dataptr_004d0918[];
extern u8 r5_dataptr_004d1f38[];
extern u8 r5_dataptr_004d1f48[];
extern u8 r5_dataptr_004d1fb8[];
extern u8 r5_dataptr_004d2140[];
extern u8 r5_dataptr_004d21c0[];
extern u8 r5_dataptr_004d2248[];
extern u8 r5_dataptr_004d2420[];
extern u8 r5_dataptr_004d25f0[];
extern u8 r5_dataptr_004d2628[];
extern u8 r5_dataptr_004d1ec0[];
extern u8 r5_str_004b0318[];
extern u8 r5_str_004b037c[];
extern u8 r5_str_004b08ec[];

void r5_vtable_init_00261288(R5Obj_00261288_self *self, u32 extra);
void r5_vtable_init_00261304(R5Obj_00261304_self *self);
void r5_vtable_init_00261560(R5Obj_00261560_self *self);
void r5_vtable_init_00261600(R5Obj_00261600_self *self);
void r5_vtable_init_002616d4(R5Obj_002616d4_self *self);
void r5_vtable_init_00261964(R5Obj_00261964_self *self, u32 extra);
void r5_vtable_init_002619e0(R5Obj_002619e0_self *self);
void r5_vtable_init_00261a2c(R5Obj_00261a2c_self *self, u32 extra);
void r5_vtable_init_00261aa8(R5Obj_00261aa8_self *self);
void r5_vtable_init_00261af4(R5Obj_00261af4_self *self, u32 extra);
void r5_vtable_init_00261b70(R5Obj_00261b70_self *self);
void r5_vtable_init_00261bbc(R5Obj_00261bbc_self *self, u32 extra);
void r5_vtable_init_00261c38(R5Obj_00261c38_self *self);
void r5_vtable_init_00261c84(R5Obj_00261c84_self *self, u32 extra);
void r5_vtable_init_00261d00(R5Obj_00261d00_self *self);
void r5_vtable_init_00261d4c(R5Obj_00261d4c_self *self, u32 extra);
void r5_vtable_init_00261dc8(R5Obj_00261dc8_self *self);
void r5_vtable_init_00261e14(R5Obj_00261e14_self *self, u32 extra);
void r5_vtable_init_00261e90(R5Obj_00261e90_self *self);
void r5_vtable_init_0026203c(R5Obj_0026203c_self *self);
void r5_vtable_init_002620a4(R5Obj_002620a4_self *self);
void r5_vtable_init_002620ec(R5Obj_002620ec_self *self);
void r5_vtable_init_0026218c(R5Obj_0026218c_self *self);
void r5_vtable_init_002621e0(R5Obj_002621e0_self *self);
void r5_vtable_init_00262280(R5Obj_00262280_self *self);
void r5_vtable_init_002622d8(R5Obj_002622d8_self *self, u32 extra);
void r5_vtable_init_00262354(R5Obj_00262354_self *self);
void r5_vtable_init_0026239c(R5Obj_0026239c_self *self);
void r5_vtable_init_00262404(R5Obj_00262404_self *self);
void r5_vtable_init_00262450(R5Obj_00262450_self *self, u32 extra);
void r5_vtable_init_002624cc(R5Obj_002624cc_self *self);
void r5_vtable_init_00262728(R5Obj_00262728_self *self, u32 extra);
void r5_vtable_init_002627a4(R5Obj_002627a4_self *self);
void r5_vtable_init_002627ec(R5Obj_002627ec_self *self);
void r5_vtable_init_00262854(R5Obj_00262854_self *self);
void r5_vtable_init_002628a0(R5Obj_002628a0_self *self, u32 extra);
void r5_vtable_init_0026291c(R5Obj_0026291c_self *self);
void r5_vtable_init_00263718(R5Obj_00263718_self *self, u32 extra);
void r5_vtable_init_00263794(R5Obj_00263794_self *self);
void r5_vtable_init_002637e4(R5Obj_002637e4_self *self, u32 extra, u32 count, u32 flags);
void r5_vtable_init_00263874(R5Obj_00263874_self *self);
void r5_vtable_init_002638bc(R5Obj_002638bc_self *self);
void r5_vtable_init_0026395c(R5Obj_0026395c_self *self);
void r5_vtable_init_002639b8(R5Obj_002639b8_self *self, u32 extra, u8 count);
void r5_vtable_init_00263a48(R5Obj_00263a48_self *self);
void r5_vtable_init_00263a94(R5Obj_00263a94_self *self, u32 extra);
void r5_vtable_init_00263b10(R5Obj_00263b10_self *self);
void r5_vtable_init_00263b58(R5Obj_00263b58_self *self);
void r5_vtable_init_00263bf8(R5Obj_00263bf8_self *self);
void r5_vtable_init_00263db8(R5Obj_00263db8_self *self, u32 extra, u32 count);
void r5_vtable_init_00263e48(R5Obj_00263e48_self *self);
void r5_vtable_init_00263e94(R5Obj_00263e94_self *self, u32 extra);
void r5_vtable_init_00263f10(R5Obj_00263f10_self *self);
void r5_vtable_init_00263f58(R5Obj_00263f58_self *self);
void r5_vtable_init_00263ff8(R5Obj_00263ff8_self *self);
void r5_vtable_init_0026404c(R5Obj_0026404c_self *self);
void r5_vtable_init_002640b4(R5Obj_002640b4_self *self);
void r5_vtable_init_002640fc(R5Obj_002640fc_self *self);
void r5_vtable_init_0026419c(R5Obj_0026419c_self *self);
void r5_vtable_init_002641f0(R5Obj_002641f0_self *self);
void r5_vtable_init_00264290(R5Obj_00264290_self *self);
void r5_vtable_init_002642e8(R5Obj_002642e8_self *self, u32 extra);
void r5_vtable_init_00264364(R5Obj_00264364_self *self);
void r5_vtable_init_002643ac(R5Obj_002643ac_self *self);
void r5_vtable_init_00264414(R5Obj_00264414_self *self);
void r5_vtable_init_0026445c(R5Obj_0026445c_self *self);
void r5_vtable_init_002644fc(R5Obj_002644fc_self *self);
void r5_vtable_init_00264554(R5Obj_00264554_self *self, u32 extra);
void r5_vtable_init_002645d0(R5Obj_002645d0_self *self);
void r5_vtable_init_00264620(R5Obj_00264620_self *self, u32 extra, u32 count, u32 flags);
void r5_vtable_init_002646b0(R5Obj_002646b0_self *self);
void r5_vtable_init_00264700(R5Obj_00264700_self *self, u32 extra, u32 count, u32 flags);
void r5_vtable_init_00264790(R5Obj_00264790_self *self);
void r5_vtable_init_002647d8(R5Obj_002647d8_self *self);
void r5_vtable_init_00264878(R5Obj_00264878_self *self);
void r5_vtable_init_002648cc(R5Obj_002648cc_self *self);
void r5_vtable_init_0026496c(R5Obj_0026496c_self *self);
void r5_vtable_init_002649c4(R5Obj_002649c4_self *self, u32 extra);
void r5_vtable_init_00264a40(R5Obj_00264a40_self *self);
void r5_vtable_init_00264a8c(R5Obj_00264a8c_self *self, u32 extra);
void r5_vtable_init_00264b08(R5Obj_00264b08_self *self);
void r5_vtable_init_00264b54(R5Obj_00264b54_self *self, u8 extra);
void r5_vtable_init_00264bd0(R5Obj_00264bd0_self *self);
void r5_vtable_init_00264c18(R5Obj_00264c18_self *self);
void r5_vtable_init_00264cb8(R5Obj_00264cb8_self *self);
void r5_getter_00266cec(R5Obj_00266cec_value *value, u32 extra);
u32 r5_const_00266cf4(R5Obj_00266cf4_value *value);
u32 r5_const_00266d58(R5Obj_00266d58_value *value);
s32 r5_leaf_00266d64(R5Obj_00266d64_value *value, u32 extra);
u32 r5_const_00267fcc(R5Obj_00267fcc_value *value);
u32 r5_const_00267fd8(R5Obj_00267fd8_value *value);
s32 r5_leaf_00267fe4(R5Obj_00267fe4_value *value, u32 extra);
void r5_noop_0026e62c(void);
void r5_noop_0026e634(void);
s32 r5_const_0026e780(R5Obj_0026e780_self *self, s32 extra);
void r5_getter_0026ee44(R5Obj_0026ee44_value *value, u16 extra);
u8 r5_const_0026ee5c(R5Obj_0026ee5c_value *value);
s32 r5_const_0026ee68(R5Obj_0026ee68_value *value);
s32 r5_const_0026ee70(R5Obj_0026ee70_value *value);
s32 r5_const_0026ee78(R5Obj_0026ee78_value *value);
s64 r5_const_0026ee80(R5Obj_0026ee80_value *value);
u8 r5_const_0026ee90(R5Obj_0026ee90_value *value);
u16 r5_const_0026ee98(R5Obj_0026ee98_value *value);
u16 r5_const_0026eea0(R5Obj_0026eea0_value *value);
u16 r5_const_0026eea8(R5Obj_0026eea8_value *value);
s32 r5_leaf_002719bc(R5Obj_002719bc_self *self);
u8 * r5_leaf_002728cc(R5Obj_002728cc_self *self);
u8 * r5_leaf_002728e0(R5Obj_002728e0_self *self);
void r5_noop_00272b48(void);
void r5_noop_00272b80(void);
void r5_noop_00272bb0(void);
u32 r5_const_00272bb8(void);
void r5_noop_00272bc0(void);
void r5_noop_00272bf0(void);
u32 r5_const_00272c20(void);
u32 r5_const_00272c28(void);
void r5_noop_00272c58(void);
u32 r5_const_00272ce8(void);
void r5_noop_00272cf0(void);
void r5_noop_00272cf8(void);
void r5_noop_00272d68(void);
void r5_noop_00272d98(void);
u32 r5_const_00272da0(void);
u64 r5_const_00272dc8(void);
u64 r5_const_00272dec(void);
u64 r5_const_00272e00(void);
u8 r5_const_00272e88(R5Obj_00272e88_value *value);
u32 r5_const_00276d8c(void);
void r5_noop_0027c280(void);
u32 r5_const_0027cf84(R5Obj_0027cf84_value *value);
void r5_getter_0027ec24(R5Obj_0027ec24_value *value, u32 extra, u32 count, u32 flags);
u8 r5_const_0027ec44(R5Obj_0027ec44_value *value);
s32 r5_const_0027ec58(R5Obj_0027ec58_value *value);
s32 r5_const_0027ec60(R5Obj_0027ec60_value *value);
u32 r5_const_0027ec68(R5Obj_0027ec68_value *value);
u64 r5_const_0027ec70(R5Obj_0027ec70_value *value);
u8 r5_const_0027ec7c(R5Obj_0027ec7c_value *value);
u16 r5_const_0027ec84(R5Obj_0027ec84_value *value);
u32 r5_const_0027ec8c(R5Obj_0027ec8c_value *value);
u64 r5_const_0027ec94(R5Obj_0027ec94_value *value);
u32 r5_const_00280508(void);
u8 r5_const_002815f0(R5Obj_002815f0_value *value);
s32 r5_const_002815fc(R5Obj_002815fc_value *value);
s32 r5_const_00281604(R5Obj_00281604_value *value);
u32 r5_const_0028160c(R5Obj_0028160c_value *value);
s64 r5_const_00281614(R5Obj_00281614_value *value);
u8 r5_const_00281624(R5Obj_00281624_value *value);
u16 r5_const_0028162c(R5Obj_0028162c_value *value);
u32 r5_const_00281634(R5Obj_00281634_value *value);
u32 r5_const_0028163c(R5Obj_0028163c_value *value);
void r5_noop_00282c48(void);
u32 r5_const_002861b0(void);
void r5_getter_002869bc(R5Obj_002869bc_value *value, u32 extra, u32 count, u32 flags);
u64 r5_const_00286b78(R5Obj_00286b78_value *value);
u32 r5_const_00287fe8(R5Obj_00287fe8_value *value);
void r5_noop_00287ffc(void);
void r5_getter_0028f698(R5Obj_0028f698_value *value, u32 extra);
u32 r5_const_0028f6a0(R5Obj_0028f6a0_value *value);
u8 r5_const_00291bd0(R5Obj_00291bd0_value *value);
s32 r5_const_00291bdc(R5Obj_00291bdc_value *value);
s32 r5_const_00291be4(R5Obj_00291be4_value *value);
s32 r5_const_00291bec(R5Obj_00291bec_value *value);
s64 r5_const_00291bf4(R5Obj_00291bf4_value *value);
u8 r5_const_00291c04(R5Obj_00291c04_value *value);
u8 r5_const_00291c0c(R5Obj_00291c0c_value *value);
u8 r5_const_00291c14(R5Obj_00291c14_value *value);
u8 r5_const_00291c1c(R5Obj_00291c1c_value *value);
void r5_noop_00293284(void);
u8 r5_const_002934d0(R5Obj_002934d0_value *value);
s32 r5_const_002934dc(R5Obj_002934dc_value *value);
u8 r5_const_002934e4(R5Obj_002934e4_value *value);
u8 r5_const_002934ec(R5Obj_002934ec_value *value);
u8 r5_const_002934f4(R5Obj_002934f4_value *value);
u8 r5_const_00293500(R5Obj_00293500_value *value);
u8 r5_const_00293508(R5Obj_00293508_value *value);
u8 r5_const_00293510(R5Obj_00293510_value *value);
u8 r5_const_00293518(R5Obj_00293518_value *value);
void r5_noop_00294280(void);
void r5_noop_00294288(void);
u32 r5_getter_0029a17c(R5Obj_0029a17c_value *value);
u64 r5_getter_0029a190(R5Obj_0029a190_value *value);
u64 r5_getter_0029a1e4(R5Obj_0029a1e4_value *value);
u32 r5_const_0029a204(void);
void r5_vtable_init_0029a820(R5Obj_0029a820_self *self);
void r5_vtable_init_0029a848(R5Obj_0029a848_self *self);
void r5_vtable_init_0029a858(R5Obj_0029a858_self *self);
u32 r5_const_0029a878(u32 value, u32 extra, u32 count);
u32 r5_getter_0029a8d8(R5Obj_0029a8d8_value *value);
void r5_noop_0029cc8c(void);
void r5_noop_0029cc94(void);
void r5_noop_0029cc9c(void);
void r5_noop_0029cca4(void);
void r5_leaf_0029f034(R5Obj_0029f034_self *self);
void r5_leaf_002a75dc(R5Obj_002a75dc_self *self);
void r5_getter_002abd04(R5Obj_002abd04_value *value, u16 extra);
u8 r5_const_002abd1c(R5Obj_002abd1c_value *value);
s32 r5_const_002abd28(R5Obj_002abd28_value *value);
s32 r5_const_002abd30(R5Obj_002abd30_value *value);
u16 r5_const_002abd38(R5Obj_002abd38_value *value);
u16 r5_const_002abd40(R5Obj_002abd40_value *value);
u8 r5_const_002abd4c(R5Obj_002abd4c_value *value);
u16 r5_const_002abd54(R5Obj_002abd54_value *value);
u16 r5_const_002abd5c(R5Obj_002abd5c_value *value);
u16 r5_const_002abd64(R5Obj_002abd64_value *value);
u8 r5_const_002ad4a0(R5Obj_002ad4a0_value *value);
s32 r5_const_002ad4ac(R5Obj_002ad4ac_value *value);
u8 r5_const_002ad4b4(R5Obj_002ad4b4_value *value);
u8 r5_const_002ad4bc(R5Obj_002ad4bc_value *value);
u8 r5_const_002ad4c4(R5Obj_002ad4c4_value *value);
u8 r5_const_002ad4d0(R5Obj_002ad4d0_value *value);
u8 r5_const_002ad4d8(R5Obj_002ad4d8_value *value);
u8 r5_const_002ad4e0(R5Obj_002ad4e0_value *value);
u8 r5_const_002ad4e8(R5Obj_002ad4e8_value *value);
void r5_noop_002afd8c(void);
u32 r5_const_002b4718(void);
void r5_getter_002b4720(R5Obj_002b4720_self *self);
void r5_getter_002b4858(R5Obj_002b4858_self *self, u8 extra);
u8 r5_const_002b4864(R5Obj_002b4864_self *self);
void r5_getter_002b4870(R5Obj_002b4870_self *self);
void r5_leaf_002b4888(R5Obj_002b4888_self *self);
void r5_noop_002b4920(void);
s32 r5_const_002b4940(R5Obj_002b4940_self *self);
void r5_leaf_002b5120(R5Obj_002b5120_self *self, R5Obj_002b5120_other *other);
void r5_leaf_002b5168(R5Obj_002b5168_value *value, s32 extra);
void r5_leaf_002b5270(R5Obj_002b5270_self *self);
void r5_vtable_init_002b54a4(R5Obj_002b54a4_self *self);
void r5_vtable_init_002b54c4(R5Obj_002b54c4_self *self);
void r5_vtable_init_002b54e4(R5Obj_002b54e4_self *self);
void r5_vtable_init_002b54f4(R5Obj_002b54f4_self *self);
void r5_noop_002b5514(void);
void r5_noop_002b551c(void);
void r5_noop_002b5524(void);
void r5_noop_002b552c(void);
void r5_noop_002b5534(void);
u32 r5_const_002b553c(void);
u8 * r5_const_002b5544(void);
u32 r5_const_002b5550(void);
void r5_noop_002b5558(void);
u32 r5_const_002b5560(void);
void r5_noop_002b5568(void);
u32 r5_const_002b5570(void);
void r5_noop_002b5578(void);
u32 r5_const_002b5580(void);
u32 r5_const_002b5a94(void);
void r5_vtable_init_002b5e30(R5Obj_002b5e30_self *self);
void r5_vtable_init_002b5e40(R5Obj_002b5e40_self *self);
void r5_noop_002b5e60(void);
void r5_noop_002b5e68(void);
void r5_noop_002b5e70(void);
void r5_noop_002b5e78(void);
u32 r5_const_002b5e80(void);
u32 r5_const_002b5e88(void);
void r5_noop_002b5e90(void);
u32 r5_const_002b5e98(void);
u32 r5_const_002b5ea0(void);
u32 r5_const_002b5ea8(void);
void r5_noop_002b5eb0(void);
void r5_noop_002b5eb8(void);
void r5_noop_002b5ec0(void);
void r5_noop_002b5ec8(void);
void r5_leaf_002b6404(R5Obj_002b6404_self *self);
void r5_noop_002b65f8(void);
void r5_getter_002b6848(R5Obj_002b6848_self *self);
void r5_noop_002b7154(void);
void r5_noop_002b715c(void);
void r5_noop_002b7164(void);
void r5_vtable_init_002b7390(R5Obj_002b7390_self *self);
void r5_vtable_init_002b73a0(R5Obj_002b73a0_self *self);
u8 * r5_const_002b73c0(void);
void r5_noop_002b73cc(void);
void r5_noop_002b73d4(void);
void r5_noop_002b73dc(void);
u32 r5_const_002b73e4(void);
u32 r5_const_002b73ec(void);
u32 r5_const_002b73f4(void);
u32 r5_const_002b73fc(void);
void r5_noop_002b7470(void);
u8 * r5_const_002b7478(void);
u32 r5_const_002b7484(void);
void r5_noop_002b748c(void);
void r5_noop_002b7494(void);
void r5_noop_002b749c(void);
void r5_noop_002b74a4(void);
void r5_noop_002b74ac(void);
void r5_noop_002b74b4(void);
void r5_noop_002b74bc(void);
void r5_noop_002b74c4(void);
void r5_noop_002b74cc(void);
void r5_noop_002b74d4(void);
void r5_noop_002b74dc(void);
void r5_noop_002b74e4(void);
void r5_noop_002b74ec(void);
void r5_noop_002b74f4(void);
void r5_noop_002b74fc(void);
void r5_vtable_init_002b7b90(R5Obj_002b7b90_self *self);
void r5_vtable_init_002b7cd8(R5Obj_002b7cd8_self *self);
void r5_vtable_init_002b7ce8(R5Obj_002b7ce8_self *self);
u8 * r5_const_002b7d08(void);
void r5_noop_002b7d14(void);
void r5_noop_002b7d1c(void);
void r5_noop_002b7d24(void);
u32 r5_const_002b7d2c(void);
u32 r5_const_002b7d34(void);
void r5_noop_002b7d3c(void);
u32 r5_const_002b7d44(void);
u32 r5_const_002b7d4c(void);
void r5_noop_002b7d54(void);
u32 r5_const_002b7d5c(void);
u32 r5_leaf_002b7d64(u32 value, u32 extra, R5Obj_002b7d64_third *third, R5Obj_002b7d64_fourth *fourth);
u32 r5_const_002b7d78(void);
u32 r5_const_002b7d80(void);
void r5_noop_002b7d88(void);
void r5_noop_002b7d90(void);
void r5_noop_002b7d98(void);
void r5_noop_002b7da0(void);
void r5_noop_002b7da8(void);
void r5_noop_002b7db0(void);
void r5_noop_002b7db8(void);
void r5_noop_002b7dc0(void);
void r5_noop_002b7dc8(void);
void r5_noop_002b7dd0(void);
void r5_noop_002b7dd8(void);
void r5_noop_002b7de0(void);
void r5_noop_002b7de8(void);
void r5_noop_002b7df0(void);
u32 r5_const_002b7df8(void);
void r5_vtable_init_002b85e0(R5Obj_002b85e0_self *self);
void r5_vtable_init_002b875c(R5Obj_002b875c_self *self);
void r5_vtable_init_002b876c(R5Obj_002b876c_self *self);
void r5_noop_002b878c(void);
void r5_noop_002b8794(void);
u32 r5_const_002b879c(void);
void r5_noop_002b87a4(void);
u32 r5_const_002b87ac(void);
u32 r5_const_002b87b4(void);
void r5_noop_002b87bc(void);
void r5_noop_002b87c4(void);
void r5_noop_002b87cc(void);
u32 r5_const_002b87d4(void);
u32 r5_const_002b87dc(void);
void r5_noop_002b87e4(void);
void r5_noop_002b87ec(void);
void r5_noop_002b87f4(void);
void r5_noop_002b87fc(void);
u32 r5_const_002b8804(void);
u32 r5_const_002b880c(void);
u32 r5_const_002b8814(void);
u32 r5_const_002b881c(void);
u32 r5_const_002b8824(void);
u32 r5_const_002b882c(void);
u32 r5_const_002b8834(void);
u32 r5_const_002b883c(void);
void r5_vtable_init_002b8d64(R5Obj_002b8d64_self *self);
void r5_getter_002b8f98(R5Obj_002b8f98_value *value, u8 extra);
void r5_noop_002b8fa0(void);
u8 r5_const_002b902c(R5Obj_002b902c_value *value);
void r5_noop_002b90ec(void);
void r5_noop_002b90f4(void);
void r5_noop_002b90fc(void);
void r5_noop_002b9104(void);
void r5_noop_002b910c(void);
u32 r5_const_002b9114(void);
u32 r5_const_002b911c(void);
u32 r5_const_002b9124(void);
u64 r5_const_002b978c(void);
void r5_noop_002b9f30(void);
void r5_noop_002b9f38(void);
void r5_noop_002b9f40(void);
void r5_noop_002baa38(void);
void r5_vtable_init_002bb694(R5Obj_002bb694_self *self);
void r5_vtable_init_002bb6c0(R5Obj_002bb6c0_self *self);
void r5_getter_002bb6e0(R5Obj_002bb6e0_value *value, u32 extra);
u32 r5_const_002bb6f0(R5Obj_002bb6f0_value *value, u8 *extra);
void r5_noop_002bbadc(void);
void r5_noop_002bbae4(void);
void r5_noop_002bbaec(void);
void r5_noop_002bbaf4(void);
void r5_noop_002bbafc(void);
void r5_noop_002bbb04(void);
void r5_noop_002bbb0c(void);
void r5_vtable_init_002bc640(R5Obj_002bc640_self *self);
u16 r5_const_002bd42c(R5Obj_002bd42c_value *value);
u8 r5_const_002bda8c(R5Obj_002bda8c_value *value, s32 extra);
void r5_getter_002be21c(R5Obj_002be21c_value *value, s32 extra);
u32 r5_const_002be230(R5Obj_002be230_value *value);
void r5_vtable_init_002be63c(R5Obj_002be63c_self *self);
void r5_vtable_init_002be680(R5Obj_002be680_self *self);
u16 r5_const_002be6bc(R5Obj_002be6bc_self *self);
u8 r5_const_002be6c8(R5Obj_002be6c8_self *self);
s32 r5_leaf_002be900(R5Obj_002be900_self *self);
void r5_leaf_002beb20(u32 value, u32 extra, u32 count);
void r5_leaf_002beb64(R5Obj_002beb64_self *self, u32 extra, u32 count);
void r5_getter_002beedc(R5Obj_002beedc_self *self);
u32 r5_getter_002bf270(R5Obj_002bf270_value *value, u32 extra);
u8 r5_const_002c047c(s8 value);
u32 r5_const_002c4620(R5Obj_002c4620_value *value);
u8 * r5_const_002c4628(void);
u32 r5_const_002c48fc(void);
u32 r5_const_002c4904(void);
u32 r5_const_002c4910(void);
void r5_noop_002c4918(void);
u32 r5_const_002c4920(void);
u32 r5_leaf_002c4964(u32 value, R5Obj_002c4964_other *other);
u8 * r5_const_002c4c90(void);
u8 * r5_leaf_002c4db0(u32 value);
u8 * r5_const_002c4df4(void);
void r5_noop_002c4e00(void);
void r5_noop_002c4e08(void);
void r5_noop_002c4e10(void);
void r5_noop_002c4e18(void);
void r5_getter_002c4e20(u32 value, R5Obj_002c4e20_extra *extra, u8 count);
void r5_getter_002c5104(u32 value, R5Obj_002c5104_extra *extra, u32 count);
void r5_getter_002c5110(u32 value, R5Obj_002c5110_extra *extra, u32 count);
u8 * r5_const_002c5348(void);
u32 r5_const_002c53c8(void);
void r5_noop_002c54c4(void);
void r5_noop_002c54cc(void);
void r5_noop_002c54d4(void);
void r5_noop_002c5520(void);
void r5_getter_002c5528(u32 value, R5Obj_002c5528_extra *extra);
void r5_noop_002c5538(void);
u32 r5_getter_002c6300(R5Obj_002c6300_value *value);
u32 r5_leaf_002c63b8(R5Obj_002c63b8_self *self);
u32 r5_leaf_002c63c8(R5Obj_002c63c8_self *self, u32 extra);
u32 r5_getter_002c63d4(R5Obj_002c63d4_value *value);
u32 r5_leaf_002c63e0(R5Obj_002c63e0_value *value);
u8 r5_const_002c64bc(R5Obj_002c64bc_self *self);
u8 r5_const_002c8c60(R5Obj_002c8c60_value *value);
u32 r5_const_002c8c80(R5Obj_002c8c80_value *value);
u32 r5_const_002c8c8c(R5Obj_002c8c8c_value *value);
u8 r5_const_002c8ca8(R5Obj_002c8ca8_value *value);
void r5_noop_002cc020(void);
void r5_noop_002cc048(void);
void r5_noop_002cc050(void);

#endif /* R5_LEAVES_H */
