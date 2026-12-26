/* GT PSP EBOOT 0x0006a088 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006a088(GenObj_front_06_arg0_c24d8a *value)
{
  s32 state;
  state = gen_callee_6fce6e_000669a0(value, 5);
  if (state != 0)
  {
    gen_callee_dde52e_0006b884(value->f_70 + 0x14);
    gen_callee_d97943_00066a0c(value, 5);
  }
  gen_callee_f6225a_0006d568(gt_fpu_from_bits(0), gt_fpu_from_bits(0), gt_fpu_from_bits(0), value->f_70_u32);
  return;
}
