/* GT PSP EBOOT 0x00057cc0 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_04_00057cc0(GenObj_front_04_arg0_c0086b *object)
{
  GenObj_front_04_00057cc0_tmp *entry;
  s32 state;
  u32 word;
  entry = GT_LOAD_P(GenObj_front_04_00057cc0_tmp, object->f_0);
  state = entry->f_30;
  word = 0;
  if ((state != 0) && (entry->f_34 < state))
  {
    entry->f_34 = entry->f_34 + 1;
    entry = ((void *) GT_LOAD_P(GenObj_front_04_00057cc0_tmp, object->f_0)) + (GT_LOAD_P(GenObj_front_04_00057cc0_tmp, object->f_0)->f_34 * 8);
    gen_callee_979663_0005abc4(GT_LOAD_P(void, object->f_4), state, entry->f_38, entry->f_3c);
    word = 1;
  }
  return word;
}
