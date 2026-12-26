/* GT PSP EBOOT 0x002d0f1c - leaf helper */
#include "gen_bulk2_2c_a.h"

void gen_2c_a_002d0f1c(s32 value)
{
  s32 state;
  gen_u8_004fbec5 = (u8) value;
  gen_callee2_002d04b4(gen_arru8_004fbe40);
  state = gen_callee_002b583c();
  if (state == *((s32 *) (((void *) gen_arru8_0053c4e4) + (value * 0x44))))
  {
    return;
  }
  gen_callee_002b5894(*((s32 *) (((void *) gen_arru8_0053c4e4) + (value * 0x44))));
  return;
}
