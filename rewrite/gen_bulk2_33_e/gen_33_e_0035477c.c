/* GT PSP EBOOT 0x0035477c - leaf helper */
#include "gen_bulk2_33_e.h"

void gen_33_e_0035477c(float fvalue, u32 value2)
{
  s32 state;
  state = (s32) (fvalue * gen_data_004b21dc);
  if (state < 0)
  {
    state = 0;
  }
  if (0xff < state)
  {
    state = 0xff;
  }
  gen_callee_00354744(value2, state, 0xff);
  return;
}
