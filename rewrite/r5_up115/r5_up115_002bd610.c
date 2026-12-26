/* GT PSP EBOOT 0x002bd610 - leaf helper */
#include "r5_up115.h"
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

void r5_up115_002bd610(GenObj_up115_arg0_776027 *source, u32 input)
{
  if ((source->f_3e & 1) != 0)
  {
    if (input < GT_LOAD_P(GenObj_up115_GenObjNest_002bd610_1, source->f_30)->f_10)
    {
      callee_be6732_002be2f4(source->f_38, (GenObj_up115_GenObjNest_002bd610_1 *) (((u8 *) GT_LOAD_P(GenObj_up115_GenObjNest_002bd610_1, source->f_30)) + (*((s32 *) ((void *) (((u8 *) GT_LOAD_P(void, source->f_34)) + (input * 4)))))));
      return;
    }
  }
  return;
}
