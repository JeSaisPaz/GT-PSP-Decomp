/* GT PSP EBOOT 0x00257c54..0x0046fdac - object factories and holder replacement. */
#ifndef C2_FACTORIES_H
#define C2_FACTORIES_H
#include "../include/gt_types.h"

typedef struct C2FactorySlot { GT_PTR32(void) value; } C2FactorySlot;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(C2FactorySlot) == 4, "C2FactorySlot size");
_Static_assert(offsetof(C2FactorySlot, value) == 0, "C2FactorySlot value offset");
#endif

extern void c2_factory_callee_00007c78(C2FactorySlot *);
extern void c2_factory_callee_0022ca18(C2FactorySlot *);
extern void c2_factory_callee_0022f7a8(C2FactorySlot *);
extern u32 c2_factory_callee_002579ec(C2FactorySlot *);
extern void c2_factory_callee_00257ad8(C2FactorySlot *, void *);
extern u8 * c2_factory_callee_00257c20(u32, u32);
extern u32 c2_factory_callee_0026de10(C2FactorySlot *, C2FactorySlot *);
extern void c2_factory_callee_0026f4b8(C2FactorySlot *);
extern u32 c2_factory_callee_00272ab4(C2FactorySlot *, C2FactorySlot *);
extern void c2_factory_callee_0027d380(void *);
extern void c2_factory_callee_0027d3f4(C2FactorySlot *);
extern void c2_factory_callee_0027f2e8(C2FactorySlot *);
extern void c2_factory_callee_00281c88(C2FactorySlot *);
extern void c2_factory_callee_002862dc(C2FactorySlot *, u32, u32);
extern void c2_factory_callee_0029002c(void *);
extern void c2_factory_callee_002901cc(C2FactorySlot *);
extern void c2_factory_callee_0029222c(C2FactorySlot *);
extern void c2_factory_callee_00293bdc(C2FactorySlot *);
extern void c2_factory_callee_00294a2c(void *);
extern void c2_factory_callee_00294a70(C2FactorySlot *);
extern void c2_factory_callee_002ac398(C2FactorySlot *);
extern void c2_factory_callee_002adb1c(C2FactorySlot *);
extern void c2_factory_callee_002b0864(C2FactorySlot *);

u32 c2_factory_assign_make_0026f50c(C2FactorySlot *out);
u32 c2_factory_assign_make_00275aac(C2FactorySlot *out, u32 value2, u32 value3);
u32 c2_factory_make_0027d3f4(C2FactorySlot *out);
u32 c2_factory_assign_make_0027d508(C2FactorySlot *out);
u32 c2_factory_assign_make_0027f340(C2FactorySlot *out);
u32 c2_factory_assign_make_00281cdc(C2FactorySlot *out);
u32 c2_factory_make_002901cc(C2FactorySlot *out);
u32 c2_factory_assign_make_0029021c(C2FactorySlot *out);
u32 c2_factory_assign_make_00292280(C2FactorySlot *out);
u32 c2_factory_assign_make_00293c30(C2FactorySlot *out);
u32 c2_factory_make_00294a70(C2FactorySlot *out);
u32 c2_factory_assign_make_002951ec(C2FactorySlot *out);
u32 c2_factory_assign_make_002ac3ec(C2FactorySlot *out);
u32 c2_factory_assign_make_002adb70(C2FactorySlot *out);
u32 c2_factory_assign_make_002b0910(C2FactorySlot *out);
u32 c2_factory_assign_make_00384fb8(C2FactorySlot *out);
u32 c2_factory_assign_make_00416a40(C2FactorySlot *out);
u32 c2_factory_assign_make_0041703c(C2FactorySlot *out);

#endif
