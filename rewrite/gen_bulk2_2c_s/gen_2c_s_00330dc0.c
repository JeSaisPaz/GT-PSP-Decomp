/* GT PSP EBOOT 0x00330dc0 - leaf helper */
#include "gen_bulk2_2c_s.h"

u32 gen_2c_s_00330dc0(void)
{
  s32 state;
  state = gen_callee_00476c58();
  return (u8) (state != 0);
}
