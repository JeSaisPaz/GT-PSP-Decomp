/* GT PSP EBOOT 0x00095b38 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_00095b38(GenObj_front_08_arg0_436589 *object)
{
  GenFrame_00095b38 frame;
  s32 state;
  GT_LOAD_FN(GenVfn_00095b38_1, GT_LOAD_P(GenVt_00095b38_object, object->f_0)->f_10)(object, &frame.f_40);
  frame.f_24 = GenAddF(frame.f_40, 8.0f);
  frame.f_1c = GenAddF(frame.f_38, 8.0f);
  frame.f_20 = GenAddF(frame.f_3c, 8.0f);
  frame.f_34 = GenSubF(frame.f_40, 8.0f);
  frame.f_30 = GenSubF(frame.f_3c, 8.0f);
  frame.f_2c = GenSubF(frame.f_38, 8.0f);
  state = gen_callee_bbf76f_00350474(&frame.f_34, &frame.f_24);
  return (u8) (state != 0);
}
