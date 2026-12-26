/* GT PSP EBOOT 0x0008fb80 - leaf helper */
#include "gen_sg2_b5.h"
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

u8 *gen_sg2_b5_0008fb80(u32 value, s32 value2)
{
  u8 *handle;
  (void) value;
  handle = 0;
  if (((-1) < value2) && (value2 < 0xb))
  {
    handle = (void *) GT_LOAD_P(u8, gen_tbl_004d9054[value2]);
  }
  return handle;
}
