#ifndef R5_26_H
#define R5_26_H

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

typedef struct R5Obj_00260f50_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00260f50_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00260f50_self, field_00) == 0x0, "R5Obj_00260f50_self field_00");
#endif

typedef struct R5Obj_00260fc4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
} R5Obj_00260fc4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00260fc4_self, field_00) == 0x0, "R5Obj_00260fc4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00260fc4_self, field_04) == 0x4, "R5Obj_00260fc4_self field_04");
#endif

typedef struct R5Obj_00261034_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00261034_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261034_self, field_00) == 0x0, "R5Obj_00261034_self field_00");
#endif

typedef struct R5Obj_00261074_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00261074_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261074_self, field_00) == 0x0, "R5Obj_00261074_self field_00");
#endif

typedef struct R5Obj_002610b4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002610b4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002610b4_self, field_00) == 0x0, "R5Obj_002610b4_self field_00");
#endif

typedef struct R5Obj_00261128_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
} R5Obj_00261128_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261128_self, field_00) == 0x0, "R5Obj_00261128_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261128_self, field_04) == 0x4, "R5Obj_00261128_self field_04");
#endif

typedef struct R5Obj_00261198_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00261198_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261198_self, field_00) == 0x0, "R5Obj_00261198_self field_00");
#endif

typedef struct R5Obj_002611d8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002611d8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002611d8_self, field_00) == 0x0, "R5Obj_002611d8_self field_00");
#endif

typedef struct R5Obj_00261218_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00261218_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261218_self, field_00) == 0x0, "R5Obj_00261218_self field_00");
#endif

typedef struct R5Obj_00261314_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00261314_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261314_self, field_00) == 0x0, "R5Obj_00261314_self field_00");
#endif

typedef struct R5Obj_0026138c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
} R5Obj_0026138c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026138c_self, field_00) == 0x0, "R5Obj_0026138c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026138c_self, field_04) == 0x4, "R5Obj_0026138c_self field_04");
#endif

typedef struct R5Obj_00261444_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00261444_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261444_self, field_00) == 0x0, "R5Obj_00261444_self field_00");
#endif

typedef struct R5Obj_00261494_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00261494_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261494_self, field_00) == 0x0, "R5Obj_00261494_self field_00");
#endif

typedef struct R5Obj_002614e4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002614e4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002614e4_self, field_00) == 0x0, "R5Obj_002614e4_self field_00");
#endif

typedef struct R5Obj_0026161c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026161c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026161c_self, field_00) == 0x0, "R5Obj_0026161c_self field_00");
#endif

typedef struct R5Obj_00261658_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
    float field_08;
} R5Obj_00261658_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261658_other, field_00) == 0x0, "R5Obj_00261658_other field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261658_other, field_04) == 0x4, "R5Obj_00261658_other field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261658_other, field_08) == 0x8, "R5Obj_00261658_other field_08");
#endif

typedef struct R5Obj_002616e4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002616e4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002616e4_self, field_00) == 0x0, "R5Obj_002616e4_self field_00");
#endif

typedef struct R5Obj_0026176c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
} R5Obj_0026176c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026176c_self, field_00) == 0x0, "R5Obj_0026176c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026176c_self, field_04) == 0x4, "R5Obj_0026176c_self field_04");
#endif

typedef struct R5Obj_00261844_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00261844_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261844_self, field_00) == 0x0, "R5Obj_00261844_self field_00");
#endif

typedef struct R5Obj_00261894_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00261894_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261894_self, field_00) == 0x0, "R5Obj_00261894_self field_00");
#endif

typedef struct R5Obj_002618e4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002618e4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002618e4_self, field_00) == 0x0, "R5Obj_002618e4_self field_00");
#endif

typedef struct R5Obj_002619f0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002619f0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002619f0_self, field_00) == 0x0, "R5Obj_002619f0_self field_00");
#endif

typedef struct R5Obj_00261ab8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00261ab8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261ab8_self, field_00) == 0x0, "R5Obj_00261ab8_self field_00");
#endif

typedef struct R5Obj_00261b80_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00261b80_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261b80_self, field_00) == 0x0, "R5Obj_00261b80_self field_00");
#endif

typedef struct R5Obj_00261c48_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00261c48_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261c48_self, field_00) == 0x0, "R5Obj_00261c48_self field_00");
#endif

typedef struct R5Obj_00261d10_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00261d10_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261d10_self, field_00) == 0x0, "R5Obj_00261d10_self field_00");
#endif

typedef struct R5Obj_00261dd8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00261dd8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261dd8_self, field_00) == 0x0, "R5Obj_00261dd8_self field_00");
#endif

typedef struct R5Obj_00261ea0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00261ea0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261ea0_self, field_00) == 0x0, "R5Obj_00261ea0_self field_00");
#endif

typedef struct R5Obj_00261ee0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
} R5Obj_00261ee0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261ee0_self, field_00) == 0x0, "R5Obj_00261ee0_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261ee0_self, field_04) == 0x4, "R5Obj_00261ee0_self field_04");
#endif

typedef struct R5Obj_00261f50_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00261f50_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261f50_self, field_00) == 0x0, "R5Obj_00261f50_self field_00");
#endif

typedef struct R5Obj_00261f90_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00261f90_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261f90_self, field_00) == 0x0, "R5Obj_00261f90_self field_00");
#endif

typedef struct R5Obj_00261fd0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00261fd0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00261fd0_self, field_00) == 0x0, "R5Obj_00261fd0_self field_00");
#endif

typedef struct R5Obj_002620b4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002620b4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002620b4_self, field_00) == 0x0, "R5Obj_002620b4_self field_00");
#endif

typedef struct R5Obj_002621a8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002621a8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002621a8_self, field_00) == 0x0, "R5Obj_002621a8_self field_00");
#endif

typedef struct R5Obj_0026229c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026229c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026229c_self, field_00) == 0x0, "R5Obj_0026229c_self field_00");
#endif

typedef struct R5Obj_00262364_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00262364_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262364_self, field_00) == 0x0, "R5Obj_00262364_self field_00");
#endif

typedef struct R5Obj_00262414_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00262414_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262414_self, field_00) == 0x0, "R5Obj_00262414_self field_00");
#endif

typedef struct R5Obj_002624dc_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002624dc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002624dc_self, field_00) == 0x0, "R5Obj_002624dc_self field_00");
#endif

typedef struct R5Obj_0026251c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
} R5Obj_0026251c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026251c_self, field_00) == 0x0, "R5Obj_0026251c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026251c_self, field_04) == 0x4, "R5Obj_0026251c_self field_04");
#endif

typedef struct R5Obj_0026258c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_08[0x4];
    u32 field_08;
} R5Obj_0026258c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026258c_self, field_00) == 0x0, "R5Obj_0026258c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026258c_self, field_08) == 0x8, "R5Obj_0026258c_self field_08");
#endif

typedef struct R5Obj_00262604_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_08[0x4];
    u32 field_08;
} R5Obj_00262604_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262604_self, field_00) == 0x0, "R5Obj_00262604_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262604_self, field_08) == 0x8, "R5Obj_00262604_self field_08");
#endif

typedef struct R5Obj_0026267c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_08[0x4];
    u32 field_08;
} R5Obj_0026267c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026267c_self, field_00) == 0x0, "R5Obj_0026267c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026267c_self, field_08) == 0x8, "R5Obj_0026267c_self field_08");
#endif

typedef struct R5Obj_002627b4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002627b4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002627b4_self, field_00) == 0x0, "R5Obj_002627b4_self field_00");
#endif

typedef struct R5Obj_00262864_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00262864_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262864_self, field_00) == 0x0, "R5Obj_00262864_self field_00");
#endif

typedef struct R5Obj_0026292c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026292c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026292c_self, field_00) == 0x0, "R5Obj_0026292c_self field_00");
#endif

typedef struct R5Obj_0026296c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
} R5Obj_0026296c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026296c_self, field_00) == 0x0, "R5Obj_0026296c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026296c_self, field_04) == 0x4, "R5Obj_0026296c_self field_04");
#endif

typedef struct R5Obj_002629dc_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002629dc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002629dc_self, field_00) == 0x0, "R5Obj_002629dc_self field_00");
#endif

typedef struct R5Obj_00262a1c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00262a1c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262a1c_self, field_00) == 0x0, "R5Obj_00262a1c_self field_00");
#endif

typedef struct R5Obj_00262a5c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00262a5c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262a5c_self, field_00) == 0x0, "R5Obj_00262a5c_self field_00");
#endif

typedef struct R5Obj_00262ad0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
} R5Obj_00262ad0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262ad0_self, field_00) == 0x0, "R5Obj_00262ad0_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262ad0_self, field_04) == 0x4, "R5Obj_00262ad0_self field_04");
#endif

typedef struct R5Obj_00262b40_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00262b40_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262b40_self, field_00) == 0x0, "R5Obj_00262b40_self field_00");
#endif

typedef struct R5Obj_00262b80_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00262b80_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262b80_self, field_00) == 0x0, "R5Obj_00262b80_self field_00");
#endif

typedef struct R5Obj_00262bc0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00262bc0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262bc0_self, field_00) == 0x0, "R5Obj_00262bc0_self field_00");
#endif

typedef struct R5Obj_00262c34_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
} R5Obj_00262c34_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262c34_self, field_00) == 0x0, "R5Obj_00262c34_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262c34_self, field_04) == 0x4, "R5Obj_00262c34_self field_04");
#endif

typedef struct R5Obj_00262ca4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00262ca4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262ca4_self, field_00) == 0x0, "R5Obj_00262ca4_self field_00");
#endif

typedef struct R5Obj_00262ce4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00262ce4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262ce4_self, field_00) == 0x0, "R5Obj_00262ce4_self field_00");
#endif

typedef struct R5Obj_00262d24_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00262d24_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262d24_self, field_00) == 0x0, "R5Obj_00262d24_self field_00");
#endif

typedef struct R5Obj_00262d6c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
    u8 pad_14[0xc];
    u32 field_14;
} R5Obj_00262d6c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262d6c_self, field_00) == 0x0, "R5Obj_00262d6c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262d6c_self, field_04) == 0x4, "R5Obj_00262d6c_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262d6c_self, field_14) == 0x14, "R5Obj_00262d6c_self field_14");
#endif

typedef struct R5Obj_00262db8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
    u8 pad_14[0xc];
    u32 field_14;
} R5Obj_00262db8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262db8_self, field_00) == 0x0, "R5Obj_00262db8_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262db8_self, field_04) == 0x4, "R5Obj_00262db8_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262db8_self, field_14) == 0x14, "R5Obj_00262db8_self field_14");
#endif

typedef struct R5Obj_00262e48_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00262e48_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262e48_self, field_00) == 0x0, "R5Obj_00262e48_self field_00");
#endif

typedef struct R5Obj_00262e88_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00262e88_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262e88_self, field_00) == 0x0, "R5Obj_00262e88_self field_00");
#endif

typedef struct R5Obj_00262ec8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00262ec8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262ec8_self, field_00) == 0x0, "R5Obj_00262ec8_self field_00");
#endif

typedef struct R5Obj_00262f3c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
} R5Obj_00262f3c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262f3c_self, field_00) == 0x0, "R5Obj_00262f3c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262f3c_self, field_04) == 0x4, "R5Obj_00262f3c_self field_04");
#endif

typedef struct R5Obj_00262fac_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00262fac_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262fac_self, field_00) == 0x0, "R5Obj_00262fac_self field_00");
#endif

typedef struct R5Obj_00262fec_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00262fec_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00262fec_self, field_00) == 0x0, "R5Obj_00262fec_self field_00");
#endif

typedef struct R5Obj_0026302c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026302c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026302c_self, field_00) == 0x0, "R5Obj_0026302c_self field_00");
#endif

typedef struct R5Obj_00263074_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
    u8 pad_14[0xc];
    u32 field_14;
} R5Obj_00263074_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263074_self, field_00) == 0x0, "R5Obj_00263074_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263074_self, field_04) == 0x4, "R5Obj_00263074_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263074_self, field_14) == 0x14, "R5Obj_00263074_self field_14");
#endif

typedef struct R5Obj_002630c0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
    u8 pad_14[0xc];
    u32 field_14;
} R5Obj_002630c0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002630c0_self, field_00) == 0x0, "R5Obj_002630c0_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002630c0_self, field_04) == 0x4, "R5Obj_002630c0_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002630c0_self, field_14) == 0x14, "R5Obj_002630c0_self field_14");
#endif

typedef struct R5Obj_00263150_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00263150_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263150_self, field_00) == 0x0, "R5Obj_00263150_self field_00");
#endif

typedef struct R5Obj_00263190_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00263190_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263190_self, field_00) == 0x0, "R5Obj_00263190_self field_00");
#endif

typedef struct R5Obj_002631d0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002631d0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002631d0_self, field_00) == 0x0, "R5Obj_002631d0_self field_00");
#endif

typedef struct R5Obj_00263244_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
} R5Obj_00263244_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263244_self, field_00) == 0x0, "R5Obj_00263244_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263244_self, field_04) == 0x4, "R5Obj_00263244_self field_04");
#endif

typedef struct R5Obj_002632b4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_08[0x4];
    u32 field_08;
} R5Obj_002632b4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002632b4_self, field_00) == 0x0, "R5Obj_002632b4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002632b4_self, field_08) == 0x8, "R5Obj_002632b4_self field_08");
#endif

typedef struct R5Obj_0026332c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_08[0x4];
    u32 field_08;
} R5Obj_0026332c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026332c_self, field_00) == 0x0, "R5Obj_0026332c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026332c_self, field_08) == 0x8, "R5Obj_0026332c_self field_08");
#endif

typedef struct R5Obj_002633a4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_08[0x4];
    u32 field_08;
} R5Obj_002633a4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002633a4_self, field_00) == 0x0, "R5Obj_002633a4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002633a4_self, field_08) == 0x8, "R5Obj_002633a4_self field_08");
#endif

typedef struct R5Obj_00263454_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
} R5Obj_00263454_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263454_self, field_00) == 0x0, "R5Obj_00263454_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263454_self, field_04) == 0x4, "R5Obj_00263454_self field_04");
#endif

typedef struct R5Obj_002634c4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002634c4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002634c4_self, field_00) == 0x0, "R5Obj_002634c4_self field_00");
#endif

typedef struct R5Obj_00263504_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00263504_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263504_self, field_00) == 0x0, "R5Obj_00263504_self field_00");
#endif

typedef struct R5Obj_00263544_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00263544_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263544_self, field_00) == 0x0, "R5Obj_00263544_self field_00");
#endif

typedef struct R5Obj_002635b8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
} R5Obj_002635b8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002635b8_self, field_00) == 0x0, "R5Obj_002635b8_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002635b8_self, field_04) == 0x4, "R5Obj_002635b8_self field_04");
#endif

typedef struct R5Obj_00263628_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00263628_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263628_self, field_00) == 0x0, "R5Obj_00263628_self field_00");
#endif

typedef struct R5Obj_00263668_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00263668_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263668_self, field_00) == 0x0, "R5Obj_00263668_self field_00");
#endif

typedef struct R5Obj_002636a8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002636a8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002636a8_self, field_00) == 0x0, "R5Obj_002636a8_self field_00");
#endif

