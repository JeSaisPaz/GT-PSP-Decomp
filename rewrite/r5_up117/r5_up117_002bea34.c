/* GT PSP EBOOT 0x002bea34 - leaf helper */
#include "r5_up117.h"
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

u32 r5_up117_002bea34(float source_f, void *input, float *source_object)
{
  u32 source = gt_fpu_bits(source_f);
  s32 status;
  float fvalue;
  *source_object = gt_fpu_from_bits(source);
  status = callee_0603bf_002be87c(input);
  if (status == 3)
  {
    fvalue = callee_002be8e8(input);
    *source_object = fvalue;
  }
  return (u8) (status == 3);
}
