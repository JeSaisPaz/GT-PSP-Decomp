/* GT PSP EBOOT 0x002c4dc8 - leaf helper */
#include "r5_up106.h"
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

void r5_up106_002c4dc8(u32 source, GenObj_up106_arg1_d13a7a *input)
{
  (void) source;
  if ((GT_LOAD_P(GenObj_up106_GenObjNest_002c4dc8_1, input->f_4) == 0) || (GT_LOAD_P(GenObj_up106_GenObjNest_002c4dc8_1, input->f_4)->f_0 != 0x58475345))
  {
    return;
  }
  callee_db7314_002cf5c8(gt_ptr_from_u32(*((u32 *) (((u8 *) input) + 0x4))));
  return;
}
