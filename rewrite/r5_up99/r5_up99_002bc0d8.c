/* GT PSP EBOOT 0x002bc0d8 - leaf helper */
#include "r5_up99.h"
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

u32 r5_up99_002bc0d8(GenObj_up99_arg0_e6173c *value)
{
  void *handle;
  handle = ((void *) value) + 4;
  gen_callee_209f0e_00330888(handle);
  if (value->f_5c != '\0')
  {
    gen_callee_01f7a3_00330b2c(handle);
  }
  return gen_callee_a00204_00330b24(handle);
}
