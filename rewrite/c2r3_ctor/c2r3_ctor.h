/* GT PSP EBOOT constructor/destructor member helpers. */
#ifndef C2R3_CTOR_H
#define C2R3_CTOR_H
#include "../include/gt_types.h"
typedef struct R3VtableObj { GT_PTR32(u8) vtable_000; u8 rest_004[0xfc]; } R3VtableObj;
typedef struct R3DestroyObj { GT_PTR32(u8) vtable_000; u8 pad_004[0x184]; u8 member_188; u8 rest_189[0x80]; } R3DestroyObj;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R3DestroyObj, member_188) == 0x188, "member_188");
#endif
extern u8 r3_vtbl_004caff8[];
extern u8 r3_vtbl_004c9190[];
extern void fn_00257828(void *self);
extern void fn_002f70f8(u8 *member);
extern u32 fn_001aa074(void *self);
u8 *r3ctor_001bd644_store_vtable(R3VtableObj *obj);
u32 r3ctor_001c2b20_destroy_member(R3DestroyObj *obj);
u32 r3ctor_001c2b58_destroy_member(R3DestroyObj *obj, float fvalue2);
#endif
