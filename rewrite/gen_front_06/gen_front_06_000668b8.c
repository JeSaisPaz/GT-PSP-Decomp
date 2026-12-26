/* GT PSP EBOOT 0x000668b8 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000668b8(GenObj_front_06_arg0_b353b7 *value, s32 value2, u32 value3)
{
  GenObj_front_06_000668b8_ptr *entry;
  s32 offset;
  offset = 0;
  *((u32 *) (((void *) (((void *) value) + (value2 * 4))) + 0x10)) = value3;
  entry = GT_LOAD_P(GenObj_front_06_000668b8_ptr, value->f_24);
  while (1)
  {
    offset = offset + 1;
    if (entry != 0)
    {
      GT_LOAD_FN(GenVfn_000668b8_1, GT_LOAD_P(GenVt_000668b8_ptr, entry->f_0)->f_14)(entry, value2, value3);
    }
    if (offset == 8)
      break;
    entry = GT_LOAD_P(GenObj_front_06_000668b8_ptr, value->f_28);
    value = ((void *) value) + 4;
  }

  return;
}
