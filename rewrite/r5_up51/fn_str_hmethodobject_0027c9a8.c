/* GT PSP EBOOT 0x0027c9a8 - leaf helper */
#include "r5_up51.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 fn_str_hmethodobject_0027c9a8(GenObj_up51_arg0_23e5b5 *value, GenObj_up51_arg1_513b59 *object2)
{
  u32 word;
  GenObj_up51_arg0_23e5b5 *entry;
  entry = GT_LOAD_P(GenObj_up51_arg0_23e5b5, object2->f_0);
  if (entry == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004ad538);
  }
  word = 1;
  if (value->f_14 == entry->f_14)
  {
    entry = GT_LOAD_P(GenObj_up51_arg0_23e5b5, object2->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004ad538);
    }
    word = 0;
    if (value->f_18 != entry->f_18)
    {
      word = 1;
    }
  }
  return word;
}
