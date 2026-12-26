/* GT PSP EBOOT 0x003eabb4 - leaf helper */
#include "gen_bulk2_3d_h.h"

void gen_3d_h_003eabb4(u32 value, u32 value2, u32 value3, u32 value4)
{
  GenFrame_003eabb4 frame;
  GT_STORE_P(frame.f_20 , GT_LOAD_P(void, gen_ptr_00487f28));
  frame.f_1c = gen_data_00487f2c;
  gen_callee_003eab08(value, value2, &frame.f_20, value3, value4);
  return;
}