typedef struct R5Obj_002637a4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002637a4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002637a4_self, field_00) == 0x0, "R5Obj_002637a4_self field_00");
#endif

typedef struct R5Obj_00263884_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00263884_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263884_self, field_00) == 0x0, "R5Obj_00263884_self field_00");
#endif

typedef struct R5Obj_00263978_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00263978_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263978_self, field_00) == 0x0, "R5Obj_00263978_self field_00");
#endif

typedef struct R5Obj_00263a58_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00263a58_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263a58_self, field_00) == 0x0, "R5Obj_00263a58_self field_00");
#endif

typedef struct R5Obj_00263b20_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00263b20_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263b20_self, field_00) == 0x0, "R5Obj_00263b20_self field_00");
#endif

typedef struct R5Obj_00263c14_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00263c14_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263c14_self, field_00) == 0x0, "R5Obj_00263c14_self field_00");
#endif

typedef struct R5Obj_00263c54_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u8 m_u8;
        u32 m_u32;
    } field_04;
} R5Obj_00263c54_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263c54_self, field_00) == 0x0, "R5Obj_00263c54_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263c54_self, field_04) == 0x4, "R5Obj_00263c54_self field_04");
#endif

typedef struct R5Obj_00263cc4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00263cc4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263cc4_self, field_00) == 0x0, "R5Obj_00263cc4_self field_00");
#endif

typedef struct R5Obj_00263d04_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00263d04_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263d04_self, field_00) == 0x0, "R5Obj_00263d04_self field_00");
#endif

typedef struct R5Obj_00263d44_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00263d44_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263d44_self, field_00) == 0x0, "R5Obj_00263d44_self field_00");
#endif

typedef struct R5Obj_00263e58_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00263e58_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263e58_self, field_00) == 0x0, "R5Obj_00263e58_self field_00");
#endif

typedef struct R5Obj_00263f20_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00263f20_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00263f20_self, field_00) == 0x0, "R5Obj_00263f20_self field_00");
#endif

typedef struct R5Obj_00264014_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00264014_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264014_self, field_00) == 0x0, "R5Obj_00264014_self field_00");
#endif

typedef struct R5Obj_002640c4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002640c4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002640c4_self, field_00) == 0x0, "R5Obj_002640c4_self field_00");
#endif

typedef struct R5Obj_002641b8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002641b8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002641b8_self, field_00) == 0x0, "R5Obj_002641b8_self field_00");
#endif

typedef struct R5Obj_002642ac_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002642ac_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002642ac_self, field_00) == 0x0, "R5Obj_002642ac_self field_00");
#endif

typedef struct R5Obj_00264374_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00264374_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264374_self, field_00) == 0x0, "R5Obj_00264374_self field_00");
#endif

typedef struct R5Obj_00264424_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00264424_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264424_self, field_00) == 0x0, "R5Obj_00264424_self field_00");
#endif

typedef struct R5Obj_00264518_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00264518_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264518_self, field_00) == 0x0, "R5Obj_00264518_self field_00");
#endif

typedef struct R5Obj_002645e0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002645e0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002645e0_self, field_00) == 0x0, "R5Obj_002645e0_self field_00");
#endif

typedef struct R5Obj_002646c0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002646c0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002646c0_self, field_00) == 0x0, "R5Obj_002646c0_self field_00");
#endif

typedef struct R5Obj_002647a0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002647a0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002647a0_self, field_00) == 0x0, "R5Obj_002647a0_self field_00");
#endif

typedef struct R5Obj_00264894_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00264894_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264894_self, field_00) == 0x0, "R5Obj_00264894_self field_00");
#endif

typedef struct R5Obj_00264988_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00264988_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264988_self, field_00) == 0x0, "R5Obj_00264988_self field_00");
#endif

typedef struct R5Obj_00264a50_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00264a50_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264a50_self, field_00) == 0x0, "R5Obj_00264a50_self field_00");
#endif

typedef struct R5Obj_00264b18_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00264b18_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264b18_self, field_00) == 0x0, "R5Obj_00264b18_self field_00");
#endif

typedef struct R5Obj_00264be0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00264be0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264be0_self, field_00) == 0x0, "R5Obj_00264be0_self field_00");
#endif

typedef struct R5Obj_00264d18_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00264d18_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264d18_self, field_00) == 0x0, "R5Obj_00264d18_self field_00");
#endif

typedef struct R5Obj_00264d78_self {
    s32 field_00;
} R5Obj_00264d78_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264d78_self, field_00) == 0x0, "R5Obj_00264d78_self field_00");
#endif

typedef struct R5Obj_00264e00_other {
    s32 field_00;
} R5Obj_00264e00_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264e00_other, field_00) == 0x0, "R5Obj_00264e00_other field_00");
#endif

typedef struct R5Obj_00264e00_self {
    s32 field_00;
} R5Obj_00264e00_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264e00_self, field_00) == 0x0, "R5Obj_00264e00_self field_00");
#endif

typedef struct R5Obj_00264e3c_other {
    s32 field_00;
} R5Obj_00264e3c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00264e3c_other, field_00) == 0x0, "R5Obj_00264e3c_other field_00");
#endif

typedef struct R5Obj_002651bc_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002651bc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002651bc_self, field_00) == 0x0, "R5Obj_002651bc_self field_00");
#endif

typedef struct R5Obj_0026533c_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026533c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026533c_fourth, field_00) == 0x0, "R5Obj_0026533c_fourth field_00");
#endif

typedef struct R5Obj_00265420_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00265420_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00265420_fourth, field_00) == 0x0, "R5Obj_00265420_fourth field_00");
#endif

typedef struct R5Obj_002655fc_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_002655fc_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002655fc_value, field_14) == 0x14, "R5Obj_002655fc_value field_14");
#endif

typedef struct R5Obj_00265608_extra {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00265608_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00265608_extra, field_14) == 0x14, "R5Obj_00265608_extra field_14");
#endif

typedef struct R5Obj_00265638_self {
    s32 field_00;
} R5Obj_00265638_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00265638_self, field_00) == 0x0, "R5Obj_00265638_self field_00");
#endif

typedef struct R5Obj_00265654_self {
    s32 field_00;
} R5Obj_00265654_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00265654_self, field_00) == 0x0, "R5Obj_00265654_self field_00");
#endif

typedef struct R5Obj_0026569c_self {
    s32 field_00;
} R5Obj_0026569c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026569c_self, field_00) == 0x0, "R5Obj_0026569c_self field_00");
#endif

typedef struct R5Obj_002656e4_self {
    s32 field_00;
} R5Obj_002656e4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002656e4_self, field_00) == 0x0, "R5Obj_002656e4_self field_00");
#endif

typedef struct R5Obj_0026572c_other {
    s32 field_00;
} R5Obj_0026572c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026572c_other, field_00) == 0x0, "R5Obj_0026572c_other field_00");
#endif

typedef struct R5Obj_0026572c_self {
    s32 field_00;
} R5Obj_0026572c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026572c_self, field_00) == 0x0, "R5Obj_0026572c_self field_00");
#endif

typedef struct R5Obj_00265798_self {
    union {
        s32 m_s32;
        void * m_ptr;
    } field_00;
} R5Obj_00265798_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00265798_self, field_00) == 0x0, "R5Obj_00265798_self field_00");
#endif

typedef struct R5Obj_002657f0_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_002657f0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002657f0_value, field_14) == 0x14, "R5Obj_002657f0_value field_14");
#endif

typedef struct R5Obj_0026581c_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_0026581c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026581c_value, field_14) == 0x14, "R5Obj_0026581c_value field_14");
#endif

typedef struct R5Obj_00265844_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00265844_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00265844_value, field_14) == 0x14, "R5Obj_00265844_value field_14");
#endif

typedef struct R5Obj_0026586c_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_0026586c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026586c_value, field_14) == 0x14, "R5Obj_0026586c_value field_14");
#endif

typedef struct R5Obj_00265898_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00265898_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00265898_value, field_14) == 0x14, "R5Obj_00265898_value field_14");
#endif

typedef struct R5Obj_002658c4_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_002658c4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002658c4_value, field_14) == 0x14, "R5Obj_002658c4_value field_14");
#endif

typedef struct R5Obj_002658ec_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_002658ec_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002658ec_value, field_14) == 0x14, "R5Obj_002658ec_value field_14");
#endif

typedef struct R5Obj_00265914_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00265914_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00265914_value, field_14) == 0x14, "R5Obj_00265914_value field_14");
#endif

typedef struct R5Obj_00265940_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00265940_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00265940_value, field_14) == 0x14, "R5Obj_00265940_value field_14");
#endif

typedef struct R5Obj_0026596c_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_0026596c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026596c_value, field_14) == 0x14, "R5Obj_0026596c_value field_14");
#endif

typedef struct R5Obj_002659a0_other {
    s32 field_00;
} R5Obj_002659a0_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002659a0_other, field_00) == 0x0, "R5Obj_002659a0_other field_00");
#endif

typedef struct R5Obj_00265b3c_other {
    s8 field_00;
} R5Obj_00265b3c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00265b3c_other, field_00) == 0x0, "R5Obj_00265b3c_other field_00");
#endif

typedef struct R5Obj_00265b3c_self {
    s32 field_00;
} R5Obj_00265b3c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00265b3c_self, field_00) == 0x0, "R5Obj_00265b3c_self field_00");
#endif

typedef struct R5Obj_00265bfc_other {
    s8 field_00;
} R5Obj_00265bfc_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00265bfc_other, field_00) == 0x0, "R5Obj_00265bfc_other field_00");
#endif

typedef struct R5Obj_00265bfc_self {
    s32 field_00;
} R5Obj_00265bfc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00265bfc_self, field_00) == 0x0, "R5Obj_00265bfc_self field_00");
#endif

typedef struct R5Obj_00265cbc_value {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_00265cbc_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00265cbc_value, field_04) == 0x4, "R5Obj_00265cbc_value field_04");
#endif

typedef struct R5Obj_00265d3c_self {
    s32 field_00;
} R5Obj_00265d3c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00265d3c_self, field_00) == 0x0, "R5Obj_00265d3c_self field_00");
#endif

typedef struct R5Obj_00265d68_self {
    s32 field_00;
} R5Obj_00265d68_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00265d68_self, field_00) == 0x0, "R5Obj_00265d68_self field_00");
#endif

typedef struct R5Obj_00265d84_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00265d84_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00265d84_third, field_00) == 0x0, "R5Obj_00265d84_third field_00");
#endif

typedef struct R5Obj_00265e50_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00265e50_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00265e50_fourth, field_00) == 0x0, "R5Obj_00265e50_fourth field_00");
#endif

typedef struct R5Obj_00265e50_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00265e50_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00265e50_value, field_14) == 0x14, "R5Obj_00265e50_value field_14");
#endif

typedef struct R5Obj_00265ef4_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00265ef4_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00265ef4_fourth, field_00) == 0x0, "R5Obj_00265ef4_fourth field_00");
#endif

typedef struct R5Obj_00265ef4_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00265ef4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00265ef4_value, field_14) == 0x14, "R5Obj_00265ef4_value field_14");
#endif

typedef struct R5Obj_00265f94_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00265f94_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00265f94_fourth, field_00) == 0x0, "R5Obj_00265f94_fourth field_00");
#endif

typedef struct R5Obj_00265f94_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00265f94_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00265f94_value, field_14) == 0x14, "R5Obj_00265f94_value field_14");
#endif

typedef struct R5Obj_00266038_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00266038_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00266038_fourth, field_00) == 0x0, "R5Obj_00266038_fourth field_00");
#endif

typedef struct R5Obj_00266038_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00266038_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00266038_value, field_14) == 0x14, "R5Obj_00266038_value field_14");
#endif

typedef struct R5Obj_002660d8_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002660d8_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002660d8_fourth, field_00) == 0x0, "R5Obj_002660d8_fourth field_00");
#endif

typedef struct R5Obj_002660d8_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_002660d8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002660d8_value, field_14) == 0x14, "R5Obj_002660d8_value field_14");
#endif

typedef struct R5Obj_0026617c_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026617c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026617c_fourth, field_00) == 0x0, "R5Obj_0026617c_fourth field_00");
#endif

typedef struct R5Obj_0026617c_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_0026617c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026617c_value, field_14) == 0x14, "R5Obj_0026617c_value field_14");
#endif

typedef struct R5Obj_0026623c_other {
    s32 field_00;
} R5Obj_0026623c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026623c_other, field_00) == 0x0, "R5Obj_0026623c_other field_00");
#endif

typedef struct R5Obj_0026623c_self {
    s32 field_00;
} R5Obj_0026623c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026623c_self, field_00) == 0x0, "R5Obj_0026623c_self field_00");
#endif

typedef struct R5Obj_002662a0_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002662a0_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002662a0_other, field_00) == 0x0, "R5Obj_002662a0_other field_00");
#endif

typedef struct R5Obj_00266308_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00266308_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00266308_fourth, field_00) == 0x0, "R5Obj_00266308_fourth field_00");
#endif

typedef struct R5Obj_0026640c_extra {
    u8 pad_04[0x4];
    void * field_04;
} R5Obj_0026640c_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026640c_extra, field_04) == 0x4, "R5Obj_0026640c_extra field_04");
#endif

typedef struct R5Obj_00266d7c_self {
    s32 field_00;
    u8 pad_14[0x10];
    s32 field_14;
    s32 field_18;
} R5Obj_00266d7c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00266d7c_self, field_00) == 0x0, "R5Obj_00266d7c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00266d7c_self, field_14) == 0x14, "R5Obj_00266d7c_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00266d7c_self, field_18) == 0x18, "R5Obj_00266d7c_self field_18");
#endif

typedef struct R5Obj_00266dd0_other {
    s32 field_00;
} R5Obj_00266dd0_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00266dd0_other, field_00) == 0x0, "R5Obj_00266dd0_other field_00");
#endif

typedef struct R5Obj_00266fbc_value {
    u8 pad_20[0x20];
    u32 field_20;
} R5Obj_00266fbc_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00266fbc_value, field_20) == 0x20, "R5Obj_00266fbc_value field_20");
#endif

typedef struct R5Obj_002672bc_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002672bc_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002672bc_fourth, field_00) == 0x0, "R5Obj_002672bc_fourth field_00");
#endif

typedef struct R5Obj_00267418_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_1c[0x18];
    u32 field_1c;
} R5Obj_00267418_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00267418_self, field_00) == 0x0, "R5Obj_00267418_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00267418_self, field_1c) == 0x1c, "R5Obj_00267418_self field_1c");
#endif

typedef struct R5Obj_002674a0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_1c[0x18];
    u32 field_1c;
} R5Obj_002674a0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002674a0_self, field_00) == 0x0, "R5Obj_002674a0_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002674a0_self, field_1c) == 0x1c, "R5Obj_002674a0_self field_1c");
#endif

typedef struct R5Obj_00267518_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_1c[0x18];
    u32 field_1c;
} R5Obj_00267518_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00267518_self, field_00) == 0x0, "R5Obj_00267518_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00267518_self, field_1c) == 0x1c, "R5Obj_00267518_self field_1c");
#endif

