/* GT PSP EBOOT 0x002c393c - leaf helper */
#include "r5_up105.h"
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

u32 r5_up105_002c393c(GenObj_up105_arg0_f5821d *source, s32 input)
{
  callee_00330888(((void *) source) + 8);
  input = source->f_5a8 + input;
  if (source->f_5b4 <= input)
  {
    input = input - (source->f_5b4 + source->f_5b0);
    source->f_5b8 = source->f_5b8 + 1;
  }
  source->f_5a8 = input;
  return callee_fc257e_00330b24(((void *) source) + 8);
}
