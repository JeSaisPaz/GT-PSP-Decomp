/* GT PSP EBOOT 0x0031353c - leaf helper */
#include "gen_bulk2_2c_k.h"

u8 *gen_2c_k_0031353c(void)
{
  s32 state;
  u8 *handle;
  handle = gen_arru8_0055d12c;
  state = gen_callee_0031415c(gen_arru8_0055d12c);
  if (state == 0)
  {
    handle = 0;
  }
  return handle;
}
