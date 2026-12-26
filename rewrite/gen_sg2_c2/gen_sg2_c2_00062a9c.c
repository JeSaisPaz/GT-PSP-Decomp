/* GT PSP EBOOT 0x00062a9c - leaf helper */
#include "gen_sg2_c2.h"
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

u8 *gen_sg2_c2_00062a9c(GenObj_sg2_c2_arg0_5bbb8e *object)
{
  u8 *handle;
  handle = (void *) (((u8 *) GT_LOAD_P(GenObj_sg2_c2_GenObjNest_00062a9c_1, object->f_0)) + 0x45d4);
  if (GT_LOAD_P(GenObj_sg2_c2_GenObjNest_00062a9c_1, object->f_0)->f_5ac == 0)
  {
    handle = 0;
  }
  return handle;
}
