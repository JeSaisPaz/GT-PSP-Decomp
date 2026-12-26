#ifndef R8_HOT_BATCH_166_H
#define R8_HOT_BATCH_166_H

#include "../include/gt_types.h"

typedef struct R8Hb166ObjEE {
    u8 prefix[0xEE];
    s16 field_ee;
} R8Hb166ObjEE;

_Static_assert(offsetof(R8Hb166ObjEE, field_ee) == 0xEE, "field_ee offset");

typedef struct R8Vtbl {
    u32 slot[1];
} R8Vtbl;

typedef struct R8VtblObj {
    GT_PTR32(const R8Vtbl) vtbl;
} R8VtblObj;

extern const R8Vtbl r8_vt_00477250[];

extern void *r8_ext_0029da8c(R8VtblObj *obj, u32 value);
extern void r8_ext_00471a68(void *obj, u32 value, u32 third);

s32 r8_hb166_get_s16_ee_00442d6c(const R8Hb166ObjEE *obj);
void *r8_hb166_tail_and_ffff_0042d32c(R8VtblObj *obj, u32 value);
void r8_hb166_tail_a2_zero_00471af0(void *obj, u32 value);

#endif
