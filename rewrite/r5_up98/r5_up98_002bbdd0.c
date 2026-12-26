/* GT PSP EBOOT 0x002bbdd0 - leaf helper */
#include "r5_up98.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

u32 r5_up98_002bbdd0(GenObj_up98_arg0_7482c5 *value, GenObj_up98_arg1_339e38 *value2)
{
  GenObj_up98_002bbdd0_tmp *entry;
  gen_callee_a875ed_003304e0(((void *) value) + 0xc);
  entry = GT_LOAD_P(GenObj_up98_002bbdd0_tmp, value->f_4);
  if ((entry != 0) && (entry->f_10 <= value2->f_10))
  {
    for (entry = GT_LOAD_P(GenObj_up98_002bbdd0_tmp, entry->f_8); (entry != 0) && (entry->f_10 <= value2->f_10); entry = GT_LOAD_P(GenObj_up98_002bbdd0_tmp, entry->f_8))
    {
    }

  }
  gen_callee_9b2d4b_0031ba04(value, entry, value2);
  return gen_callee_bdf83c_0033057c(((void *) value) + 0xc);
}