typedef struct R5Obj_00267590_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
    u8 pad_20[0x8];
    u32 field_20;
} R5Obj_00267590_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00267590_self, field_00) == 0x0, "R5Obj_00267590_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00267590_self, field_14) == 0x14, "R5Obj_00267590_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00267590_self, field_20) == 0x20, "R5Obj_00267590_self field_20");
#endif

typedef struct R5Obj_00267748_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
    u8 pad_20[0x8];
    u32 field_20;
} R5Obj_00267748_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00267748_self, field_00) == 0x0, "R5Obj_00267748_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00267748_self, field_14) == 0x14, "R5Obj_00267748_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00267748_self, field_20) == 0x20, "R5Obj_00267748_self field_20");
#endif

typedef struct R5Obj_00267798_value {
    u8 pad_14[0x14];
    u32 field_14;
    u8 pad_1c[0x4];
    s32 field_1c;
    u32 field_20;
} R5Obj_00267798_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00267798_value, field_14) == 0x14, "R5Obj_00267798_value field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00267798_value, field_1c) == 0x1c, "R5Obj_00267798_value field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00267798_value, field_20) == 0x20, "R5Obj_00267798_value field_20");
#endif

typedef struct R5Obj_00267880_value {
    u8 pad_1c[0x1c];
    s32 field_1c;
} R5Obj_00267880_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00267880_value, field_1c) == 0x1c, "R5Obj_00267880_value field_1c");
#endif

typedef struct R5Obj_00267920_value {
    u8 pad_1c[0x1c];
    s32 field_1c;
    union {
        u32 m_u32;
        s32 m_s32;
    } field_20;
} R5Obj_00267920_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00267920_value, field_1c) == 0x1c, "R5Obj_00267920_value field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00267920_value, field_20) == 0x20, "R5Obj_00267920_value field_20");
#endif

typedef struct R5Obj_002679ec_self {
    s32 field_00;
} R5Obj_002679ec_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002679ec_self, field_00) == 0x0, "R5Obj_002679ec_self field_00");
#endif

typedef struct R5Obj_00267b28_self {
    s32 field_00;
} R5Obj_00267b28_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00267b28_self, field_00) == 0x0, "R5Obj_00267b28_self field_00");
#endif

typedef struct R5Obj_00267be8_self {
    s32 field_00;
} R5Obj_00267be8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00267be8_self, field_00) == 0x0, "R5Obj_00267be8_self field_00");
#endif

typedef struct R5Obj_00267fbc_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00267fbc_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00267fbc_value, field_14) == 0x14, "R5Obj_00267fbc_value field_14");
#endif

typedef struct R5Obj_00268004_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00268004_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00268004_value, field_14) == 0x14, "R5Obj_00268004_value field_14");
#endif

typedef struct R5Obj_00268028_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00268028_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00268028_value, field_14) == 0x14, "R5Obj_00268028_value field_14");
#endif

typedef struct R5Obj_00268050_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00268050_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00268050_value, field_14) == 0x14, "R5Obj_00268050_value field_14");
#endif

typedef struct R5Obj_00268078_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00268078_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00268078_value, field_14) == 0x14, "R5Obj_00268078_value field_14");
#endif

typedef struct R5Obj_0026809c_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_0026809c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026809c_value, field_14) == 0x14, "R5Obj_0026809c_value field_14");
#endif

typedef struct R5Obj_002680c0_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_002680c0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002680c0_value, field_14) == 0x14, "R5Obj_002680c0_value field_14");
#endif

typedef struct R5Obj_002680e8_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_002680e8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002680e8_value, field_14) == 0x14, "R5Obj_002680e8_value field_14");
#endif

typedef struct R5Obj_00268110_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00268110_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00268110_value, field_14) == 0x14, "R5Obj_00268110_value field_14");
#endif

typedef struct R5Obj_00268134_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00268134_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00268134_value, field_14) == 0x14, "R5Obj_00268134_value field_14");
#endif

typedef struct R5Obj_00268158_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00268158_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00268158_value, field_14) == 0x14, "R5Obj_00268158_value field_14");
#endif

typedef struct R5Obj_00268180_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00268180_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00268180_value, field_14) == 0x14, "R5Obj_00268180_value field_14");
#endif

typedef struct R5Obj_00268188_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00268188_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00268188_value, field_14) == 0x14, "R5Obj_00268188_value field_14");
#endif

typedef struct R5Obj_002681b0_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_002681b0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002681b0_value, field_14) == 0x14, "R5Obj_002681b0_value field_14");
#endif

typedef struct R5Obj_002681d8_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_002681d8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002681d8_value, field_14) == 0x14, "R5Obj_002681d8_value field_14");
#endif

typedef struct R5Obj_00268200_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00268200_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00268200_value, field_14) == 0x14, "R5Obj_00268200_value field_14");
#endif

typedef struct R5Obj_00268228_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00268228_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00268228_value, field_14) == 0x14, "R5Obj_00268228_value field_14");
#endif

typedef struct R5Obj_00268238_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00268238_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00268238_value, field_14) == 0x14, "R5Obj_00268238_value field_14");
#endif

typedef struct R5Obj_00268248_value {
    u8 pad_14[0x14];
    u32 field_14;
} R5Obj_00268248_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00268248_value, field_14) == 0x14, "R5Obj_00268248_value field_14");
#endif

typedef struct R5Obj_00268490_other {
    s32 field_00;
} R5Obj_00268490_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00268490_other, field_00) == 0x0, "R5Obj_00268490_other field_00");
#endif

typedef struct R5Obj_00268528_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00268528_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00268528_value, field_14) == 0x14, "R5Obj_00268528_value field_14");
#endif

typedef struct R5Obj_002686b0_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002686b0_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002686b0_fourth, field_00) == 0x0, "R5Obj_002686b0_fourth field_00");
#endif

typedef struct R5Obj_002686b0_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002686b0_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002686b0_other, field_00) == 0x0, "R5Obj_002686b0_other field_00");
#endif

typedef struct R5Obj_002687d0_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002687d0_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002687d0_fourth, field_00) == 0x0, "R5Obj_002687d0_fourth field_00");
#endif

typedef struct R5Obj_002687d0_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002687d0_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002687d0_other, field_00) == 0x0, "R5Obj_002687d0_other field_00");
#endif

typedef struct R5Obj_002688f0_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002688f0_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002688f0_fourth, field_00) == 0x0, "R5Obj_002688f0_fourth field_00");
#endif

typedef struct R5Obj_002688f0_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_002688f0_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_002688f0_other, field_00) == 0x0, "R5Obj_002688f0_other field_00");
#endif

typedef struct R5Obj_00268a10_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00268a10_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00268a10_fourth, field_00) == 0x0, "R5Obj_00268a10_fourth field_00");
#endif

typedef struct R5Obj_00268a10_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00268a10_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00268a10_other, field_00) == 0x0, "R5Obj_00268a10_other field_00");
#endif

typedef struct R5Obj_00268c50_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00268c50_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00268c50_fourth, field_00) == 0x0, "R5Obj_00268c50_fourth field_00");
#endif

typedef struct R5Obj_00268c50_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00268c50_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00268c50_other, field_00) == 0x0, "R5Obj_00268c50_other field_00");
#endif

typedef struct R5Obj_0026924c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026924c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026924c_self, field_00) == 0x0, "R5Obj_0026924c_self field_00");
#endif

typedef struct R5Obj_00269290_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00269290_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00269290_self, field_00) == 0x0, "R5Obj_00269290_self field_00");
#endif

typedef struct R5Obj_00269420_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
} R5Obj_00269420_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00269420_self, field_00) == 0x0, "R5Obj_00269420_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00269420_self, field_14) == 0x14, "R5Obj_00269420_self field_14");
#endif

typedef struct R5Obj_00269494_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
} R5Obj_00269494_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00269494_self, field_00) == 0x0, "R5Obj_00269494_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00269494_self, field_14) == 0x14, "R5Obj_00269494_self field_14");
#endif

typedef struct R5Obj_00269508_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
} R5Obj_00269508_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00269508_self, field_00) == 0x0, "R5Obj_00269508_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00269508_self, field_14) == 0x14, "R5Obj_00269508_self field_14");
#endif

typedef struct R5Obj_0026958c_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026958c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026958c_fourth, field_00) == 0x0, "R5Obj_0026958c_fourth field_00");
#endif

typedef struct R5Obj_00269698_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00269698_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00269698_fourth, field_00) == 0x0, "R5Obj_00269698_fourth field_00");
#endif

typedef struct R5Obj_00269698_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00269698_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00269698_value, field_14) == 0x14, "R5Obj_00269698_value field_14");
#endif

typedef struct R5Obj_00269848_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00269848_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00269848_fourth, field_00) == 0x0, "R5Obj_00269848_fourth field_00");
#endif

typedef struct R5Obj_00269848_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00269848_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00269848_value, field_14) == 0x14, "R5Obj_00269848_value field_14");
#endif

typedef struct R5Obj_0026994c_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026994c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026994c_fourth, field_00) == 0x0, "R5Obj_0026994c_fourth field_00");
#endif

typedef struct R5Obj_0026994c_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_0026994c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026994c_value, field_14) == 0x14, "R5Obj_0026994c_value field_14");
#endif

typedef struct R5Obj_00269a50_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00269a50_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00269a50_fourth, field_00) == 0x0, "R5Obj_00269a50_fourth field_00");
#endif

typedef struct R5Obj_00269a50_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00269a50_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00269a50_value, field_14) == 0x14, "R5Obj_00269a50_value field_14");
#endif

typedef struct R5Obj_00269b54_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00269b54_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00269b54_fourth, field_00) == 0x0, "R5Obj_00269b54_fourth field_00");
#endif

typedef struct R5Obj_00269b54_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00269b54_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00269b54_value, field_14) == 0x14, "R5Obj_00269b54_value field_14");
#endif

typedef struct R5Obj_00269c5c_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00269c5c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00269c5c_fourth, field_00) == 0x0, "R5Obj_00269c5c_fourth field_00");
#endif

typedef struct R5Obj_00269c5c_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00269c5c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00269c5c_value, field_14) == 0x14, "R5Obj_00269c5c_value field_14");
#endif

typedef struct R5Obj_00269d60_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00269d60_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00269d60_fourth, field_00) == 0x0, "R5Obj_00269d60_fourth field_00");
#endif

typedef struct R5Obj_00269d60_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_00269d60_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00269d60_value, field_14) == 0x14, "R5Obj_00269d60_value field_14");
#endif

typedef struct R5Obj_00269e64_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00269e64_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00269e64_fourth, field_00) == 0x0, "R5Obj_00269e64_fourth field_00");
#endif

typedef struct R5Obj_00269f48_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00269f48_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00269f48_fourth, field_00) == 0x0, "R5Obj_00269f48_fourth field_00");
#endif

typedef struct R5Obj_00269f48_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_00269f48_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_00269f48_other, field_00) == 0x0, "R5Obj_00269f48_other field_00");
#endif

typedef struct R5Obj_0026a3d0_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026a3d0_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026a3d0_fourth, field_00) == 0x0, "R5Obj_0026a3d0_fourth field_00");
#endif

typedef struct R5Obj_0026a3d0_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026a3d0_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026a3d0_other, field_00) == 0x0, "R5Obj_0026a3d0_other field_00");
#endif

typedef struct R5Obj_0026a5b0_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026a5b0_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026a5b0_fourth, field_00) == 0x0, "R5Obj_0026a5b0_fourth field_00");
#endif

typedef struct R5Obj_0026a5b0_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026a5b0_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026a5b0_other, field_00) == 0x0, "R5Obj_0026a5b0_other field_00");
#endif

typedef struct R5Obj_0026a7b8_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026a7b8_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026a7b8_fourth, field_00) == 0x0, "R5Obj_0026a7b8_fourth field_00");
#endif

typedef struct R5Obj_0026a7b8_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026a7b8_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026a7b8_other, field_00) == 0x0, "R5Obj_0026a7b8_other field_00");
#endif

typedef struct R5Obj_0026a974_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026a974_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026a974_other, field_00) == 0x0, "R5Obj_0026a974_other field_00");
#endif

typedef struct R5Obj_0026ab58_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026ab58_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ab58_other, field_00) == 0x0, "R5Obj_0026ab58_other field_00");
#endif

typedef struct R5Obj_0026ad00_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u32 m_u32;
        void * m_ptr;
    } field_04;
} R5Obj_0026ad00_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ad00_fourth, field_00) == 0x0, "R5Obj_0026ad00_fourth field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ad00_fourth, field_04) == 0x4, "R5Obj_0026ad00_fourth field_04");
#endif

typedef struct R5Obj_0026ad00_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026ad00_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ad00_other, field_00) == 0x0, "R5Obj_0026ad00_other field_00");
#endif

typedef struct R5Obj_0026ae88_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    union {
        u32 m_u32;
        void * m_ptr;
    } field_04;
} R5Obj_0026ae88_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ae88_fourth, field_00) == 0x0, "R5Obj_0026ae88_fourth field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ae88_fourth, field_04) == 0x4, "R5Obj_0026ae88_fourth field_04");
#endif

typedef struct R5Obj_0026ae88_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026ae88_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ae88_other, field_00) == 0x0, "R5Obj_0026ae88_other field_00");
#endif

typedef struct R5Obj_0026b4d8_self {
    s32 field_00;
} R5Obj_0026b4d8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026b4d8_self, field_00) == 0x0, "R5Obj_0026b4d8_self field_00");
#endif

typedef struct R5Obj_0026b4d8_third {
    s32 field_00;
} R5Obj_0026b4d8_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026b4d8_third, field_00) == 0x0, "R5Obj_0026b4d8_third field_00");
#endif

typedef struct R5Obj_0026b704_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026b704_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026b704_fourth, field_00) == 0x0, "R5Obj_0026b704_fourth field_00");
#endif

typedef struct R5Obj_0026bc50_extra {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_0026bc50_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026bc50_extra, field_14) == 0x14, "R5Obj_0026bc50_extra field_14");
#endif

typedef struct R5Obj_0026bd00_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026bd00_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026bd00_third, field_00) == 0x0, "R5Obj_0026bd00_third field_00");
#endif

typedef struct R5Obj_0026bd00_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_0026bd00_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026bd00_value, field_14) == 0x14, "R5Obj_0026bd00_value field_14");
#endif

typedef struct R5Obj_0026c04c_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026c04c_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026c04c_other, field_00) == 0x0, "R5Obj_0026c04c_other field_00");
#endif

typedef struct R5Obj_0026c0f0_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026c0f0_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026c0f0_third, field_00) == 0x0, "R5Obj_0026c0f0_third field_00");
#endif

typedef struct R5Obj_0026c3b8_other {
    s32 field_00;
} R5Obj_0026c3b8_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026c3b8_other, field_00) == 0x0, "R5Obj_0026c3b8_other field_00");
#endif

typedef struct R5Obj_0026c424_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_0026c424_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026c424_value, field_14) == 0x14, "R5Obj_0026c424_value field_14");
#endif

typedef struct R5Obj_0026c43c_value {
    u8 pad_14[0x14];
    void * field_14;
} R5Obj_0026c43c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026c43c_value, field_14) == 0x14, "R5Obj_0026c43c_value field_14");
#endif

