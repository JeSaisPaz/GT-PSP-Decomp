/* GT PSP EBOOT 0x0008d8f8 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0008d8f8(GenObj_front_08_arg0_05b635 *value)
{
  s32 word;
  s32 state;
  void *handle;
  u32 result;
  GenObj_front_08_0008d8f8_tmp5 *entry;
  state = GT_LOAD_P(GenObj_front_08_GenObjNest_0008d8f8_1, value->f_4)->f_628;
  if (state != 0)
  {
    state = gen_callee_405d7f_000caf70(state);
    if ((*((s32 *) (((void *) (((void *) value) + (value->f_74 * 4))) + 0x5c))) <= state)
    {
      word = value->f_70;
      result = value->f_18;
      handle = GT_LOAD_P(GenObj_front_08_GenObjNest_0008d8f8_1, value->f_4);
      entry = ((void *) value) + (word * 4);
      value->f_70 = value->f_74;
      value->f_74 = word;
      entry->f_5c = state;
      handle = gen_callee_1dad05_000db160(handle, result);
      GT_STORE_P(entry->f_50_ptr1 , handle);
    }
  }
  return 0;
}
