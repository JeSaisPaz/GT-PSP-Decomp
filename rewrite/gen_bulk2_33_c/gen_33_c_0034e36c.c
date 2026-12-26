/* GT PSP EBOOT 0x0034e36c - leaf helper */
#include "gen_bulk2_33_c.h"
#include "../include/gt_div.h"

void gen_33_c_0034e36c(u32 value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, u32 value7, s32 value8)
{
  u32 result;
  (void) value7;
  result = gen_callee_0034e320(value3);
  gen_callee_0034e308(value, value4, value2, value3, gt_udiv((u32) value8 << 3, result));
  gen_callee_00350730(value, value4, value5, value6);
  return;
}