typedef struct R5Obj_0026c940_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_18[0x14];
    u32 field_18;
} R5Obj_0026c940_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026c940_self, field_00) == 0x0, "R5Obj_0026c940_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026c940_self, field_18) == 0x18, "R5Obj_0026c940_self field_18");
#endif

typedef struct R5Obj_0026c9cc_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_18[0x14];
    u32 field_18;
} R5Obj_0026c9cc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026c9cc_self, field_00) == 0x0, "R5Obj_0026c9cc_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026c9cc_self, field_18) == 0x18, "R5Obj_0026c9cc_self field_18");
#endif

typedef struct R5Obj_0026ca48_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_18[0x14];
    u32 field_18;
} R5Obj_0026ca48_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ca48_self, field_00) == 0x0, "R5Obj_0026ca48_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ca48_self, field_18) == 0x18, "R5Obj_0026ca48_self field_18");
#endif

typedef struct R5Obj_0026cac4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_18[0x14];
    u32 field_18;
} R5Obj_0026cac4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026cac4_self, field_00) == 0x0, "R5Obj_0026cac4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026cac4_self, field_18) == 0x18, "R5Obj_0026cac4_self field_18");
#endif

typedef struct R5Obj_0026cb1c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_18[0x14];
    u32 field_18;
} R5Obj_0026cb1c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026cb1c_self, field_00) == 0x0, "R5Obj_0026cb1c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026cb1c_self, field_18) == 0x18, "R5Obj_0026cb1c_self field_18");
#endif

typedef struct R5Obj_0026cb7c_value {
    u8 pad_14[0x14];
    void * field_14;
} R5Obj_0026cb7c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026cb7c_value, field_14) == 0x14, "R5Obj_0026cb7c_value field_14");
#endif

typedef struct R5Obj_0026cd40_value {
    u8 pad_1c[0x1c];
    union {
        s32 m_s32;
        void * m_ptr;
    } field_1c;
    void * field_20;
} R5Obj_0026cd40_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026cd40_value, field_1c) == 0x1c, "R5Obj_0026cd40_value field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026cd40_value, field_20) == 0x20, "R5Obj_0026cd40_value field_20");
#endif

typedef struct R5Obj_0026cdb0_other {
    s32 field_00;
} R5Obj_0026cdb0_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026cdb0_other, field_00) == 0x0, "R5Obj_0026cdb0_other field_00");
#endif

typedef struct R5Obj_0026cfd4_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026cfd4_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026cfd4_fourth, field_00) == 0x0, "R5Obj_0026cfd4_fourth field_00");
#endif

typedef struct R5Obj_0026d064_value {
    u8 pad_14[0x14];
    s32 field_14;
} R5Obj_0026d064_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026d064_value, field_14) == 0x14, "R5Obj_0026d064_value field_14");
#endif

typedef struct R5Obj_0026d07c_self {
    s32 field_00;
} R5Obj_0026d07c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026d07c_self, field_00) == 0x0, "R5Obj_0026d07c_self field_00");
#endif

typedef struct R5Obj_0026d11c_value {
    u8 pad_14[0x14];
    void * field_14;
    s32 field_18;
    s32 field_1c;
} R5Obj_0026d11c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026d11c_value, field_14) == 0x14, "R5Obj_0026d11c_value field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026d11c_value, field_18) == 0x18, "R5Obj_0026d11c_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026d11c_value, field_1c) == 0x1c, "R5Obj_0026d11c_value field_1c");
#endif

typedef struct R5Obj_0026d214_value {
    u8 pad_14[0x14];
    void * field_14;
    u32 field_18;
    u32 field_1c;
} R5Obj_0026d214_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026d214_value, field_14) == 0x14, "R5Obj_0026d214_value field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026d214_value, field_18) == 0x18, "R5Obj_0026d214_value field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026d214_value, field_1c) == 0x1c, "R5Obj_0026d214_value field_1c");
#endif

typedef struct R5Obj_0026d370_flags {
    u8 pad_04[0x4];
    void * field_04;
    void * field_08;
} R5Obj_0026d370_flags;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026d370_flags, field_04) == 0x4, "R5Obj_0026d370_flags field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026d370_flags, field_08) == 0x8, "R5Obj_0026d370_flags field_08");
#endif

typedef struct R5Obj_0026d61c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_18[0x14];
    u32 field_18;
    u32 field_1c;
    u32 field_20;
} R5Obj_0026d61c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026d61c_self, field_00) == 0x0, "R5Obj_0026d61c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026d61c_self, field_18) == 0x18, "R5Obj_0026d61c_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026d61c_self, field_1c) == 0x1c, "R5Obj_0026d61c_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026d61c_self, field_20) == 0x20, "R5Obj_0026d61c_self field_20");
#endif

typedef struct R5Obj_0026d6a4_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_18[0x14];
    u32 field_18;
    u32 field_1c;
    u32 field_20;
} R5Obj_0026d6a4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026d6a4_self, field_00) == 0x0, "R5Obj_0026d6a4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026d6a4_self, field_18) == 0x18, "R5Obj_0026d6a4_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026d6a4_self, field_1c) == 0x1c, "R5Obj_0026d6a4_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026d6a4_self, field_20) == 0x20, "R5Obj_0026d6a4_self field_20");
#endif

typedef struct R5Obj_0026d71c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_18[0x14];
    u32 field_18;
    u32 field_1c;
    u32 field_20;
} R5Obj_0026d71c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026d71c_self, field_00) == 0x0, "R5Obj_0026d71c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026d71c_self, field_18) == 0x18, "R5Obj_0026d71c_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026d71c_self, field_1c) == 0x1c, "R5Obj_0026d71c_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026d71c_self, field_20) == 0x20, "R5Obj_0026d71c_self field_20");
#endif

typedef struct R5Obj_0026d794_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_18[0x14];
    u32 field_18;
    u32 field_1c;
    u32 field_20;
} R5Obj_0026d794_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026d794_self, field_00) == 0x0, "R5Obj_0026d794_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026d794_self, field_18) == 0x18, "R5Obj_0026d794_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026d794_self, field_1c) == 0x1c, "R5Obj_0026d794_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026d794_self, field_20) == 0x20, "R5Obj_0026d794_self field_20");
#endif

typedef struct R5Obj_0026d7ec_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_18[0x14];
    u32 field_18;
    u32 field_1c;
    u32 field_20;
} R5Obj_0026d7ec_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026d7ec_self, field_00) == 0x0, "R5Obj_0026d7ec_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026d7ec_self, field_18) == 0x18, "R5Obj_0026d7ec_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026d7ec_self, field_1c) == 0x1c, "R5Obj_0026d7ec_self field_1c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026d7ec_self, field_20) == 0x20, "R5Obj_0026d7ec_self field_20");
#endif

typedef struct R5Obj_0026d9f0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
    u32 field_18;
} R5Obj_0026d9f0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026d9f0_self, field_00) == 0x0, "R5Obj_0026d9f0_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026d9f0_self, field_14) == 0x14, "R5Obj_0026d9f0_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026d9f0_self, field_18) == 0x18, "R5Obj_0026d9f0_self field_18");
#endif

typedef struct R5Obj_0026da2c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u32 field_14;
    u32 field_18;
} R5Obj_0026da2c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026da2c_self, field_00) == 0x0, "R5Obj_0026da2c_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026da2c_self, field_14) == 0x14, "R5Obj_0026da2c_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026da2c_self, field_18) == 0x18, "R5Obj_0026da2c_self field_18");
#endif

typedef struct R5Obj_0026da68_self {
    s32 field_00;
    u8 pad_14[0x10];
    s32 field_14;
} R5Obj_0026da68_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026da68_self, field_00) == 0x0, "R5Obj_0026da68_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026da68_self, field_14) == 0x14, "R5Obj_0026da68_self field_14");
#endif

typedef struct R5Obj_0026dab8_self {
    s32 field_00;
    u8 pad_14[0x10];
    s32 field_14;
} R5Obj_0026dab8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026dab8_self, field_00) == 0x0, "R5Obj_0026dab8_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026dab8_self, field_14) == 0x14, "R5Obj_0026dab8_self field_14");
#endif

typedef struct R5Obj_0026db00_self {
    s32 field_00;
} R5Obj_0026db00_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026db00_self, field_00) == 0x0, "R5Obj_0026db00_self field_00");
#endif

typedef struct R5Obj_0026dd64_other {
    s32 field_00;
} R5Obj_0026dd64_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026dd64_other, field_00) == 0x0, "R5Obj_0026dd64_other field_00");
#endif

typedef struct R5Obj_0026df70_flags {
    u8 pad_04[0x4];
    void * field_04;
    void * field_08;
} R5Obj_0026df70_flags;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026df70_flags, field_04) == 0x4, "R5Obj_0026df70_flags field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026df70_flags, field_08) == 0x8, "R5Obj_0026df70_flags field_08");
#endif

typedef struct R5Obj_0026e318_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026e318_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026e318_self, field_00) == 0x0, "R5Obj_0026e318_self field_00");
#endif

typedef struct R5Obj_0026e5d0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026e5d0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026e5d0_self, field_00) == 0x0, "R5Obj_0026e5d0_self field_00");
#endif

typedef struct R5Obj_0026e664_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026e664_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026e664_self, field_00) == 0x0, "R5Obj_0026e664_self field_00");
#endif

typedef struct R5Obj_0026e6b0_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1c;
} R5Obj_0026e6b0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026e6b0_self, field_00) == 0x0, "R5Obj_0026e6b0_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026e6b0_self, field_04) == 0x4, "R5Obj_0026e6b0_self field_04");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026e6b0_self, field_08) == 0x8, "R5Obj_0026e6b0_self field_08");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026e6b0_self, field_0c) == 0xc, "R5Obj_0026e6b0_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026e6b0_self, field_10) == 0x10, "R5Obj_0026e6b0_self field_10");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026e6b0_self, field_14) == 0x14, "R5Obj_0026e6b0_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026e6b0_self, field_18) == 0x18, "R5Obj_0026e6b0_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026e6b0_self, field_1c) == 0x1c, "R5Obj_0026e6b0_self field_1c");
#endif

typedef struct R5Obj_0026e8a0_other {
    u32 field_00;
} R5Obj_0026e8a0_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026e8a0_other, field_00) == 0x0, "R5Obj_0026e8a0_other field_00");
#endif

typedef struct R5Obj_0026e8a0_self {
    s32 field_00;
    u8 pad_18[0x14];
    s32 field_18;
    s32 field_1c;
} R5Obj_0026e8a0_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026e8a0_self, field_00) == 0x0, "R5Obj_0026e8a0_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026e8a0_self, field_18) == 0x18, "R5Obj_0026e8a0_self field_18");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026e8a0_self, field_1c) == 0x1c, "R5Obj_0026e8a0_self field_1c");
#endif

typedef struct R5Obj_0026e8fc_self {
    s32 field_00;
    u8 pad_14[0x10];
    s32 field_14;
    s32 field_18;
} R5Obj_0026e8fc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026e8fc_self, field_00) == 0x0, "R5Obj_0026e8fc_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026e8fc_self, field_14) == 0x14, "R5Obj_0026e8fc_self field_14");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026e8fc_self, field_18) == 0x18, "R5Obj_0026e8fc_self field_18");
#endif

typedef struct R5Obj_0026e9a4_self {
    s32 field_00;
    u8 pad_0c[0x8];
    s32 field_0c;
    s32 field_10;
} R5Obj_0026e9a4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026e9a4_self, field_00) == 0x0, "R5Obj_0026e9a4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026e9a4_self, field_0c) == 0xc, "R5Obj_0026e9a4_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026e9a4_self, field_10) == 0x10, "R5Obj_0026e9a4_self field_10");
#endif

typedef struct R5Obj_0026e9a4_third {
    u32 field_00;
} R5Obj_0026e9a4_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026e9a4_third, field_00) == 0x0, "R5Obj_0026e9a4_third field_00");
#endif

typedef struct R5Obj_0026e9f8_self {
    s32 field_00;
    u8 pad_0c[0x8];
    s32 field_0c;
    s32 field_10;
} R5Obj_0026e9f8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026e9f8_self, field_00) == 0x0, "R5Obj_0026e9f8_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026e9f8_self, field_0c) == 0xc, "R5Obj_0026e9f8_self field_0c");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026e9f8_self, field_10) == 0x10, "R5Obj_0026e9f8_self field_10");
#endif

typedef struct R5Obj_0026eaf4_self {
    s32 field_00;
    u8 pad_0c[0x8];
    s32 field_0c;
} R5Obj_0026eaf4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026eaf4_self, field_00) == 0x0, "R5Obj_0026eaf4_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026eaf4_self, field_0c) == 0xc, "R5Obj_0026eaf4_self field_0c");
#endif

typedef struct R5Obj_0026eb94_value {
    u8 pad_04[0x4];
    s32 field_04;
} R5Obj_0026eb94_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026eb94_value, field_04) == 0x4, "R5Obj_0026eb94_value field_04");
#endif

typedef struct R5Obj_0026ebd8_self {
    s32 field_00;
} R5Obj_0026ebd8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ebd8_self, field_00) == 0x0, "R5Obj_0026ebd8_self field_00");
#endif

typedef struct R5Obj_0026ebd8_third {
    u32 field_00;
} R5Obj_0026ebd8_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ebd8_third, field_00) == 0x0, "R5Obj_0026ebd8_third field_00");
#endif

typedef struct R5Obj_0026ec14_self {
    s32 field_00;
    u8 pad_0c[0x8];
    s32 field_0c;
} R5Obj_0026ec14_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ec14_self, field_00) == 0x0, "R5Obj_0026ec14_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ec14_self, field_0c) == 0xc, "R5Obj_0026ec14_self field_0c");
#endif

typedef struct R5Obj_0026ecf8_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u16 field_14;
} R5Obj_0026ecf8_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ecf8_self, field_00) == 0x0, "R5Obj_0026ecf8_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ecf8_self, field_14) == 0x14, "R5Obj_0026ecf8_self field_14");
#endif

typedef struct R5Obj_0026ed38_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u16 field_14;
} R5Obj_0026ed38_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ed38_self, field_00) == 0x0, "R5Obj_0026ed38_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ed38_self, field_14) == 0x14, "R5Obj_0026ed38_self field_14");
#endif

typedef struct R5Obj_0026ed78_extra {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_0026ed78_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ed78_extra, field_14) == 0x14, "R5Obj_0026ed78_extra field_14");
#endif

typedef struct R5Obj_0026ed78_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u16 field_14;
} R5Obj_0026ed78_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ed78_self, field_00) == 0x0, "R5Obj_0026ed78_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ed78_self, field_14) == 0x14, "R5Obj_0026ed78_self field_14");
#endif

typedef struct R5Obj_0026edbc_extra {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_0026edbc_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026edbc_extra, field_14) == 0x14, "R5Obj_0026edbc_extra field_14");
#endif

typedef struct R5Obj_0026edbc_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
    u8 pad_14[0x10];
    u16 field_14;
} R5Obj_0026edbc_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026edbc_self, field_00) == 0x0, "R5Obj_0026edbc_self field_00");
#endif
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026edbc_self, field_14) == 0x14, "R5Obj_0026edbc_self field_14");
#endif

