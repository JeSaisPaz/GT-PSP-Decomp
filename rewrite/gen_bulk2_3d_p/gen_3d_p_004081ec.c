/* GT PSP EBOOT 0x004081ec - leaf helper */
#include "gen_bulk2_3d_p.h"

void gen_3d_p_004081ec(u32 value, u32 value2, u32 value3, GenObj_3d_p_arg3_cd63f9 *object4)
{
  GenFrame_004081ec frame;
  frame.f_14 = object4->f_4;
  frame.f_18 = object4->f_0;
  GT_STORE_P(frame.f_20 , GT_LOAD_P(void, gen_ptr_004899fc));
  frame.f_1c = gen_data_00489a00;
  gen_callee_004080e4(value, value2, &frame.f_20, value3, &frame.f_18);
  return;
}
