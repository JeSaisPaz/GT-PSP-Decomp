/* GT PSP EBOOT 0x00094ff8 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_00094ff8(GenObj_front_08_arg0_d03d33 *value, u32 value2)
{
  GenObj_front_08_00094ff8_ptr *entry;
  s32 state;
  if ((value->f_c != 0) && ((entry = gen_callee_3ab029_000f4d58(value->f_c, value2), entry != 0)))
  {
    state = GT_LOAD_FN(GenVfn_00094ff8_1, GT_LOAD_P(GenVt_00094ff8_ptr, entry->f_0)->f_38)(entry);
    if (state != 0)
    {
      return 2;
    }
    state = GT_LOAD_FN(GenVfn_00094ff8_1, GT_LOAD_P(GenVt_00094ff8_ptr, entry->f_0)->f_60)(entry);
    if (state != 0)
    {
      return 1;
    }
    if (((s8) entry->f_8) != '\0')
    {
      return 1;
    }
    state = GT_LOAD_FN(GenVfn_00094ff8_1, GT_LOAD_P(GenVt_00094ff8_ptr, entry->f_0)->f_74)(entry);
    if (state != 0)
    {
      return 1;
    }
  }
  return 0;
}
