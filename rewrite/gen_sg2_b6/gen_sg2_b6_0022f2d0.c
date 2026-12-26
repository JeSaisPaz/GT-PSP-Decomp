/* GT PSP EBOOT 0x0022f2d0 - leaf helper */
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

u8 *gen_sg2_b6_0022f2d0(s32 value)
{
  s32 offset;
  offset = gen_callee_74bb5b_0031740c(value + 0x14);
  return (void *) GT_LOAD_P(u8, gen_tbl_004dad2c[GenSrem(offset + 2, 7)]);
}
