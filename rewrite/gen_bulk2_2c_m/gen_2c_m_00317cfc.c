/* GT PSP EBOOT 0x00317cfc - leaf helper */
#include "gen_bulk2_2c_m.h"

u32 gen_2c_m_00317cfc(GenObj_2c_m_arg0_4a223f *value)
{
  gen_callee2_003304e0(gt_u32_from_ptr(value));
  gen_callee_003171e4(((void *) value) + 0x98);
  gen_callee_00317c20(((void *) value) + 0x78);
  gen_callee_00317b44(((void *) value) + 0x28);
  value->f_90 = value->f_90 + 1.0f;
  return gen_callee_0033057c(value);
}
