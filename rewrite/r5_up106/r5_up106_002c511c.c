/* GT PSP EBOOT 0x002c511c - leaf helper */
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

void r5_up106_002c511c(float source, float input, u32 unused, GenObj_up106_arg3_6b3e08 *target)
{
  GenObj_up106_002c511c_tmp *node;
  (void) unused;
  node = GT_LOAD_P(GenObj_up106_002c511c_tmp, target->f_4);
  node->f_3c = gt_fpu_bits(input);
  node->f_38 = gt_fpu_bits(source);
  return;
}
