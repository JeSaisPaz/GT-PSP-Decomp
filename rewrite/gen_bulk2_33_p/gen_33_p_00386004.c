/* GT PSP EBOOT 0x00386004 - leaf helper */
#include "gen_bulk2_33_p.h"

u32 gen_33_p_00386004(u32 value, u32 value2, u32 value3)
{
  GenFrame_00386004 frame;
  GT_STORE_P(frame.f_20 , GT_LOAD_P(void, gen_ptr_00483e04));
  frame.f_1c = gen_data_00483e08;
  return gen_callee_00385f70(value, value2, &frame.f_20, value3);
}
