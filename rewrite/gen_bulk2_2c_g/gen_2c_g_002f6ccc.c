/* GT PSP EBOOT 0x002f6ccc - leaf helper */
#include "gen_bulk2_2c_g.h"

u32 gen_2c_g_002f6ccc(GenObj_2c_g_arg0_b8b6a7 *object, s32 value2, s32 value3, s32 value4, u32 value5, u32 value6)
{
  s32 state;
  GT_LOAD_FN(GenVfn_002f6ccc_1, GT_LOAD_P(GenVt_002f6ccc_object, object->f_0)->f_14)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6));
  object->f_c = value4;
  state = gen_callee_0034e870(((void *) object) + 0x2c, value2, value3, value4, value5, value6);
  if (state != 0)
  {
    object->f_4 = value2;
    object->f_8 = value3;
    GT_LOAD_FN(GenVfn_002f6ccc_2, GT_LOAD_P(GenVt_002f6ccc_object, object->f_0)->f_34)(object, 0, 0, value2, value3);
  }
  return (u8) (state != 0);
}