typedef struct R5Obj_0026ee00_extra {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_0026ee00_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ee00_extra, field_14) == 0x14, "R5Obj_0026ee00_extra field_14");
#endif

typedef struct R5Obj_0026ee00_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_0026ee00_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ee00_value, field_14) == 0x14, "R5Obj_0026ee00_value field_14");
#endif

typedef struct R5Obj_0026eeb8_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_0026eeb8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026eeb8_value, field_14) == 0x14, "R5Obj_0026eeb8_value field_14");
#endif

typedef struct R5Obj_0026eec8_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_0026eec8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026eec8_value, field_14) == 0x14, "R5Obj_0026eec8_value field_14");
#endif

typedef struct R5Obj_0026eee4_self {
    s32 field_00;
} R5Obj_0026eee4_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026eee4_self, field_00) == 0x0, "R5Obj_0026eee4_self field_00");
#endif

typedef struct R5Obj_0026ef34_self {
    s32 field_00;
} R5Obj_0026ef34_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ef34_self, field_00) == 0x0, "R5Obj_0026ef34_self field_00");
#endif

typedef struct R5Obj_0026f0d8_other {
    s32 field_00;
} R5Obj_0026f0d8_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026f0d8_other, field_00) == 0x0, "R5Obj_0026f0d8_other field_00");
#endif

typedef struct R5Obj_0026f208_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026f208_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026f208_fourth, field_00) == 0x0, "R5Obj_0026f208_fourth field_00");
#endif

typedef struct R5Obj_0026f298_other {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026f298_other;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026f298_other, field_00) == 0x0, "R5Obj_0026f298_other field_00");
#endif

typedef struct R5Obj_0026f298_value {
    u8 pad_14[0x14];
    u16 field_14;
} R5Obj_0026f298_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026f298_value, field_14) == 0x14, "R5Obj_0026f298_value field_14");
#endif

typedef struct R5Obj_0026f3ac_third {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026f3ac_third;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026f3ac_third, field_00) == 0x0, "R5Obj_0026f3ac_third field_00");
#endif

typedef struct R5Obj_0026f420_extra {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_0026f420_extra;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026f420_extra, field_14) == 0x14, "R5Obj_0026f420_extra field_14");
#endif

typedef struct R5Obj_0026f55c_self {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026f55c_self;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026f55c_self, field_00) == 0x0, "R5Obj_0026f55c_self field_00");
#endif

typedef struct R5Obj_0026f5a8_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026f5a8_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026f5a8_fourth, field_00) == 0x0, "R5Obj_0026f5a8_fourth field_00");
#endif

typedef struct R5Obj_0026f5a8_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_0026f5a8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026f5a8_value, field_14) == 0x14, "R5Obj_0026f5a8_value field_14");
#endif

typedef struct R5Obj_0026f628_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026f628_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026f628_fourth, field_00) == 0x0, "R5Obj_0026f628_fourth field_00");
#endif

typedef struct R5Obj_0026f628_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_0026f628_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026f628_value, field_14) == 0x14, "R5Obj_0026f628_value field_14");
#endif

typedef struct R5Obj_0026f6a8_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026f6a8_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026f6a8_fourth, field_00) == 0x0, "R5Obj_0026f6a8_fourth field_00");
#endif

typedef struct R5Obj_0026f6a8_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_0026f6a8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026f6a8_value, field_14) == 0x14, "R5Obj_0026f6a8_value field_14");
#endif

typedef struct R5Obj_0026f72c_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026f72c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026f72c_fourth, field_00) == 0x0, "R5Obj_0026f72c_fourth field_00");
#endif

typedef struct R5Obj_0026f72c_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_0026f72c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026f72c_value, field_14) == 0x14, "R5Obj_0026f72c_value field_14");
#endif

typedef struct R5Obj_0026f7ec_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026f7ec_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026f7ec_fourth, field_00) == 0x0, "R5Obj_0026f7ec_fourth field_00");
#endif

typedef struct R5Obj_0026f7ec_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_0026f7ec_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026f7ec_value, field_14) == 0x14, "R5Obj_0026f7ec_value field_14");
#endif

typedef struct R5Obj_0026f8a8_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026f8a8_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026f8a8_fourth, field_00) == 0x0, "R5Obj_0026f8a8_fourth field_00");
#endif

typedef struct R5Obj_0026f8a8_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_0026f8a8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026f8a8_value, field_14) == 0x14, "R5Obj_0026f8a8_value field_14");
#endif

typedef struct R5Obj_0026f944_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026f944_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026f944_fourth, field_00) == 0x0, "R5Obj_0026f944_fourth field_00");
#endif

typedef struct R5Obj_0026f944_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_0026f944_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026f944_value, field_14) == 0x14, "R5Obj_0026f944_value field_14");
#endif

typedef struct R5Obj_0026f9c8_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026f9c8_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026f9c8_fourth, field_00) == 0x0, "R5Obj_0026f9c8_fourth field_00");
#endif

typedef struct R5Obj_0026f9c8_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_0026f9c8_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026f9c8_value, field_14) == 0x14, "R5Obj_0026f9c8_value field_14");
#endif

typedef struct R5Obj_0026fa4c_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026fa4c_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026fa4c_fourth, field_00) == 0x0, "R5Obj_0026fa4c_fourth field_00");
#endif

typedef struct R5Obj_0026fa4c_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_0026fa4c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026fa4c_value, field_14) == 0x14, "R5Obj_0026fa4c_value field_14");
#endif

typedef struct R5Obj_0026facc_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026facc_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026facc_fourth, field_00) == 0x0, "R5Obj_0026facc_fourth field_00");
#endif

typedef struct R5Obj_0026facc_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_0026facc_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026facc_value, field_14) == 0x14, "R5Obj_0026facc_value field_14");
#endif

typedef struct R5Obj_0026fb50_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026fb50_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026fb50_fourth, field_00) == 0x0, "R5Obj_0026fb50_fourth field_00");
#endif

typedef struct R5Obj_0026fb50_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_0026fb50_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026fb50_value, field_14) == 0x14, "R5Obj_0026fb50_value field_14");
#endif

typedef struct R5Obj_0026fbd0_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026fbd0_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026fbd0_fourth, field_00) == 0x0, "R5Obj_0026fbd0_fourth field_00");
#endif

typedef struct R5Obj_0026fbd0_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_0026fbd0_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026fbd0_value, field_14) == 0x14, "R5Obj_0026fbd0_value field_14");
#endif

typedef struct R5Obj_0026fc54_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_0026fc54_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026fc54_value, field_14) == 0x14, "R5Obj_0026fc54_value field_14");
#endif

typedef struct R5Obj_0026fc9c_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_0026fc9c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026fc9c_value, field_14) == 0x14, "R5Obj_0026fc9c_value field_14");
#endif

typedef struct R5Obj_0026fce4_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_0026fce4_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026fce4_value, field_14) == 0x14, "R5Obj_0026fce4_value field_14");
#endif

typedef struct R5Obj_0026fd2c_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_0026fd2c_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026fd2c_value, field_14) == 0x14, "R5Obj_0026fd2c_value field_14");
#endif

typedef struct R5Obj_0026fd84_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_0026fd84_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026fd84_value, field_14) == 0x14, "R5Obj_0026fd84_value field_14");
#endif

typedef struct R5Obj_0026fddc_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_0026fddc_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026fddc_value, field_14) == 0x14, "R5Obj_0026fddc_value field_14");
#endif

typedef struct R5Obj_0026fe30_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_0026fe30_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026fe30_value, field_14) == 0x14, "R5Obj_0026fe30_value field_14");
#endif

typedef struct R5Obj_0026fe84_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026fe84_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026fe84_fourth, field_00) == 0x0, "R5Obj_0026fe84_fourth field_00");
#endif

typedef struct R5Obj_0026fe84_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_0026fe84_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026fe84_value, field_14) == 0x14, "R5Obj_0026fe84_value field_14");
#endif

typedef struct R5Obj_0026ff04_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026ff04_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ff04_fourth, field_00) == 0x0, "R5Obj_0026ff04_fourth field_00");
#endif

typedef struct R5Obj_0026ff04_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_0026ff04_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ff04_value, field_14) == 0x14, "R5Obj_0026ff04_value field_14");
#endif

typedef struct R5Obj_0026ff84_fourth {
    union {
        u32 m_u32;
        void * m_ptr;
    } field_00;
} R5Obj_0026ff84_fourth;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ff84_fourth, field_00) == 0x0, "R5Obj_0026ff84_fourth field_00");
#endif

typedef struct R5Obj_0026ff84_value {
    u8 pad_14[0x14];
    s16 field_14;
} R5Obj_0026ff84_value;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Obj_0026ff84_value, field_14) == 0x14, "R5Obj_0026ff84_value field_14");
#endif

extern u8 r5_sym_0048adc4[];
extern u8 r5_sym_0048addc[];
extern u8 r5_sym_004ac4cc[];
extern u8 r5_sym_004ac5d8[];
extern u8 r5_sym_004ac7c0[];
extern u8 r5_sym_004ac7c4[];
extern u8 r5_sym_004ac7c8[];
extern u8 r5_sym_004f2ed8[];
extern u8 r5_sym_004fb060[];
extern u8 r5_sym_004fb0e0[];
extern u8 r5_sym_004fb210[];
extern u8 r5_sym_004fb218[];
extern u8 r5_sym_004fb220[];
extern u8 r5_sym_004fb228[];
extern u8 r5_sym_004fb230[];
extern u8 r5_sym_004fb238[];
extern u8 r5_sym_004fb240[];
extern u8 r5_sym_004fb248[];
extern u8 r5_sym_004fb250[];
extern u8 r5_sym_004fb258[];
extern u8 r5_sym_004fb260[];
extern u8 r5_sym_004fb268[];
extern u8 r5_sym_004fb290[];
extern u8 r5_sym_004fb298[];
extern u8 r5_sym_004fb2a0[];
extern u8 r5_sym_004fb2a8[];
extern u8 r5_sym_004fb2b0[];
extern u8 r5_sym_004fb2b8[];
extern u8 r5_sym_004fb2c0[];
extern u8 r5_sym_004fb2c8[];
extern u8 r5_sym_004fb2d0[];
extern u8 r5_sym_004fb2d8[];
extern u8 r5_sym_004fb2e0[];
extern u8 r5_sym_004fb2e8[];
extern u8 r5_sym_004fb2f0[];
extern u8 r5_sym_004fb30c[];
extern u8 r5_sym_004fb328[];
extern u8 r5_sym_004fb33c[];
extern u8 r5_sym_004fb348[];
extern u8 r5_sym_004fb368[];
extern u8 r5_sym_004fb384[];
extern u8 r5_sym_004fb3a0[];
extern u8 r5_sym_004fb3c4[];
extern u8 r5_sym_00570fd0[];
extern u8 r5_sym_00570fdc[];
extern u8 r5_sym_00266cb4[];
extern u8 r5_sym_00261610[];
extern u8 r5_sym_0026219c[];
extern u8 r5_sym_00262290[];
extern u8 r5_sym_0026396c[];
extern u8 r5_sym_00263c08[];
extern u8 r5_sym_00264008[];
extern u8 r5_sym_002641ac[];
extern u8 r5_sym_002642a0[];
extern u8 r5_sym_0026450c[];
extern u8 r5_sym_00264888[];
extern u8 r5_sym_0026497c[];
extern u8 r5_sym_00264cc8[];
extern u8 r5_sym_00264ce8[];
extern u8 r5_sym_00264d0c[];
extern u8 r5_sym_00265330[];
extern u8 r5_sym_00265560[];
extern u8 r5_sym_00265584[];
extern u8 r5_sym_00266b5c[];
extern u8 r5_sym_00266cd8[];
extern u8 r5_sym_00267154[];
extern u8 r5_sym_0026c1cc[];
extern u8 r5_sym_0026c1f0[];
extern u8 r5_sym_0026c934[];
extern u8 r5_sym_0026cc58[];
extern u8 r5_sym_0026cc7c[];
extern u8 r5_sym_0026d9a0[];
extern u8 r5_sym_0026d9c0[];
extern u8 r5_sym_0026d9e4[];
extern u8 r5_sym_0026e4a8[];
extern u8 r5_sym_0026ecc8[];
extern u8 r5_sym_0026ecec[];
extern u8 r5_sym_002702ec[];
extern u8 r5_dataptr_004b2b88[];
extern u8 r5_dataptr_004b3328[];
extern u8 r5_dataptr_004c9618[];
extern u8 r5_dataptr_004c9748[];
extern u8 r5_dataptr_004c9860[];
extern u8 r5_dataptr_004c9ee0[];
extern u8 r5_dataptr_004cdfb0[];
extern u8 r5_dataptr_004ce338[];
extern u8 r5_dataptr_004ce908[];
extern u8 r5_dataptr_004ce930[];
extern u8 r5_dataptr_004ce958[];
extern u8 r5_dataptr_004ce9a8[];
extern u8 r5_dataptr_004ce9f8[];
extern u8 r5_dataptr_004cea48[];
extern u8 r5_dataptr_004cebd8[];
extern u8 r5_dataptr_004ced18[];
extern u8 r5_dataptr_004cedb8[];
extern u8 r5_dataptr_004cede0[];
extern u8 r5_dataptr_004cee08[];
extern u8 r5_dataptr_004cee30[];
extern u8 r5_dataptr_004cee58[];
extern u8 r5_dataptr_004cee80[];
extern u8 r5_dataptr_004ceea8[];
extern u8 r5_dataptr_004ceed0[];
extern u8 r5_dataptr_004ceef8[];
extern u8 r5_dataptr_004cf010[];
extern u8 r5_dataptr_004cf638[];
extern u8 r5_dataptr_004cf990[];
extern u8 r5_sym_00000000[];
extern u8 r5_str_004ac774[];
extern u8 r5_str_004ac3b8[];
extern u8 r5_str_004ac44c[];
extern u8 r5_str_004ac504[];
extern u8 r5_str_004ac6b8[];
extern u8 r5_str_004ac98c[];
extern u8 r5_str_004aca60[];
extern u8 r5_str_004acb5c[];
extern u8 r5_str_004acba8[];
extern u8 r5_str_004acbdc[];
extern u8 r5_str_004aca14[];
extern u8 r5_str_004ac928[];
extern u8 r5_str_004ac8fc[];
extern u8 r5_str_004ac9f4[];
extern u8 r5_str_004aca94[];
extern u8 r5_str_004ac584[];
extern u8 r5_str_004ac754[];
extern u8 r5_str_004ac4c4[];
extern u8 r5_str_004ac41c[];
extern u8 r5_str_004ac794[];
extern u8 r5_str_004ac740[];
extern u8 r5_str_004ac7a8[];
extern u8 r5_str_004acbb0[];
extern u8 r5_str_004ac994[];
extern u8 r5_str_004ac8ec[];
extern u8 r5_str_004aca68[];
extern u8 r5_str_004ac50c[];
extern u8 r5_str_004ac454[];
extern u8 r5_str_004ac3c0[];

