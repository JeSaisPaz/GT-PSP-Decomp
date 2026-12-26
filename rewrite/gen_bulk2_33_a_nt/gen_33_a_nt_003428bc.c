/* GT PSP EBOOT 0x003428bc - leaf helper */
#include "gen_bulk2_33_a_nt.h"

u32 gen_33_a_nt_003428bc(GenObj_33_a_nt_arg0_00874b *value)
{
  s32 state;
  gen_callee_00342880(value);
  state = gen_callee_00476ed0(gen_code_00342868, value);
  if ((-1) < state)
  {
    value->f_4898 = state;
  }
  return (u8) ((-1) < state);
}
