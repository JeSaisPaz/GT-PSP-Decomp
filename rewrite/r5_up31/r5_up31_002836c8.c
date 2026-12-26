/* GT PSP EBOOT 0x002836c8 - leaf helper */
#include "r5_up31.h"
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

void r5_up31_002836c8(float value_f, GenObj_up31_arg1_6b3770 *object2)
{
  u32 value = gt_fpu_bits(value_f);
  gen_callee_d357c2_00272acc(object2);
  object2->f_14 = value;
  GT_STORE_P(object2->f_0 , gen_tbl_004b7f20);
  return;
}
