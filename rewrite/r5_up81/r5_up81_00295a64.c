/* GT PSP EBOOT 0x00295a64 - leaf helper */
#include "r5_up81.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up81_00295a64(GenObj_up81_arg0_e41989 *source)
{
  callee_00273ff8(source);
  if (source->f_20 == '\0')
  {
    source->f_20 = 1;
    callee_34509d_00381798(&source->f_14, GT_LOAD_P(u32, source->f_14), GT_LOAD_P(u32, source->f_18));
    return;
  }
  return;
}
