/* GT PSP EBOOT 0x003197bc - leaf helper */
#include "gen_bulk2_2c_n.h"

u32 gen_2c_n_003197bc(u32 value)
{
  s32 *handle;
  s32 state;
  handle = gen_callee_00319eb4(gen_arru8_00564a94, value);
  state = 0;
  if (handle != 0)
  {
    state = *handle;
  }
  return (u8) (state != 0);
}
