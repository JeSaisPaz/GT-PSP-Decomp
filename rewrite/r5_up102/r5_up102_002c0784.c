/* GT PSP EBOOT 0x002c0784 - leaf helper */
#include "r5_up102.h"
#include "../include/gt_fpu.h"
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

void r5_up102_002c0784(float value_f, u32 value2, GenObj_up102_arg2_451014 *value3)
{
  u32 value = gt_fpu_bits(value_f);
  (void) value2;
  if (value3 != 0)
  {
    value3->f_2598 = value;
  }
  return;
}
