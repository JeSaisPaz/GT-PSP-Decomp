/* GT PSP EBOOT 0x0000a6ec - leaf helper */
#include "gen_front_00.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_0000a6ec(float fvalue, float fvalue2, float fvalue3, GenObj_front_arg3_bcb527 *value4)
{
  s32 state;
  GenObj_front_0000a6ec_tmp2 *entry;
  float fvalue4;
  float fvalue5;
  u32 result;
  u32 result2;
  float fvalue6;
  float fvalue7;
  u32 result3;
  float fvalue8;
  entry = GT_LOAD_P(GenObj_front_0000a6ec_tmp2, value4->f_24);
  if (entry == 0)
  {
    return;
  }
  state = gen_callee2_001d9c94(entry);
  if (state != 10)
  {
    entry->f_e8 = 6;
    gen_callee_001d8cd0(entry, 10);
    gen_callee2_001da054(entry, 10);
    gen_callee2_001da1bc(entry, 10);
    gen_callee3_001d6ea0(2.0f, 0, 21.0f, 25.0f, entry, 0);
    gen_callee3_001d7078(0, 0, 1.0f, 1.0f, entry, 0);
    gen_callee_001d7204(entry, 1, value4->f_23c + 0xa0);
    gen_callee3_001d6ea0(17.0f, 0, 22.0f, 25.0f, entry, 2);
    gen_callee3_001d7078(0, 0, 1.0f, 1.0f, entry, 2);
    gen_callee_001d7204(entry, 3, value4->f_23c + 0xa0);
    gen_callee3_001d6ea0(2.0f, 0, 21.0f, 25.0f, entry, 4);
    gen_callee3_001d7078(0, 0, 1.0f, 1.0f, entry, 4);
    gen_callee_001d7204(entry, 5, value4->f_23c + 0x40);
    gen_callee3_001d6ea0(17.0f, 0, 22.0f, 25.0f, entry, 6);
    gen_callee3_001d7078(0, 0, 1.0f, 1.0f, entry, 6);
    gen_callee_001d7204(entry, 7, value4->f_23c + 0x40);
    gen_callee3_001d6ea0(17.0f, 0, 22.0f, 25.0f, entry, 8);
    gen_callee3_001d7078(0, 0, 1.0f, 1.0f, entry, 8);
    gen_callee_001d7204(entry, 9, value4->f_23c + 0x80);
  }
  fvalue = 1.0f - fvalue;
  result = 0x41c80000;
  fvalue4 = fvalue * 25.0f;
  gen_callee_001d6f14(gt_fpu_from_bits(0x40000000), gt_fpu_from_bits(0), gt_fpu_from_bits(0x41a80000), fvalue4, entry, 0);
  gen_callee_001d70ec(gt_fpu_from_bits(0), gt_fpu_from_bits(0), gt_fpu_from_bits(0x3f800000), fvalue, entry, 0);
  gen_callee2_001d6f14(gt_fpu_from_bits(0x40000000), (fvalue4 + 0.0f), gt_fpu_from_bits(0x41a80000), gt_fpu_from_bits(result), entry, 4);
  gen_callee2_001d70ec(gt_fpu_from_bits(0), fvalue, gt_fpu_from_bits(0x3f800000), gt_fpu_from_bits(0x3f800000), entry, 4);
  fvalue8 = 1.0f - fvalue3;
  if (fvalue2 < fvalue3)
  {
    fvalue7 = fvalue8;
  }
  else
  {
    fvalue7 = 1.0f - fvalue2;
  }
  result2 = 0x41c80000;
  result3 = 0;
  fvalue6 = (fvalue7 * 25.0f) + 0.0f;
  fvalue5 = (fvalue8 * 25.0f) + 0.0f;
  gen_callee_001d6f14(gt_fpu_from_bits(0x41880000), gt_fpu_from_bits(0), gt_fpu_from_bits(0x421c0000), fvalue6, entry, 2);
  gen_callee_001d70ec(gt_fpu_from_bits(result3), gt_fpu_from_bits(result3), gt_fpu_from_bits(0x3f800000), fvalue7, entry, 2);
  gen_callee3_001d6f14(gt_fpu_from_bits(0x41880000), fvalue6, gt_fpu_from_bits(0x421c0000), fvalue5, entry, 6);
  gen_callee3_001d70ec(gt_fpu_from_bits(result3), fvalue7, gt_fpu_from_bits(0x3f800000), fvalue8, entry, 6);
  gen_callee2_001d6f14(gt_fpu_from_bits(0x41880000), fvalue5, gt_fpu_from_bits(0x421c0000), gt_fpu_from_bits(result2), entry, 8);
  gen_callee2_001d70ec(gt_fpu_from_bits(result3), fvalue8, gt_fpu_from_bits(0x3f800000), gt_fpu_from_bits(0x3f800000), entry, 8);
  return;
}
