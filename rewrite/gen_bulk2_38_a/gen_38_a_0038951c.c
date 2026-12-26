/* GT PSP EBOOT 0x0038951c - leaf helper */
#include "gen_bulk2_38_a.h"

u32 gen_38_a_0038951c(u32 value, u32 value2, u32 value3, u32 value4)
{
  GenFrame_0038951c frame;
  GT_STORE_P(frame.f_20 , GT_LOAD_P(void, gen_ptr_00484200));
  frame.f_1c = gen_data_00484204;
  return gen_callee_00389470(value, value2, &frame.f_20, value3, value4);
}
