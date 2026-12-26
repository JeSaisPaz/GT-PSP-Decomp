/* GT PSP EBOOT 0x000953a0 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_000953a0(GenObj_front_08_arg0_d03d33 *value, u32 value2)
{
  GenObj_front_08_000953a0_tmp *entry;
  if (((value->f_c == 0) || ((entry = gen_callee_3ab029_000f4d58(value->f_c, value2), entry == 0))) || (entry->f_9 == '\0'))
  {
    return 0;
  }
  return 1;
}
