/* GT PSP EBOOT 0x00334a14 - leaf helper */
#include "gen_bulk2_2c_t.h"

s32 gen_2c_t_00334a14(void *value)
{
  s32 state;
  do
  {
    state = gen_callee_00334938(value);
  }
  while ((state == 0xb) || ((state == 9) || ((state == 0xd) || ((state == 10) || ((state == 0x20) || (state == 0xc))))));
  return state;
}
