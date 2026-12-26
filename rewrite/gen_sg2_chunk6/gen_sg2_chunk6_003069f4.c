/* GT PSP EBOOT 0x003069f4 - leaf helper */
#include "gen_sg2_chunk6.h"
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

u32 gen_sg2_chunk6_003069f4(GenObj_sg2_chunk6_arg0_cd63f9 *object)
{
  u32 offset;
  u32 word;
  word = 0;
  gen_callee_a875ed_003304e0(((void *) object) + 0x48);
  for (offset = object->f_4; offset != object->f_0; offset = (offset + 1) & 0xf)
  {
    word = ((u32 *) object)[offset + 2];
  }

  gen_callee_bdf83c_0033057c(((void *) object) + 0x48);
  return word;
}
