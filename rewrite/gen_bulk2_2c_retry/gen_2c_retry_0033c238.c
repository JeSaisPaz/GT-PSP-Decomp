/* GT PSP EBOOT 0x0033c238 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_2c_retry_0033c238(GenObj_2c_retry_arg0_c5e04f *object)
{
  u8 word;
  s32 state;
  s32 state2;
  state = GT_LOAD_FN(GenVfn_0033c238_1, GT_LOAD_P(GenVt_0033c238_object, object->f_0)->f_94)(object);
  if (state == (-1))
  {
    word = object->f_ba;
  }
  else
  {
    state = GT_LOAD_FN(GenVfn_0033c238_1, GT_LOAD_P(GenVt_0033c238_object, object->f_0)->f_94)(object);
    state2 = GT_LOAD_FN(GenVfn_0033c238_1, GT_LOAD_P(GenVt_0033c238_object, object->f_0)->f_90)(object);
    word = state == state2;
  }
  return (u8) (word);
}
