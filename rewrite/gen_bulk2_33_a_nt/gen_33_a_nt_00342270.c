/* GT PSP EBOOT 0x00342270 - leaf helper */
#include "gen_bulk2_33_a_nt.h"

u64 gen_33_a_nt_00342270(GenObj_33_a_nt_arg0_95606e *value)
{
  u32 state;
  u64 result;
  result = gen_callee_0032a05c();
  state = ((u32) result) - value->f_4890;
  return gen_callee_0036b518(state, (((s32) (((u64) result) >> 0x20)) - value->f_4894) - ((u32) (((u32) result) < state)), 1000, 0);
}
