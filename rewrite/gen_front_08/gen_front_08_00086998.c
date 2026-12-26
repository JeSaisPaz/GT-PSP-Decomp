/* GT PSP EBOOT 0x00086998 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_00086998(GenObj_front_08_arg0_181f32 *value, s32 value2)
{
  s32 state;
  state = -1;
  if (value->f_1c35 == '\0')
  {
    state = 0x481907ff;
  }
  return (u8) (state != value2);
}
