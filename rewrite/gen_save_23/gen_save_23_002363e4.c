/* GT PSP EBOOT 0x002363e4 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_002363e4(GenObj_save_23_arg1_bbf1f3 *music, u32 name, float seconds)
{
  u32 result;
  if ((music->f_14 != 0) && (music->f_18 == 0))
  {
    result = gen_callee_19760b_002b89d0((u32) music->f_14, name, music->f_1c, music->f_24, seconds, music->f_20);
    music->f_18_u32 = result;
    music->f_2c = 0;
  }
  return;
}
