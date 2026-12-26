/* GT PSP EBOOT 0x0022f1d4 - leaf helper */
#include "gen_sg2_b6.h"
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

u8 *gen_sg2_b6_0022f1d4(GenObj_sg2_b6_arg0_24d604 *value)
{
  s32 index;
  s32 offset;
  offset = value->f_16 - 1;
  index = 0;
  if ((-1) < offset)
  {
    index = offset + (((((offset / 6) + (offset >> 0x1f)) >> 1) - (offset >> 0x1f)) * (-0xc));
  }
  return (void *) GT_LOAD_P(u8, gen_tbl_004dacfc[index]);
}
