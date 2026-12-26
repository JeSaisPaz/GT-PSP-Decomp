/* GT PSP EBOOT 0x0032dab4 - leaf helper */
#include "gen_bulk2_2c_r.h"

u32 gen_2c_r_0032dab4(GenObj_2c_r_arg0_af5d34 *object, u32 value2, u32 value3, u32 value4)
{
  GenFrame_0032dab4 frame;
  s32 state;
  state = GT_LOAD_FN(GenVfn_0032dab4_1, GT_LOAD_P(GenVt_0032dab4_object, object->f_0)->f_64)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), value4);
  if (state == 0)
  {
    state = GT_LOAD_FN(GenVfn_0032dab4_2, GT_LOAD_P(GenVt_0032dab4_object, object->f_0)->f_60)(object);
    if ((state != 0) && ((state = gen_callee_00476ef0(frame.f_20), (-1) < state)))
    {
      return (u8) (frame.f_20[0] == 1);
    }
  }
  else
  {
    state = gen_callee_00476f30(frame.f_20);
    if ((-1) < state)
    {
      return (u8) (frame.f_20[0] == 4);
    }
  }
  return (u8) (0);
}
