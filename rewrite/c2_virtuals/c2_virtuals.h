/* GT PSP EBOOT 0x00257c54..0x0046fdac - holder virtual-call wrappers. */
#ifndef C2_VIRTUALS_H
#define C2_VIRTUALS_H
#include "../include/gt_types.h"


typedef u32 (*C2VSlotFn)(void *object, void *holder, float, float);
typedef struct C2VHolder { GT_PTR32(void) object; } C2VHolder;
typedef struct C2VObject { GT_PTR32(void) vtable; } C2VObject;
typedef struct C2VTable_0014 { u8 pad[20]; GT_FNPTR32(C2VSlotFn) fn_0014; } C2VTable_0014;
typedef struct C2VTable_002c { u8 pad[44]; GT_FNPTR32(C2VSlotFn) fn_002c; } C2VTable_002c;
typedef struct C2VTable_0038 { u8 pad[56]; GT_FNPTR32(C2VSlotFn) fn_0038; } C2VTable_0038;
typedef struct C2VTable_003c { u8 pad[60]; GT_FNPTR32(C2VSlotFn) fn_003c; } C2VTable_003c;
typedef struct C2VTable_0040 { u8 pad[64]; GT_FNPTR32(C2VSlotFn) fn_0040; } C2VTable_0040;
typedef struct C2VTable_0044 { u8 pad[68]; GT_FNPTR32(C2VSlotFn) fn_0044; } C2VTable_0044;
typedef struct C2VTable_0048 { u8 pad[72]; GT_FNPTR32(C2VSlotFn) fn_0048; } C2VTable_0048;
typedef struct C2VTable_004c { u8 pad[76]; GT_FNPTR32(C2VSlotFn) fn_004c; } C2VTable_004c;
typedef struct C2VTable_0050 { u8 pad[80]; GT_FNPTR32(C2VSlotFn) fn_0050; } C2VTable_0050;
typedef struct C2VTable_0054 { u8 pad[84]; GT_FNPTR32(C2VSlotFn) fn_0054; } C2VTable_0054;
typedef struct C2VTable_0070 { u8 pad[112]; GT_FNPTR32(C2VSlotFn) fn_0070; } C2VTable_0070;
typedef struct C2VTable_0074 { u8 pad[116]; GT_FNPTR32(C2VSlotFn) fn_0074; } C2VTable_0074;

#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(C2VHolder) == 4, "C2VHolder size");
_Static_assert(sizeof(C2VObject) == 4, "C2VObject size");
_Static_assert(offsetof(C2VTable_0014, fn_0014) == 0x14, "C2VTable_0014 slot offset");
_Static_assert(offsetof(C2VTable_002c, fn_002c) == 0x2c, "C2VTable_002c slot offset");
_Static_assert(offsetof(C2VTable_0038, fn_0038) == 0x38, "C2VTable_0038 slot offset");
_Static_assert(offsetof(C2VTable_003c, fn_003c) == 0x3c, "C2VTable_003c slot offset");
_Static_assert(offsetof(C2VTable_0040, fn_0040) == 0x40, "C2VTable_0040 slot offset");
_Static_assert(offsetof(C2VTable_0044, fn_0044) == 0x44, "C2VTable_0044 slot offset");
_Static_assert(offsetof(C2VTable_0048, fn_0048) == 0x48, "C2VTable_0048 slot offset");
_Static_assert(offsetof(C2VTable_004c, fn_004c) == 0x4c, "C2VTable_004c slot offset");
_Static_assert(offsetof(C2VTable_0050, fn_0050) == 0x50, "C2VTable_0050 slot offset");
_Static_assert(offsetof(C2VTable_0054, fn_0054) == 0x54, "C2VTable_0054 slot offset");
_Static_assert(offsetof(C2VTable_0070, fn_0070) == 0x70, "C2VTable_0070 slot offset");
_Static_assert(offsetof(C2VTable_0074, fn_0074) == 0x74, "C2VTable_0074 slot offset");
#endif

u32 c2_virtual_holder_call_002b764c(C2VHolder *holder);
u32 c2_virtual_holder_call_002b76d4(C2VHolder *holder, float fvalue2, float fvalue3);
u32 c2_virtual_holder_call_002b7700(C2VHolder *holder, float fvalue2);
u32 c2_virtual_holder_call_002b772c(C2VHolder *holder, float fvalue2);
u32 c2_virtual_holder_call_002b7f28(C2VHolder *holder);
u32 c2_virtual_holder_call_002b7f54(C2VHolder *holder, float fvalue2, float fvalue3);
u32 c2_virtual_holder_call_002b7f80(C2VHolder *holder, float fvalue2);
u32 c2_virtual_holder_call_002b7fac(C2VHolder *holder, float fvalue2);
u32 c2_virtual_holder_call_002b8008(C2VHolder *holder);
u32 c2_virtual_holder_call_002b817c(C2VHolder *holder);
u32 c2_virtual_holder_call_002b81a8(C2VHolder *holder);
u32 c2_virtual_holder_call_002b8584(C2VHolder *holder);
u32 c2_virtual_holder_call_002b892c(C2VHolder *holder);
u32 c2_virtual_holder_call_002b8a48(C2VHolder *holder);
u32 c2_virtual_holder_call_002b8c48(C2VHolder *holder, float fvalue, float fvalue2);
u32 c2_virtual_holder_call_002b8ca0(C2VHolder *holder, float fvalue, float fvalue2);

#endif
