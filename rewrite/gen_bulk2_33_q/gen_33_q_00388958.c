/* GT PSP EBOOT 0x00388958 - leaf helper */
#include "gen_bulk2_33_q.h"

void gen_33_q_00388958(u32 value, u32 value2, GenObj_33_q_arg3_cd63f9 *object3, GenObj_33_q_arg3_cd63f9 *object4)
{
  GenFrame_00388958 frame;
  frame.f_28 = object4->f_0;
  frame.f_1c = object3->f_4;
  frame.f_20 = object3->f_0;
  frame.f_24 = object4->f_4;
  GT_STORE_P(frame.f_30 , GT_LOAD_P(void, gen_ptr_004840b4));
  frame.f_2c = gen_data_004840b8;
  gen_callee_00388838(value, value2, &frame.f_30, &frame.f_20, &frame.f_28);
  return;
}
