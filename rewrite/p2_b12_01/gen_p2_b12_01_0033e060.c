/* GT PSP EBOOT 0x0033e060 - leaf helper */
#include "p2_b12_01.h"
void gen_p2_b12_01_0033e060(Arg0Object_bc9956 *value, u32 value2, u32 value3, Arg3Object_9f0257 *value4, s32 value5)
{
  (void) value2;
  (void) value3;
  if (value5 == 0x58)
  {
    GT_LOAD_FN(Vcall_0033e060_1, GT_LOAD_P(Vtable_0033e060_obj1, ((LocalView_p2_b12_01_0033e060_obj1 *) GT_LOAD_P(void, value->voidptr_b0))->ptr_0)->ptr_50)(GT_LOAD_P(void, value->voidptr_b0), ((void *) value4) + 0x1a, gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) value) + 0xb0)))) + 0x0)))) + 0x50))), value4, value5);
    FUN_0033df70(value, value4->u16_8);
    FUN_0033c2ac(value);
    return;
  }
  return;
}
