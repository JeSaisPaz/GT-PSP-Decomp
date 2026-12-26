/* GT PSP EBOOT 0x002f6f44 - leaf helper */
#include "gen_bulk2_2c_g.h"

u32 gen_2c_g_002f6f44(GenObj_2c_g_arg0_edc5eb *object, s32 value2, s32 value3, u32 value4, s32 value5, s32 value6, u32 value7)
{
  s32 state;
  GT_LOAD_FN(GenVfn_002f6f44_1, GT_LOAD_P(GenVt_002f6f44_object, object->f_0)->f_14)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6));
  state = value6;
  if (value6 < 2)
  {
    state = 0;
  }
  object->f_28 = state;
  object->f_c = value5;
  state = gen_callee_0034eb70(((void *) object) + 0x2c, value2, value3, value4, value5, value6, 0, 0, value7);
  if (state != 0)
  {
    object->f_4 = value2;
    object->f_8 = value3;
    GT_LOAD_FN(GenVfn_002f6f44_2, GT_LOAD_P(GenVt_002f6f44_object, object->f_0)->f_34)(object, 0, 0, value2, value3);
  }
  return (u8) (state != 0);
}
