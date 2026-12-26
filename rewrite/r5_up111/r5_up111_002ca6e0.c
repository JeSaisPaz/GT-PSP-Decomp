/* GT PSP EBOOT 0x002ca6e0 - leaf helper */
#include "r5_up111.h"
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

void r5_up111_002ca6e0(GenObj_up111_arg0_c58b94 *source)
{
  s32 status;
  status = source->f_300;
  source->f_300_u32 = 0;
  if (status == 0)
  {
    return;
  }
  callee_a875ed_003304e0(((void *) source) + 0x164);
  source->f_305 = 0;
  source->f_306 = 1;
  callee_bdf83c_0033057c(((void *) source) + 0x164);
  callee_0031799c(status);
  return;
}
