/* GT PSP EBOOT 0x003e1768 - leaf helper */
#include "gen_bulk2_3d_retry.h"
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

void gen_3d_retry_003e1768(float value_f, GenObj_3d_retry_arg1_9d0ded *value2)
{
  u32 value = gt_fpu_bits(value_f);
  value2->f_110 = 0xffffffff;
  value2->f_10c = value;
  return;
}
