/* GT PSP EBOOT 0x00411c70 - leaf helper */
#include "gen_bulk2_3d_q.h"

void gen_3d_q_00411c70(u32 value, u32 value2, u32 value3, GenObj_3d_q_arg3_cd63f9 *object4)
{
  GenFrame_00411c70 frame;
  frame.f_14 = object4->f_4;
  frame.f_18 = object4->f_0;
  GT_STORE_P(frame.f_20 , GT_LOAD_P(void, gen_ptr_0048a178));
  frame.f_1c = gen_data_0048a17c;
  gen_callee_00411b68(value, value2, &frame.f_20, value3, &frame.f_18);
  return;
}
