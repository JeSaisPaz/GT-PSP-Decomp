/* GT PSP EBOOT 0x00342800 - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_00342800(Arg0Object_675e77 *object, u32 value2, s32 value3)
{
  (void) value2;
  if (value3 == (-0x7fbef4fd))
  {
    GT_LOAD_FN(Vcall_00342800_1, GT_LOAD_P(Vtable_00342800_object, object->ptr_0)->ptr_14)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3));
    GT_LOAD_FN(Vcall_00342800_2, GT_LOAD_P(Vtable_00342800_object, object->ptr_0)->ptr_4c)(object, gt_ptr_from_u32(*((u32 *) (((void *) object) + 0x0))));
    GT_LOAD_FN(Vcall_00342800_2, GT_LOAD_P(Vtable_00342800_object, object->ptr_0)->ptr_18)(object, 0);
    return;
  }
  return;
}