void r5_vtable_init_00260f50(u8 *self, u32 extra2, u32 extra3);
void r5_vtable_init_00260fc4(u8 *self, u32 extra2);
u32 r5_fn_00260ff0(u32 value);
void r5_vtable_init_00261034(u8 *self);
void r5_vtable_init_00261074(u8 *self);
void r5_vtable_init_002610b4(u8 *self, u32 extra2, u32 extra3);
void r5_vtable_init_00261128(u8 *self, u32 extra2);
u32 r5_fn_00261154(u32 value);
void r5_vtable_init_00261198(u8 *self);
void r5_vtable_init_002611d8(u8 *self);
void r5_vtable_init_00261218(u8 *self, u32 extra2, u32 extra3);
u32 r5_fn_002612b0(u32 value);
void r5_vtable_init_00261314(u8 *self, u32 extra2, u32 extra3);
void r5_vtable_init_0026138c(u8 *self, u32 extra, u8 *count);
u32 r5_fn_002613f0(u32 value, u32 extra);
void r5_vtable_init_00261444(u8 *self);
void r5_vtable_init_00261494(u8 *self);
void r5_vtable_init_002614e4(u8 *self, u32 extra2, u32 extra3);
u8 * r5_fn_00261584(void);
void r5_vtable_init_0026161c(u8 *self, u32 extra2, u32 extra3);
void r5_vtable_init_00261658(float value, u8 *other);
u32 r5_fn_00261680(float value);
void r5_vtable_init_002616e4(u8 *self, u32 extra2, u32 extra3);
void r5_vtable_init_0026176c(u8 *self, u32 extra, u8 *count, u8 *flags);
u32 r5_fn_002617e0(u32 value, u32 extra, u32 count);
void r5_vtable_init_00261844(u8 *self);
void r5_vtable_init_00261894(u8 *self);
void r5_vtable_init_002618e4(u8 *self, u32 extra2, u32 extra3);
u32 r5_fn_0026198c(u32 value);
void r5_vtable_init_002619f0(u8 *self, u32 extra2, u32 extra3);
u32 r5_fn_00261a54(u32 value);
void r5_vtable_init_00261ab8(u8 *self, u32 extra2, u32 extra3);
u32 r5_fn_00261b1c(u32 value);
void r5_vtable_init_00261b80(u8 *self, u32 extra2, u32 extra3);
u32 r5_fn_00261be4(u32 value);
void r5_vtable_init_00261c48(u8 *self, u32 extra2, u32 extra3);
u32 r5_fn_00261cac(u32 value);
void r5_vtable_init_00261d10(u8 *self, u32 extra2, u32 extra3);
u32 r5_fn_00261d74(u32 value);
void r5_vtable_init_00261dd8(u8 *self, u32 extra2, u32 extra3);
u32 r5_fn_00261e3c(u32 value);
void r5_vtable_init_00261ea0(u8 *self, u32 extra2, u32 extra3);
void r5_vtable_init_00261ee0(u8 *self, u32 extra2);
u32 r5_fn_00261f0c(u32 value);
void r5_vtable_init_00261f50(u8 *self);
void r5_vtable_init_00261f90(u8 *self);
void r5_vtable_init_00261fd0(u8 *self, u32 extra2, u32 extra3);
u32 r5_fn_00262060(void);
void r5_vtable_init_002620b4(u8 *self, u32 extra2, u32 extra3);
u8 * r5_fn_00262110(void);
void r5_vtable_init_002621a8(u8 *self, u32 extra2, u32 extra3);
u8 * r5_fn_00262204(void);
void r5_vtable_init_0026229c(u8 *self, u32 extra2, u32 extra3);
u32 r5_fn_00262300(u32 value);
void r5_vtable_init_00262364(u8 *self, u32 extra2, u32 extra3);
u32 r5_fn_002623c0(void);
void r5_vtable_init_00262414(u8 *self, u32 extra2, u32 extra3);
u32 r5_fn_00262478(u32 value);
void r5_vtable_init_002624dc(u8 *self, u32 extra2, u32 extra3);
void r5_vtable_init_0026251c(u8 *self, u32 extra2);
u32 r5_fn_00262548(u32 value);
void r5_vtable_init_0026258c(u8 *self);
void r5_vtable_init_00262604(u8 *self);
void r5_vtable_init_0026267c(u8 *self, u32 extra2, u32 extra3);
u32 r5_fn_00262750(u32 value);
void r5_vtable_init_002627b4(u8 *self, u32 extra2, u32 extra3);
u32 r5_fn_00262810(void);
void r5_vtable_init_00262864(u8 *self, u32 extra2, u32 extra3);
u32 r5_fn_002628c8(u32 value);
void r5_vtable_init_0026292c(u8 *self, u32 extra2, u32 extra3);
void r5_vtable_init_0026296c(u8 *self, u32 extra2);
u32 r5_fn_00262998(u32 value);
void r5_vtable_init_002629dc(u8 *self);
void r5_vtable_init_00262a1c(u8 *self);
void r5_vtable_init_00262a5c(u8 *self, u32 extra2, u32 extra3);
void r5_vtable_init_00262ad0(u8 *self, u32 extra2);
u32 r5_fn_00262afc(u32 value);
void r5_vtable_init_00262b40(u8 *self);
void r5_vtable_init_00262b80(u8 *self);
void r5_vtable_init_00262bc0(u8 *self, u32 extra2, u32 extra3);
void r5_vtable_init_00262c34(u8 *self, u32 extra2);
u32 r5_fn_00262c60(u32 value);
void r5_vtable_init_00262ca4(u8 *self);
void r5_vtable_init_00262ce4(u8 *self);
void r5_vtable_init_00262d24(u8 *self, u32 extra2, u32 extra3);
void r5_vtable_init_00262d6c(u8 *self, u32 extra2);
void r5_vtable_init_00262db8(u8 *self, u32 extra2);
u32 r5_fn_00262e04(u32 value);
void r5_vtable_init_00262e48(u8 *self);
void r5_vtable_init_00262e88(u8 *self);
void r5_vtable_init_00262ec8(u8 *self, u32 extra2, u32 extra3);
void r5_vtable_init_00262f3c(u8 *self, u32 extra2);
u32 r5_fn_00262f68(u32 value);
void r5_vtable_init_00262fac(u8 *self);
void r5_vtable_init_00262fec(u8 *self);
void r5_vtable_init_0026302c(u8 *self, u32 extra2, u32 extra3);
void r5_vtable_init_00263074(u8 *self, u32 extra2);
void r5_vtable_init_002630c0(u8 *self, u32 extra2);
u32 r5_fn_0026310c(u32 value);
void r5_vtable_init_00263150(u8 *self);
void r5_vtable_init_00263190(u8 *self);
void r5_vtable_init_002631d0(u8 *self, u32 extra2, u32 extra3);
void r5_vtable_init_00263244(u8 *self, u32 extra2);
u32 r5_fn_00263270(u32 value);
void r5_vtable_init_002632b4(u8 *self);
void r5_vtable_init_0026332c(u8 *self);
void r5_vtable_init_002633a4(u8 *self, u32 extra2, u32 extra3);
void r5_vtable_init_00263454(u8 *self, u32 extra2);
u32 r5_fn_00263480(u32 value);
void r5_vtable_init_002634c4(u8 *self);
void r5_vtable_init_00263504(u8 *self);
void r5_vtable_init_00263544(u8 *self, u32 extra2, u32 extra3);
void r5_vtable_init_002635b8(u8 *self, u32 extra2);
u32 r5_fn_002635e4(u32 value);
void r5_vtable_init_00263628(u8 *self);
void r5_vtable_init_00263668(u8 *self);
void r5_vtable_init_002636a8(u8 *self, u32 extra2, u32 extra3);
u32 r5_fn_00263740(u32 value);
void r5_vtable_init_002637a4(u8 *self, u32 extra2, u32 extra3);
u32 r5_fn_00263810(u64 value);
void r5_vtable_init_00263884(u8 *self, u32 extra2, u32 extra3);
u8 * r5_fn_002638e0(void);
void r5_vtable_init_00263978(u8 *self, u32 extra2, u32 extra3);
u32 r5_fn_002639e4(u32 value, u8 extra);
void r5_vtable_init_00263a58(u8 *self, u32 extra2, u32 extra3);
u32 r5_fn_00263abc(u32 value);
void r5_vtable_init_00263b20(u8 *self, u32 extra2, u32 extra3);
u8 * r5_fn_00263b7c(void);
void r5_vtable_init_00263c14(u8 *self, u32 extra2, u32 extra3);
void r5_vtable_init_00263c54(u8 *self, u32 extra2);
u32 r5_fn_00263c80(u32 value);
void r5_vtable_init_00263cc4(u8 *self);
void r5_vtable_init_00263d04(u8 *self);
void r5_vtable_init_00263d44(u8 *self, u32 extra2, u32 extra3);
u32 r5_fn_00263de4(u32 value, u32 extra);
void r5_vtable_init_00263e58(u8 *self, u32 extra2, u32 extra3);
u32 r5_fn_00263ebc(u32 value);
void r5_vtable_init_00263f20(u8 *self, u32 extra2, u32 extra3);
u8 * r5_fn_00263f7c(void);
void r5_vtable_init_00264014(u8 *self, u32 extra2, u32 extra3);
u32 r5_fn_00264070(void);
void r5_vtable_init_002640c4(u8 *self, u32 extra2, u32 extra3);
u8 * r5_fn_00264120(void);
void r5_vtable_init_002641b8(u8 *self, u32 extra2, u32 extra3);
u8 * r5_fn_00264214(void);
void r5_vtable_init_002642ac(u8 *self, u32 extra2, u32 extra3);
u32 r5_fn_00264310(u32 value);
void r5_vtable_init_00264374(u8 *self, u32 extra2, u32 extra3);
u32 r5_fn_002643d0(void);
void r5_vtable_init_00264424(u8 *self, u32 extra2, u32 extra3);
u8 * r5_fn_00264480(void);
void r5_vtable_init_00264518(u8 *self, u32 extra2, u32 extra3);
u32 r5_fn_0026457c(u32 value);
void r5_vtable_init_002645e0(u8 *self, u32 extra2, u32 extra3);
u32 r5_fn_0026464c(u64 value);
void r5_vtable_init_002646c0(u8 *self, u32 extra2, u32 extra3);
u32 r5_fn_0026472c(u32 extra1, u32 extra2, u32 extra3, u32 extra4);
void r5_vtable_init_002647a0(u8 *self, u32 extra2, u32 extra3);
u8 * r5_fn_002647fc(void);
void r5_vtable_init_00264894(u8 *self, u32 extra2, u32 extra3);
u8 * r5_fn_002648f0(void);
void r5_vtable_init_00264988(u8 *self, u32 extra2, u32 extra3);
u32 r5_fn_002649ec(u32 value);
void r5_vtable_init_00264a50(u8 *self, u32 extra2, u32 extra3);
u32 r5_fn_00264ab4(u32 value);
void r5_vtable_init_00264b18(u8 *self, u32 extra2, u32 extra3);
u32 r5_fn_00264b7c(u32 value);
void r5_vtable_init_00264be0(u8 *self, u32 extra2, u32 extra3);
u8 * r5_fn_00264c3c(void);
void r5_vtable_init_00264d18(u8 *self, u32 extra2);
void r5_fn_00264d78(u8 *self, u8 extra);
void r5_fn_00264da4(s32 value, s32 extra);
void r5_fn_00264df4(void);
void r5_getter_00264e00(u8 *self, u8 *other);
u32 r5_fn_00264e3c(u8 *value, u8 *other);
void r5_fn_00264f54(u8 *value, u8 *extra);
void r5_fn_00264f94(u8 *value, u8 *extra);
void r5_fn_00265084(u8 *value, u32 extra);
void r5_fn_002650e4(u8 *value, u32 extra);
void r5_fn_00265144(u8 *self);
void r5_vtable_init_002651bc(u8 *self);
void r5_fn_0026533c(u32 value, u32 extra, s32 count, u8 *fourth);
void r5_fn_00265420(u32 value, u32 extra, s32 count, u8 *fourth);
void r5_fn_00265520(u32 value);
void r5_fn_00265528(u32 value, u32 extra);
void r5_fn_00265530(u8 *value);
void r5_fn_002655a0(s32 value, s32 extra);
void r5_fn_002655f0(void);
void r5_getter_002655fc(u8 *value);
u32 r5_fn_00265608(u8 *value, u8 *extra);
void r5_fn_00265638(u8 *self);
void r5_fn_00265654(u8 *self, u32 extra2);
void r5_fn_0026569c(u8 *self, u32 extra2);
void r5_fn_002656e4(u8 *self);
void r5_fn_0026572c(u8 *self, u8 *other);
u32 r5_fn_0026574c(u8 *value, s32 extra);
void r5_fn_00265798(u8 *self, u8 *extra);
void r5_getter_002657f0(u8 *value);
void r5_getter_0026581c(u8 *value);
void r5_getter_00265844(u8 *value);
u16 r5_getter_0026586c(u8 *value);
u8 r5_getter_00265898(u8 *value);
void r5_getter_002658c4(u8 *value);
void r5_getter_002658ec(u8 *value);
s32 r5_getter_00265914(u8 *value);
s32 r5_getter_00265940(u8 *value);
void r5_getter_0026596c(u8 *value);
u32 r5_fn_002659a0(u8 *value, u8 *other);
void r5_fn_00265afc(u8 *value, u8 *extra);
void r5_fn_00265b3c(u8 *self, u8 *other);
void r5_fn_00265bfc(u8 *self, u8 *other);
void r5_fn_00265cbc(u8 *value);
void r5_fn_00265d3c(u8 *self);
void r5_fn_00265d68(u8 *self);
u32 r5_vtable_init_00265d84(u8 *value, u32 extra, u8 *third);
void r5_fn_00265e50(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_00265ef4(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_00265f94(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_00266038(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_002660d8(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_0026617c(u8 *value, u8 *other, u32 count, u8 *fourth);
u8 * r5_fn_0026623c(u8 *self, u8 *other);
void r5_fn_002662a0(s32 value, u8 *other);
void r5_fn_00266308(u32 value, u32 extra, s32 count, u8 *fourth);
u32 r5_getter_0026640c(u8 *value, u8 *extra);
u32 r5_vtable_init_00266c10(u8 *value, s32 extra);
void r5_fn_00266cb4(void);
void r5_fn_00266cfc(s32 value, s32 extra);
void r5_fn_00266d4c(void);
u32 r5_fn_00266d7c(u8 *self, u8 *extra);
u32 r5_fn_00266dd0(u8 *value, u8 *other);
u32 r5_fn_00266f88(u8 *value);
void r5_getter_00266fbc(u8 *value);
void r5_fn_0026703c(u32 extra1);
void r5_fn_002672bc(u32 value, u32 extra, s32 count, u8 *fourth);
void r5_vtable_init_00267418(u8 *self);
void r5_vtable_init_002674a0(u8 *self);
void r5_vtable_init_00267518(u8 *self);
void r5_vtable_init_00267590(u8 *self, u8 *extra);
void r5_fn_002675e0(u8 *value, u32 extra);
void r5_fn_00267640(u8 *self);
void r5_fn_002676e8(u8 *value, u32 extra);
void r5_vtable_init_00267748(u8 *self, u8 *extra);
s32 r5_getter_00267798(u8 *value, u8 *extra, s32 count);
void r5_fn_00267880(u8 *value, s32 extra, u8 *count, s32 flags);
s32 r5_getter_00267920(u8 *value, u8 *extra, s32 count);
void r5_fn_002679ec(u8 *self, u8 *extra);
void r5_fn_00267b28(u8 *self, u32 extra);
u32 r5_fn_00267be8(u8 *self, u32 extra);
u32 r5_fn_00267f88(u8 *value, s32 extra);
void r5_getter_00267fbc(u8 *value, u32 extra);
void r5_getter_00268004(u8 *value);
s32 r5_getter_00268028(u8 *value);
s32 r5_getter_00268050(u8 *value);
void r5_getter_00268078(u8 *value);
void r5_getter_0026809c(u8 *value);
u8 r5_getter_002680c0(u8 *value);
u16 r5_getter_002680e8(u8 *value);
void r5_getter_00268110(u8 *value);
void r5_getter_00268134(u8 *value);
void r5_getter_00268158(u8 *value);
void r5_getter_00268180(u8 *value);
s32 r5_getter_00268188(u8 *value, u32 extra);
u8 r5_getter_002681b0(u8 *value, u32 extra);
s32 r5_getter_002681d8(u8 *value, u32 extra);
u16 r5_getter_00268200(u8 *value, u32 extra);
void r5_getter_00268228(u8 *value, u32 extra);
void r5_getter_00268238(u8 *value, u32 extra);
void r5_getter_00268248(u8 *value, u32 extra);
void r5_fn_00268450(u8 *value, u8 *extra);
u32 r5_fn_00268490(u8 *value, u8 *other);
u32 r5_fn_002684fc(u8 *value, s32 extra);
void r5_fn_00268528(u8 *value, s32 extra, u8 *count, s32 flags);
void r5_fn_002685c8(s32 value, u32 extra2);
void r5_fn_002685d0(s32 value, s32 extra);
void r5_fn_00268620(u8 *self, u32 extra, s32 count);
void r5_fn_002686b0(u8 *self, u8 *other, s32 count, u8 *fourth);
void r5_fn_002687d0(u8 *self, u8 *other, s32 count, u8 *fourth);
void r5_fn_002688f0(u8 *self, u8 *other, s32 count, u8 *fourth);
void r5_fn_00268a10(u8 *self, u8 *other, s32 count, u8 *fourth);
void r5_fn_00268c50(u8 *self, u8 *other, s32 count, u8 *fourth);
void r5_fn_00268fc0(u8 *self, u32 extra, s32 count, s32 flags);
void r5_fn_0026910c(u8 *self, u32 extra, s32 count, u8 *flags);
void r5_vtable_init_0026924c(u8 *self, u8 *extra);
void r5_vtable_init_00269290(u8 *self, u8 *extra);
void r5_fn_002692d4(u8 *value, u32 extra);
u32 r5_fn_00269334(u8 *value, s32 extra);
void r5_fn_00269378(u8 *self);
void r5_fn_002693c0(u8 *value, u32 extra);
void r5_vtable_init_00269420(u8 *self);
void r5_vtable_init_00269494(u8 *self);
void r5_vtable_init_00269508(u8 *self);
void r5_fn_0026958c(s32 value, u8 *other, u32 count, u8 *fourth);
void r5_getter_00269698(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_00269848(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_0026994c(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_00269a50(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_00269b54(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_00269c5c(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_00269d60(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_fn_00269e64(u32 value, u32 extra, s32 count, u8 *fourth);
void r5_getter_00269f48(u8 *self, u8 *other, s32 count, u8 *fourth);
void r5_getter_0026a3d0(u8 *self, u8 *other, s32 count, u8 *fourth);
void r5_getter_0026a5b0(u8 *self, u8 *other, s32 count, u8 *fourth);
void r5_getter_0026a7b8(u8 *self, u8 *other, s32 count, u8 *fourth);
void r5_fn_0026a974(u8 *self, u8 *other);
void r5_fn_0026ab58(u8 *self, u8 *other);
void r5_getter_0026ad00(u8 *self, u8 *other, s32 count, u8 *fourth);
void r5_getter_0026ae88(u8 *self, u8 *other, s32 count, u8 *fourth);
u8 * r5_getter_0026b4d8(u8 *self, u32 extra, u8 *third);
void r5_getter_0026b704(u8 *self, u8 *extra, s32 count, u8 *fourth);
u32 r5_getter_0026b888(u32 value, u8 *extra);
u32 r5_getter_0026ba6c(u32 value, u8 *extra);
void r5_fn_0026bbd0(u8 *self, u32 extra2);
u32 r5_getter_0026bc50(u8 *value, u8 *extra, u8 *count);
void r5_getter_0026bd00(u8 *value, u8 *extra, u8 *third);
void r5_fn_0026c04c(s32 value, u8 *other);
u32 r5_fn_0026c0f0(u8 *value, u32 extra, u8 *third);
void r5_fn_0026c1fc(s32 value, s32 extra);
void r5_fn_0026c24c(void);
void r5_fn_0026c378(u8 *value, u8 *extra);
u32 r5_fn_0026c3b8(u8 *value, u8 *other);
u32 r5_getter_0026c424(u8 *value);
u32 r5_fn_0026c43c(u8 *value, u32 extra, u32 count);
void r5_fn_0026c4c8(u32 extra1, u32 extra2);
void r5_getter_0026c51c(u8 *value, u32 extra, s32 count, u32 flags);
u32 r5_fn_0026c7f4(u8 *value, s32 extra);
void r5_vtable_init_0026c940(u8 *self);
void r5_vtable_init_0026c9cc(u8 *self);
void r5_vtable_init_0026ca48(u8 *self);
void r5_vtable_init_0026cac4(u8 *self, u8 *extra);
void r5_vtable_init_0026cb1c(u8 *self, u8 *extra);
void r5_fn_0026cb7c(u8 *value);
void r5_fn_0026cc88(s32 value, s32 extra);
void r5_fn_0026ccd8(void);
void r5_getter_0026cd40(u8 *value, u8 extra);
u32 r5_fn_0026cdb0(u8 *value, u8 *other);
void r5_fn_0026cf80(u32 extra1, u32 extra2);
void r5_fn_0026cfd4(u32 value, u32 extra, s32 count, u8 *fourth);
u32 r5_getter_0026d064(u8 *value);
u32 r5_fn_0026d07c(u8 *self);
u32 r5_fn_0026d0dc(u32 value);
s32 r5_getter_0026d11c(u8 *value, u8 *extra, s32 count);
void r5_getter_0026d214(u8 *value);
void r5_getter_0026d294(u8 *value, u32 extra, s32 count, u32 flags);
void r5_fn_0026d370(u8 *self, u32 extra, s32 count, u8 *flags);
void r5_fn_0026d50c(u8 *self, u32 extra2);
void r5_fn_0026d594(u8 *self, u32 extra2);
void r5_vtable_init_0026d61c(u8 *self);
void r5_vtable_init_0026d6a4(u8 *self);
void r5_vtable_init_0026d71c(u8 *self);
void r5_vtable_init_0026d794(u8 *self, u8 *extra);
void r5_vtable_init_0026d7ec(u8 *self, u8 *extra);
void r5_vtable_init_0026d9f0(u8 *self);
void r5_vtable_init_0026da2c(u8 *self);
u32 r5_fn_0026da68(u8 *self);
void r5_fn_0026dab8(u8 *self, u8 extra);
void r5_fn_0026db00(u8 *self, u32 extra);
u32 r5_fn_0026dc1c(u32 value);
void r5_fn_0026dc9c(s32 value, s32 extra);
void r5_fn_0026dcec(void);
u8 r5_fn_0026dd64(u8 *value, u8 *other);
void r5_fn_0026dec8(u32 extra1, u32 extra2);
void r5_fn_0026df1c(u32 extra1, u32 extra2);
void r5_fn_0026df70(u8 *self, u32 extra, s32 count, u8 *flags);
void r5_vtable_init_0026e318(u8 *self);
void r5_vtable_init_0026e5d0(u8 *self, u32 extra2);
void r5_fn_0026e600(u32 value, u32 extra);
void r5_vtable_init_0026e664(u8 *self);
void r5_fn_0026e6b0(u8 *self, s32 extra, s32 count, s32 flags, s32 kind);
s32 r5_fn_0026e818(s32 value, s32 extra, s32 count, s32 flags);
void r5_fn_0026e8a0(u8 *self, u8 *other);
void r5_fn_0026e8fc(u8 *self, s32 extra);
u8 * r5_fn_0026e9a4(u8 *self, s32 extra, u8 *third);
void r5_fn_0026e9f8(u8 *self, s32 extra);
void r5_fn_0026eaf4(u8 *self);
void r5_fn_0026eb94(u8 *value);
u8 * r5_fn_0026ebd8(u8 *self, s32 extra, u8 *third);
void r5_fn_0026ec14(u8 *self);
void r5_vtable_init_0026ecf8(u8 *self, u16 extra);
void r5_vtable_init_0026ed38(u8 *self, u16 extra);
void r5_vtable_init_0026ed78(u8 *self, u8 *extra);
void r5_vtable_init_0026edbc(u8 *self, u8 *extra);
s32 r5_getter_0026ee00(u8 *value, u8 *extra);
float r5_ret_0026eeb8(u8 *value);
void r5_getter_0026eec8(u8 *value);
s32 r5_fn_0026eee4(u8 *self, u32 extra);
void r5_fn_0026ef34(u8 *self, u32 extra, u8 *count, u32 flags);
void r5_fn_0026eff0(s32 value, s32 extra);
void r5_fn_0026f040(void);
u8 r5_fn_0026f0d8(u8 *value, u8 *other);
void r5_fn_0026f1c8(u8 *value, u8 *extra);
void r5_fn_0026f208(u32 value, u32 extra, s32 count, u8 *fourth);
void r5_getter_0026f298(u8 *value, u8 *other);
void r5_fn_0026f2ec(u8 *value, s16 extra);
void r5_fn_0026f34c(u8 *value, s32 extra);
u32 r5_fn_0026f3ac(u8 *value, u32 extra, u8 *third);
u32 r5_getter_0026f420(u8 *value, u8 *extra);
void r5_fn_0026f464(u8 *value);
void r5_fn_0026f4b8(u8 *value);
void r5_vtable_init_0026f55c(u8 *self);
void r5_getter_0026f5a8(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_0026f628(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_0026f6a8(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_0026f72c(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_0026f7ec(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_0026f8a8(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_0026f944(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_0026f9c8(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_0026fa4c(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_0026facc(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_0026fb50(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_0026fbd0(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_0026fc54(u8 *value, u8 *other);
void r5_getter_0026fc9c(u8 *value, u8 *other);
void r5_getter_0026fce4(u8 *value, u8 *other);
void r5_getter_0026fd2c(u8 *value, u8 *other);
void r5_getter_0026fd84(u8 *value, u8 *other);
void r5_getter_0026fddc(u8 *value, u8 *other);
void r5_getter_0026fe30(u8 *value, u8 *other);
void r5_getter_0026fe84(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_0026ff04(u8 *value, u8 *other, u32 count, u8 *fourth);
void r5_getter_0026ff84(u8 *value, u8 *other, u32 count, u8 *fourth);

/* callees */
u32 callee_002579ec(u8 * a0); /* 0x002579ec */
u32 callee_00257a78(u8 * a0, u8 * a1); /* 0x00257a78 */
u32 callee_00257ab8(u8 * a0, u8 * a1); /* 0x00257ab8 */
u32 callee_00257ad8(u8 * a0, s32 a1); /* 0x00257ad8 */
u32 callee_00257b7c(u32 a0, u32 a1); /* 0x00257b7c */
u32 callee_00257c14(u32 a0); /* 0x00257c14 */
u32 callee_00257c20(u32 a0, u32 a1); /* 0x00257c20 */
u32 callee_00259438(u32 a0); /* 0x00259438 */
s32 callee_00259444(s32 a0); /* 0x00259444 */
u32 callee_002595a0(u8 * a0, u32 a1); /* 0x002595a0 */
u32 callee_00259638(u8 * a0); /* 0x00259638 */
u32 callee_0025ba8c(u32 a0, u32 a1); /* 0x0025ba8c */
u32 callee_00260fc4(u8 * a0, u32 a1); /* 0x00260fc4 */
u32 callee_00261128(u8 * a0, u32 a1); /* 0x00261128 */
u32 callee_00261288(u8 * a0, u32 a1); /* 0x00261288 */
u32 callee_0026138c(u8 * a0, u32 a1, u32 a2); /* 0x0026138c */
u32 callee_00261560(u8 * a0); /* 0x00261560 */
void callee_00261658(float a0, u8 * a1); /* 0x00261658 */
u32 callee_0026176c(u8 * a0, u32 a1, u32 a2, u32 a3); /* 0x0026176c */
u32 callee_00261964(u8 * a0, u32 a1); /* 0x00261964 */
u32 callee_00261a2c(u8 * a0, u32 a1); /* 0x00261a2c */
u32 callee_00261af4(u8 * a0, u32 a1); /* 0x00261af4 */
u32 callee_00261bbc(u8 * a0, u32 a1); /* 0x00261bbc */
u32 callee_00261c84(u8 * a0, u32 a1); /* 0x00261c84 */
u32 callee_00261d4c(u8 * a0, u32 a1); /* 0x00261d4c */
u32 callee_00261e14(u8 * a0, u32 a1); /* 0x00261e14 */
u32 callee_00261ee0(u8 * a0, u32 a1); /* 0x00261ee0 */
u32 callee_0026203c(u8 * a0); /* 0x0026203c */
u32 callee_002620ec(u8 * a0); /* 0x002620ec */
u32 callee_002621e0(u8 * a0); /* 0x002621e0 */
u32 callee_002622d8(u8 * a0, u32 a1); /* 0x002622d8 */
u32 callee_0026239c(u8 * a0); /* 0x0026239c */
u32 callee_00262450(u8 * a0, u32 a1); /* 0x00262450 */
u32 callee_0026251c(u8 * a0, u32 a1); /* 0x0026251c */
u32 callee_00262728(u8 * a0, u32 a1); /* 0x00262728 */
u32 callee_002627ec(u8 * a0); /* 0x002627ec */
u32 callee_002628a0(u8 * a0, u32 a1); /* 0x002628a0 */
u32 callee_0026296c(u8 * a0, u32 a1); /* 0x0026296c */
u32 callee_00262ad0(u8 * a0, u32 a1); /* 0x00262ad0 */
u32 callee_00262c34(u8 * a0, u32 a1); /* 0x00262c34 */
u32 callee_00262db8(u8 * a0, u32 a1); /* 0x00262db8 */
u32 callee_00262f3c(u8 * a0, u32 a1); /* 0x00262f3c */
u32 callee_002630c0(u8 * a0, u32 a1); /* 0x002630c0 */
u32 callee_00263244(u8 * a0, u32 a1); /* 0x00263244 */
u32 callee_00263454(u8 * a0, u32 a1); /* 0x00263454 */
u32 callee_002635b8(u8 * a0, u32 a1); /* 0x002635b8 */
u32 callee_00263718(u8 * a0, u32 a1); /* 0x00263718 */
u32 callee_002637e4(u8 * a0, u64 a1); /* 0x002637e4 */
u32 callee_002638bc(u8 * a0); /* 0x002638bc */
u32 callee_002639b8(u8 * a0, u32 a1, u8 a2); /* 0x002639b8 */
u32 callee_00263a94(u8 * a0, u32 a1); /* 0x00263a94 */
u32 callee_00263b58(u8 * a0); /* 0x00263b58 */
u32 callee_00263c54(u8 * a0, u32 a1); /* 0x00263c54 */
u32 callee_00263db8(u8 * a0, u32 a1, u32 a2); /* 0x00263db8 */
u32 callee_00263e94(u8 * a0, u32 a1); /* 0x00263e94 */
u32 callee_00263f58(u8 * a0); /* 0x00263f58 */
u32 callee_0026404c(u8 * a0); /* 0x0026404c */
u32 callee_002640fc(u8 * a0); /* 0x002640fc */
u32 callee_002641f0(u8 * a0); /* 0x002641f0 */
u32 callee_002642e8(u8 * a0, u32 a1); /* 0x002642e8 */
u32 callee_002643ac(u8 * a0); /* 0x002643ac */
u32 callee_0026445c(u8 * a0); /* 0x0026445c */
u32 callee_00264554(u8 * a0, u32 a1); /* 0x00264554 */
u32 callee_00264620(u8 * a0, u64 a1); /* 0x00264620 */
u32 callee_00264700(u8 * a0, u32 a1, u32 a2, u32 a3); /* 0x00264700 */
u32 callee_002647d8(u8 * a0); /* 0x002647d8 */
u32 callee_002648cc(u8 * a0); /* 0x002648cc */
u32 callee_002649c4(u8 * a0, u32 a1); /* 0x002649c4 */
u32 callee_00264a8c(u8 * a0, u32 a1); /* 0x00264a8c */
u32 callee_00264b54(u8 * a0, u32 a1); /* 0x00264b54 */
u32 callee_00264c18(u8 * a0); /* 0x00264c18 */
u32 callee_00264cd4(void); /* 0x00264cd4 */
u32 callee_00264d48(u8 * a0, u32 a1); /* 0x00264d48 */
u32 callee_00264d78(u8 * a0, u8 a1); /* 0x00264d78 */
u32 callee_00264da4(s32 a0, s32 a1); /* 0x00264da4 */
u32 callee_00264e00(u8 * a0, u8 * a1); /* 0x00264e00 */
u8 callee_00264ea8(u32 a0, u8 * a1); /* 0x00264ea8 */
u32 callee_00264f54(u32 a0, u32 a1); /* 0x00264f54 */
u32 callee_002650e4(u32 a0, u32 a1); /* 0x002650e4 */
u32 callee_00265514(void); /* 0x00265514 */
u32 callee_00265528(u32 a0, u32 a1); /* 0x00265528 */
u32 callee_002655a0(s32 a0, s32 a1); /* 0x002655a0 */
u32 callee_00265638(u8 * a0); /* 0x00265638 */
u32 callee_00265654(u8 * a0, u32 a1); /* 0x00265654 */
u32 callee_0026572c(u8 * a0, u8 * a1); /* 0x0026572c */
u8 callee_00265a0c(u32 a0, u8 * a1); /* 0x00265a0c */
u32 callee_00265abc(u32 a0, u32 a1); /* 0x00265abc */
u32 callee_00265cbc(s32 a0); /* 0x00265cbc */
u32 callee_00265d3c(u8 * a0); /* 0x00265d3c */
u32 callee_00265d68(u8 * a0); /* 0x00265d68 */
u8 * callee_0026623c(u8 * a0, u8 * a1); /* 0x0026623c */
u32 callee_00266ca8(void); /* 0x00266ca8 */
u32 callee_00266cfc(s32 a0, s32 a1); /* 0x00266cfc */
u32 callee_00266d7c(u8 * a0, u32 a1); /* 0x00266d7c */
u32 callee_00266f48(u32 a0, u32 a1); /* 0x00266f48 */
u32 callee_00266fbc(s32 a0); /* 0x00266fbc */
u32 callee_00267590(u8 * a0, u32 a1); /* 0x00267590 */
u32 callee_002675e0(u32 a0, u32 a1); /* 0x002675e0 */
u32 callee_00267f34(void); /* 0x00267f34 */
s32 callee_00267f80(s32 a0); /* 0x00267f80 */
u32 callee_00267fcc(s32 a0); /* 0x00267fcc */
u32 callee_00267ffc(s32 a0); /* 0x00267ffc */
s32 callee_00268188(s32 a0, u32 a1); /* 0x00268188 */
u8 callee_002681b0(s32 a0, u32 a1); /* 0x002681b0 */
s32 callee_002681d8(s32 a0, u32 a1); /* 0x002681d8 */
u16 callee_00268200(s32 a0, u32 a1); /* 0x00268200 */
u32 callee_00268238(s32 a0, u32 a1); /* 0x00268238 */
u8 callee_00268360(u32 a0, u8 * a1); /* 0x00268360 */
u32 callee_00268410(u32 a0, u32 a1); /* 0x00268410 */
u32 callee_002685c8(s32 a0, u32 a1); /* 0x002685c8 */
u32 callee_00269290(u8 * a0, u32 a1); /* 0x00269290 */
u32 callee_002692d4(u32 a0, u32 a1); /* 0x002692d4 */
u8 * callee_0026b4d8(u8 * a0, u32 a1, u8 * a2); /* 0x0026b4d8 */
u32 callee_0026ba6c(u32 a0, u32 a1); /* 0x0026ba6c */
u32 callee_0026c1b8(void); /* 0x0026c1b8 */
u32 callee_0026c1fc(s32 a0, s32 a1); /* 0x0026c1fc */
u8 callee_0026c28c(u32 a0, u8 * a1); /* 0x0026c28c */
u32 callee_0026c338(u32 a0, u32 a1); /* 0x0026c338 */
u32 callee_0026c424(s32 a0); /* 0x0026c424 */
u32 callee_0026ca48(u8 * a0); /* 0x0026ca48 */
u32 callee_0026cb1c(u8 * a0, u32 a1); /* 0x0026cb1c */
u32 callee_0026cc44(void); /* 0x0026cc44 */
u32 callee_0026cc88(s32 a0, s32 a1); /* 0x0026cc88 */
u32 callee_0026cd40(s32 a0, u8 a1); /* 0x0026cd40 */
u32 callee_0026cf28(u32 a0, u32 a1); /* 0x0026cf28 */
u32 callee_0026d064(s32 a0); /* 0x0026d064 */
u32 callee_0026d07c(u8 * a0); /* 0x0026d07c */
u32 callee_0026d0dc(u32 a0); /* 0x0026d0dc */
u32 callee_0026d9ac(u32 a0, u32 a1); /* 0x0026d9ac */
u32 callee_0026d9f0(u8 * a0); /* 0x0026d9f0 */
u32 callee_0026dc9c(s32 a0, s32 a1); /* 0x0026dc9c */
u32 callee_0026de70(u32 a0, u32 a1); /* 0x0026de70 */
u32 callee_0026e308(u8 * a0); /* 0x0026e308 */
u32 callee_0026e6b0(u8 * a0, s32 a1, s32 a2, s32 a3, s32 a4); /* 0x0026e6b0 */
u32 callee_0026e8fc(u8 * a0, s32 a1); /* 0x0026e8fc */
u32 callee_0026e9f8(u8 * a0, s32 a1); /* 0x0026e9f8 */
u32 callee_0026eaf4(u8 * a0); /* 0x0026eaf4 */
u32 callee_0026ecb4(u32 a0, u32 a1); /* 0x0026ecb4 */
u32 callee_0026ed38(u8 * a0, s32 a1); /* 0x0026ed38 */
u32 callee_0026ee44(s32 a0, u16 a1); /* 0x0026ee44 */
u32 callee_0026eff0(s32 a0, s32 a1); /* 0x0026eff0 */
u8 callee_0026f0d8(u32 a0, u8 * a1); /* 0x0026f0d8 */
u32 callee_0026f188(u32 a0, u32 a1); /* 0x0026f188 */
u32 callee_0026f34c(u32 a0, s16 a1); /* 0x0026f34c */
u32 callee_00271a88(u8 * a0); /* 0x00271a88 */
u32 callee_00271d04(u8 * a0, u8 * a1); /* 0x00271d04 */
u32 callee_00272aa0(u32 a0); /* 0x00272aa0 */
u32 callee_00272acc(u8 * a0); /* 0x00272acc */
u32 callee_00272f20(u8 * a0, s32 a1); /* 0x00272f20 */
u32 callee_002740b0(u8 * a0); /* 0x002740b0 */
s32 callee_002741d4(s32 a0, s32 a1); /* 0x002741d4 */
u32 callee_002742d8(u8 * a0, s32 a1); /* 0x002742d8 */
u32 callee_002763d4(s32 a0, s32 a1); /* 0x002763d4 */
u32 callee_0027dc60(u8 * a0, u8 * a1); /* 0x0027dc60 */
u32 callee_0027df80(s32 a0, u32 a1); /* 0x0027df80 */
s32 callee_0027e20c(s32 a0, u32 a1); /* 0x0027e20c */
u32 callee_00281b1c(u32 a0, u32 a1); /* 0x00281b1c */
u32 callee_00289c58(u32 a0, u32 a1); /* 0x00289c58 */
u32 callee_0028e114(u8 * a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5); /* 0x0028e114 */
u32 callee_0028e12c(void); /* 0x0028e12c */
u32 callee_002920c0(u32 a0, s8 a1); /* 0x002920c0 */
u32 callee_00293a6c(u32 a0, u8 a1); /* 0x00293a6c */
u32 callee_00294a70(u32 a0); /* 0x00294a70 */
u32 callee_0029b9cc(u8 * a0, u32 a1); /* 0x0029b9cc */
u8 callee_0029bb90(u8 * a0, u32 a1); /* 0x0029bb90 */
u32 callee_0029bcd8(u8 * a0, u32 a1); /* 0x0029bcd8 */
u32 callee_0029e57c(u32 a0, u8 * a1); /* 0x0029e57c */
u8 callee_002a896c(s32 a0, u8 * a1); /* 0x002a896c */
u8 * callee_002a8af8(s32 a0, u8 * a1); /* 0x002a8af8 */
u32 callee_002a8d84(s32 a0, s32 a1); /* 0x002a8d84 */
u32 callee_002ac22c(u32 a0, u16 a1); /* 0x002ac22c */
u32 callee_002ad9b0(u32 a0, u8 a1); /* 0x002ad9b0 */
u32 callee_002af7f0(u32 a0, s32 a1, u32 a2, u32 a3); /* 0x002af7f0 */
u32 callee_002af98c(u32 a0, u32 a1, u8 * a2); /* 0x002af98c */
u32 callee_00331254(s32 a0, u32 a1, u32 a2); /* 0x00331254 */
u8 * callee_00332018(u8 * a0, u32 a1, u32 a2); /* 0x00332018 */
s32 callee_00332170(u8 * a0, u8 * a1, s32 a2); /* 0x00332170 */
u32 callee_00356edc(u32 a0); /* 0x00356edc */
s32 callee_0035c804(u8 * a0, s32 a1); /* 0x0035c804 */
u32 callee_0036041c(u8 * a0); /* 0x0036041c */
u32 callee_00360494(u8 * a0); /* 0x00360494 */
u32 callee_0036061c(u32 a0, u32 a1); /* 0x0036061c */
u32 callee_00360654(s32 a0, u32 a1); /* 0x00360654 */
float callee_00363720(float a0, float a1); /* 0x00363720 */
u32 callee_0036dce0(u32 a0); /* 0x0036dce0 */
u32 callee_0036dec8(u32 a0, u32 a1); /* 0x0036dec8 */
u32 callee_00373b1c(u32 a0); /* 0x00373b1c */
u64 callee_00373bf4(u32 a0); /* 0x00373bf4 */
u8 * callee_00375a88(u8 * a0, u8 * a1, u32 a2); /* 0x00375a88 */
u8 * callee_00378a4c(u8 * a0, u8 * a1); /* 0x00378a4c */
u32 callee_0037a4cc(u32 a0, u32 a1, u32 a2); /* 0x0037a4cc */
u32 callee_0037a518(u32 a0, u32 a1, u32 a2); /* 0x0037a518 */
u32 callee_0038142c(s32 a0, u32 a1); /* 0x0038142c */
u8 * callee_003815e0(u8 * a0, u8 * a1); /* 0x003815e0 */
u32 callee_00381eb8(u8 * a0, s32 a1, u32 a2); /* 0x00381eb8 */
u32 callee_0038234c(u8 * a0, s32 a1, s32 a2, s32 a3); /* 0x0038234c */
u32 callee_003824ec(u8 * a0, u32 a1); /* 0x003824ec */
u32 callee_00382674(u8 * a0, u32 a1, u32 a2); /* 0x00382674 */
u32 callee_00384f44(u8 * a0, u8 * a1); /* 0x00384f44 */
u32 callee_00384ff8(u8 * a0); /* 0x00384ff8 */
u8 * callee_00385054(u8 * a0, u8 * a1); /* 0x00385054 */
u32 callee_00385124(u32 a0, u32 a1, u32 a2); /* 0x00385124 */
u32 callee_0038603c(u8 * a0, u8 * a1, u32 a2); /* 0x0038603c */
s32 callee_00389750(u8 * a0, s32 a1, s32 a2, s32 a3); /* 0x00389750 */
u32 callee_0038996c(u8 * a0, u8 * a1, u32 a2, u32 a3); /* 0x0038996c */
u8 * callee_003ead1c(u8 * a0, u8 * a1, u32 a2); /* 0x003ead1c */
u32 callee_003eaf60(u8 * a0, u8 * a1); /* 0x003eaf60 */
u32 callee_003fc8dc(u8 * a0, u32 a1, u32 a2, u32 a3); /* 0x003fc8dc */
u32 callee_003fcad4(u8 * a0, s32 a1, s32 a2, u32 a3); /* 0x003fcad4 */
u32 callee_00420530(u8 * a0, u32 a1, u32 a2, u32 a3); /* 0x00420530 */
u32 callee_004206e4(u8 * a0, u32 a1, u32 a2, u32 a3); /* 0x004206e4 */
u32 callee_00420838(u8 * a0, u32 a1, s8 a2, u32 a3); /* 0x00420838 */
u32 callee_0042086c(u8 * a0, u32 a1, u32 a2, u32 a3); /* 0x0042086c */
u32 callee_004209f8(s32 a0, s32 a1, u32 a2); /* 0x004209f8 */
s32 callee_00420a70(s32 a0, s32 a1, s32 a2); /* 0x00420a70 */
u32 callee_00420aec(u8 * a0, u8 * a1, u8 * a2); /* 0x00420aec */
u8 callee_00420c50(u32 a0); /* 0x00420c50 */

#endif /* R5_26_H */
