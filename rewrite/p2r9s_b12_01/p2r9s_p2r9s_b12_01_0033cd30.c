/* GT PSP EBOOT 0x0033cd30 - leaf helper */
#include "p2r9s_b12_01.h"
void p2r9s_p2r9s_b12_01_0033cd30(Arg0Object_d83cd6 *object, u32 value2, u32 value3, u32 value4, s32 value5)
{
  (void) value2;
  (void) value3;
  (void) value4;
  if (value5 == 0xc)
  {
    GT_LOAD_FN(Vcall_0033cd30_1, GT_LOAD_P(Vtable_0033cd30_object, object->ptr_0)->ptr_40)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5));
    return;
  }
  return;
}
