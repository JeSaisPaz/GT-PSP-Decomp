#ifndef R8_HOT_BATCH_164_H
#define R8_HOT_BATCH_164_H

#include "../include/gt_types.h"

typedef struct R8Vtbl {
    u32 slot[1];
} R8Vtbl;

typedef struct R8VtblObj {
    GT_PTR32(const R8Vtbl) vtbl;
} R8VtblObj;

extern const R8Vtbl r8_vt_00477250[];

extern void *r8_ext_0029d8f0(R8VtblObj *obj, u32 value);
extern void *r8_ext_0029d99c(R8VtblObj *obj, u32 value);
extern u32 r8_ext_0045141c(void *obj);

void *r8_hb164_byte_arg_tail_0042d2f4(R8VtblObj *obj, u32 value);
void *r8_hb164_byte_arg_tail_0042d314(R8VtblObj *obj, u32 value);
u32 r8_hb164_adjust_tail_00451410(u8 *obj);

#endif
