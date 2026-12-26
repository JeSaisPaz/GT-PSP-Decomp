/* GT PSP EBOOT 0x000998a0 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_000998a0(GenObj_front_08_arg0_6b7bda *object, u32 value2, u32 value3)
{
  u32 offset;
  GenObj_front_08_000998a0_ptr *entry;
  GenObj_front_08_000998a0_tmp2 *entry2;
  entry2 = GT_LOAD_P(GenObj_front_08_000998a0_tmp2, object->f_0);
  gen_callee_a875ed_003304e0(entry2);
  offset = entry2->f_30;
  if (offset < entry2->f_2c)
  {
    entry2->f_30 = offset + 1;
    entry = ((void *) GT_LOAD_P(GenObj_front_08_000998a0_ptr, entry2->f_28)) + (offset * 8);
    entry->f_4 = value3;
    entry->f_0 = value2;
  }
  gen_callee_bdf83c_0033057c(entry2);
  return;
}
