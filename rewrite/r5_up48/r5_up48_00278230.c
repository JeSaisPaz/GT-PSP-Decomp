/* GT PSP EBOOT 0x00278230 - leaf helper */
#include "r5_up48.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

GenObj_up48_00278230_tmp *r5_up48_00278230(GenObj_up48_arg0_ac1295 *value)
{
  GenObj_up48_00278230_tmp *entry;
  gen_callee_a875ed_003304e0(gen_arru8_004fb450);
  entry = GT_LOAD_P(GenObj_up48_00278230_tmp, value->f_1c);
  if ((entry == 0) || (entry->f_4 == 0))
  {
    entry = 0;
  }
  gen_callee_bdf83c_0033057c(gen_arru8_004fb450);
  return entry;
}
