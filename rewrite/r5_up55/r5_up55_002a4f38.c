/* GT PSP EBOOT 0x002a4f38 - leaf helper */
#include "r5_up55.h"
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

u32 r5_up55_002a4f38(GenObj_up55_arg0_9266ff *source)
{
  s32 status;
  s32 index;
  status = source->f_4;
  if (status == 0)
  {
    callee_00257b7c(gen_str_004af0b0);
  }
  index = callee_0026dc1c(status);
  return gen_arru32_004fb7d8[index];
}
