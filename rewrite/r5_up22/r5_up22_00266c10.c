/* GT PSP EBOOT 0x00266c10 - leaf helper */
#include "r5_up22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void *r5_up22_00266c10(void *value, s32 value2)
{
  GenFrame_00266c10 frame;
  GenObj_up22_00266c10_ptr *entry;
  entry = gen_callee_583cf8_00257c20(0x18, 4);
  gen_callee_d357c2_00272acc(entry);
  GT_STORE_P(entry->f_0 , gen_tbl_004b2b88);
  gen_callee_5943f9_0026572c(((void *) entry) + 0x14, value2 + 0x14);
  GT_STORE_P(frame.f_30 , entry);
  gen_callee_062420_00272ab4(frame.f_2c, &frame.f_30);
  gen_callee_fdebd6_00272abc(value, frame.f_2c);
  gen_callee_3403e7_002579ec(frame.f_2c);
  return value;
}
