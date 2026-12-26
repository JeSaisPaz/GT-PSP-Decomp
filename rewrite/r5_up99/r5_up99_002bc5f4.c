/* GT PSP EBOOT 0x002bc5f4 - leaf helper */
#include "r5_up99.h"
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

void r5_up99_002bc5f4(GenObj_up99_arg0_68fcf5 *value)
{
  GenObj_up99_002bc5f4_tmp *entry;
  entry = GT_LOAD_P(GenObj_up99_002bc5f4_tmp, value->f_8);
  if (entry != 0)
  {
    entry->f_6c = 0;
    entry->f_78 = 0;
    entry->f_74 = 0;
    entry->f_70 = 0;
  }
  return;
}
