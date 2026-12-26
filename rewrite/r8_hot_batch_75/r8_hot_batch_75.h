#ifndef R8_HOT_BATCH_75_H
#define R8_HOT_BATCH_75_H

#include "../include/gt_types.h"

typedef struct R8Word {
    u32 word;
} R8Word;

typedef struct R8Vtbl {
    u32 slot[1];
} R8Vtbl;

typedef struct R8VtblHle {
    u32 slot[1];
} R8VtblHle;

typedef struct R8VtblObj {
    GT_PTR32(const R8Vtbl) vtbl;
} R8VtblObj;

typedef struct R8HleObj {
    GT_PTR32(const R8VtblHle) vtbl;
} R8HleObj;

extern const R8Vtbl r8_vt_004cde70[];
extern const R8VtblHle r8_vt_00477250[];

u32 r8_hb75_return_first_00441d74(u32 value);
u32 r8_hb75_return_first_00441dd8(u32 value);
u32 r8_hb75_return_first_00441df8(u32 value);
u32 r8_hb75_return_first_00441ec0(u32 value);
u32 r8_hb75_return_first_00441f94(u32 value);
u32 r8_hb75_return_first_00441f9c(u32 value);
u32 r8_hb75_field_getter_00441d7c(const R8Word *obj);
const R8Vtbl *r8_hb75_store_vtable_00417490(R8VtblObj *obj);

extern void *r8_ext_0029dd7c(R8HleObj *a, u32 b, u32 c, u32 d);
extern u32 r8_ext_0035d664(const u8 *obj);

void *r8_hb75_thunk_0042d384(R8HleObj *a, u32 b, u32 c, u32 d);
u32 r8_hb75_forward_add_0044ff84(u8 *obj);

#endif
