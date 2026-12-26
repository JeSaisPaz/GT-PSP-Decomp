/* GT PSP EBOOT 0x002aa288 - leaf helper */
#include "r5_up59.h"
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

void r5_up59_002aa288(GenObj_up59_arg0_ea9a9b *source)
{
  callee_00426e10(((void *) source) + 0x24, source->f_2c);
  GT_STORE_P(source->f_34_ptr2 , ((void *) source) + 0x28);
  source->f_38 = 0;
  GT_STORE_P(source->f_30_ptr2 , ((void *) source) + 0x28);
  source->f_2c = 0;
  return;
}
