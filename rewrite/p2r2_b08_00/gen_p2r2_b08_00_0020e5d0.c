/* GT PSP EBOOT 0x0020e5d0 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_0020e5d0(Arg0Object_837f5d *object, Arg1Object_dd3481 *value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7)
{
  s8 state;
  LocalView_p2r2_b08_00_0020e5d0_tmp *object_ptr;
  object_ptr = (void *) GT_LOAD_FN(Vcall_0020e5d0_1, GT_LOAD_P(Vtable_0020e5d0_object, object->ptr_0)->ptr_20)(object, value2, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7);
  if (object_ptr != 0)
  {
    FUN_0034e578(GT_LOAD_P(u32, object_ptr->ptr_18));
    state = value2->s8_151;
    if ((value2->s8_150 != '\0') || (state != '\0'))
    {
      FUN_00351aac(5, value2->s8_150 == '\0');
      FUN_00351aac(6, state == '\0');
      return;
    }
  }
  return;
}
