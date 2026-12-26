/* GT PSP EBOOT 0x0028ea18 - leaf helper */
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

void r5_up39_0028ea18(GenObj_up39_arg0_d2a449 *value)
{
  GenObj_up39_0028ea18_tmp *entry;
  s32 offset;
  offset = 0;
  entry = ((void *) value) + 0x30;
  gen_callee_e9dace_00279398(value);
  do
  {
    offset = offset + 1;
    if (entry->f_c != 0)
    {
      gen_callee_d11711_00257930(GT_LOAD_P(void, entry->f_c_ptr));
    }
    entry->f_c_u32 = 0;
    entry = ((void *) entry) + 4;
  }
  while (offset != 0x1a);
  if (value->f_38 == 0)
  {
    value->f_38_u32 = 0;
  }
  else
  {
    gen_callee_b4aba7_00257930(value->f_38);
    value->f_38_u32 = 0;
  }
  return;
}
