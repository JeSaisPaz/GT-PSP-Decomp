/* GT PSP EBOOT 0x0031796c - leaf helper */
#include "gen_bulk2_2c_m.h"

void *gen_2c_m_0031796c(u32 value, u32 value2, u8 value3)
{
  GenFrame_0031796c frame;
  frame.f_20 = 0;
  frame.f_1c = 0;
  return gt_ptr_from_u32(gen_callee_0031792c(value, &frame.f_20, value2, value3));
}
