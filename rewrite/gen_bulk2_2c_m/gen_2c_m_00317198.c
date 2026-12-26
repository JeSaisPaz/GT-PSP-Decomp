/* GT PSP EBOOT 0x00317198 - leaf helper */
#include "gen_bulk2_2c_m.h"

u64 gen_2c_m_00317198(GenObj_2c_m_arg0_9a3fff *value)
{
  u64 word;
  gen_callee2_003304e0(gt_u32_from_ptr(value));
  word = value->f_30;
  gen_callee_0033057c(value);
  return word;
}
