/* GT PSP EBOOT 0x002a5070 - leaf helper */
#include "r5_up55.h"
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

u32 r5_up55_002a5070(float source_f, GenObj_up55_arg1_9266ff *input)
{
  u32 source = gt_fpu_bits(source_f);
  s32 status;
  status = input->f_4;
  if (status == 0)
  {
    callee_00257b7c(gen_str_004af0b0);
  }
  return callee_0042d394(gt_fpu_from_bits(source), status);
}
