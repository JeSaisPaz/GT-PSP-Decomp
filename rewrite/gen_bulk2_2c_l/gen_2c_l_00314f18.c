/* GT PSP EBOOT 0x00314f18 - leaf helper */
#include "gen_bulk2_2c_l.h"

GenObj_2c_l_00314f18_ptr *gen_2c_l_00314f18(s32 value)
{
  GenObj_2c_l_00314f18_ptr *entry;
  s32 *handle;
  s32 state;
  handle = GT_LOAD_P(void, gen_ptr_005648fc);
  while (1)
  {
    entry = (void *) handle;
    if (entry == 0)
    {
      return 0;
    }
    state = GT_LOAD_FN(GenVfn_00314f18_1, GT_LOAD_P(GenVt_00314f18_ptr, entry->f_0)->f_14)(entry);
    if (value == state)
      break;
    handle = 0;
    if (entry != 0)
    {
      handle = GT_LOAD_P(void, entry->f_4);
    }
  }

  if (entry == 0)
  {
    return 0;
  }
  return entry;
}
