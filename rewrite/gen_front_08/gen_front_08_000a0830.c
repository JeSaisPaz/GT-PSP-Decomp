/* GT PSP EBOOT 0x000a0830 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_000a0830(s32 value, s32 value2)
{
  GenObj_front_08_000a0830_tmp *entry;
  GenObj_front_08_000a0830_fval *entry2;
  entry = gen_callee_9800ca_000a66d8(value + 0x270);
  if (entry != 0)
  {
    if (entry->f_40 <= value2)
    {
      return 0;
    }
    entry2 = ((void *) GT_LOAD_P(GenObj_front_08_000a0830_fval, entry->f_44)) + (value2 * 0x20);
    if (entry2->f_0 != 0.0f)
    {
      return 1;
    }
    if (entry2->f_4 != 0.0f)
    {
      return 1;
    }
    if (entry2->f_8 != 0.0f)
    {
      return 1;
    }
  }
  return 0;
}
