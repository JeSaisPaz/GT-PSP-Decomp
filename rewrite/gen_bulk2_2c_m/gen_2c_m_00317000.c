/* GT PSP EBOOT 0x00317000 - leaf helper */
#include "gen_bulk2_2c_m.h"

u64 gen_2c_m_00317000(GenObj_2c_m_arg0_888834 *value)
{
  u32 state;
  s32 word;
  s32 offset;
  s32 offset2;
  u64 result;
  gen_callee2_003304e0(gt_u32_from_ptr(value));
  offset = value->f_28;
  offset2 = value->f_2c;
  gen_callee_0033057c(value);
  state = 0;
  word = 0;
  if ((offset != 0) || (offset2 != 0))
  {
    result = gen_callee_0032a05c();
    state = ((u32) result) - offset;
    word = (((s32) (((u64) result) >> 0x20)) - offset2) - ((u32) (((u32) result) < state));
  }
  return (((u64) word) << 32) | ((u32) state);
}
