/* GT PSP EBOOT 0x0028f4c4 - leaf helper */
#include "r5_up39.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up39_0028f4c4(GenObj_up39_arg0_75aa61 *value)
{
  GenObj_up39_0028f4c4_tmp *entry;
  entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_up39_0028f4c4_tmp, value->f_4)->f_30_ptr);
  if (entry == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004ae04c);
  }
  return entry->f_30;
}
