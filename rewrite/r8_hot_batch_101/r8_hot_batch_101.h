#ifndef R8_HOT_BATCH_101_H
#define R8_HOT_BATCH_101_H

#include "../include/gt_types.h"

typedef struct R8ObjEE {
    u8 prefix[0xEE];
    s16 field_ee;
} R8ObjEE;

typedef struct R8Vtbl {
    u32 slot[1];
} R8Vtbl;

typedef struct R8VtblObj {
    GT_PTR32(const R8Vtbl) vtbl;
} R8VtblObj;

extern const R8Vtbl r8_vt_00477250[];

extern u32 r8_ext_00442d6c(const R8ObjEE *obj);
extern void *r8_ext_0029d95c(R8VtblObj *obj, u32 value);

void *r8_hb101_tail_s8_0042d304(R8VtblObj *obj, u32 value);
u32 r8_hb101_call_getter_00442d74(const R8ObjEE *obj);

#endif
