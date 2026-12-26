/* GT PSP EBOOT 0x00355508 - leaf helper */
#include "gen_bulk2_33_e.h"

void gen_33_e_00355508(GenObj_33_e_arg0_2cb385 *value)
{
  u16 word;
  word = value->f_ff8;
  value->f_ff8 = word & 0xfff8;
  if ((word & 1) != 0)
  {
    gen_callee_00355210(value, 0x3a, GT_LOAD_P(void, value->f_fe0));
  }
  if ((word & 2) != 0)
  {
    gen_callee_00355194(value, 0x3e, GT_LOAD_P(void, value->f_fe4));
  }
  if ((word & 4) == 0)
  {
    return;
  }
  gen_callee_00355210(value, 0x40, GT_LOAD_P(void, value->f_fe8));
  return;
}
