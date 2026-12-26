/* GT PSP EBOOT 0x0000ab34 - leaf helper */
#include "gen_front_00.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_0000ab34(float fvalue, float fvalue2, float fvalue3, GenObj_front_arg3_be8045 *value4)
{
  s32 state;
  GenObj_front_0000ab34_tmp2 *entry;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
  entry = GT_LOAD_P(GenObj_front_0000ab34_tmp2, value4->f_38);
  if (entry == 0)
  {
    return;
  }
  fvalue2 = fvalue2 / fvalue3;
  fvalue = fvalue / fvalue3;
  state = gen_callee2_001d9c94(entry);
  if (state != 10)
  {
    entry->f_e8 = 6;
    gen_callee2_001da054(entry, 10);
    gen_callee2_001da1bc(entry, 10);
    gen_callee_001d8cd0(entry, 10);
    entry->f_140 = entry->f_140 | 0x60;
    gen_callee3_001d6ea0(1.0f, 4.0f, 80.0f, 4.0f, entry, 0);
    gen_callee3_001d7078(0, 0, 2.5f, 1.0f, entry, 0);
    gen_callee_001d7204(entry, 1, value4->f_23c + 0xa0);
    gen_callee3_001d6ea0(1.0f, 4.0f, 0, 4.0f, entry, 2);
    gen_callee3_001d7078(0, 0, 0, 1.0f, entry, 2);
    gen_callee_001d7204(entry, 3, value4->f_23c + 0x40);
    gen_callee3_001d6ea0(1.0f, 4.0f, 0, 4.0f, entry, 4);
    gen_callee3_001d7078(0, 0, 0, 1.0f, entry, 4);
    gen_callee_001d7204(entry, 5, value4->f_23c + 0x80);
    gen_callee3_001d6ea0(2.0f, 2.0f, 80.0f, 1.0f, entry, 6);
    gen_callee3_001d7078(0, 0, 2.5f, 1.0f, entry, 6);
    gen_callee_001d7204(entry, 7, value4->f_23c + 0x40);
    gen_callee3_001d6ea0(1.0f, 9.0f, 80.0f, 1.0f, entry, 8);
    gen_callee3_001d7078(0, 0, 2.5f, 1.0f, entry, 8);
    gen_callee_001d7204(entry, 9, value4->f_23c + 0x80);
  }
  fvalue5 = fvalue2;
  if (!((fvalue2) < (fvalue)))
  {
    fvalue5 = fvalue;
  }
  fvalue7 = 80.0f;
  fvalue4 = (fvalue * 80.0f) + 1.0f;
  fvalue = fvalue * 2.5f;
  gen_callee4_001d6f14(fvalue4, gt_fpu_from_bits(0x40800000), gt_fpu_from_bits(0x42a20000), gt_fpu_from_bits(0x41000000), entry, 0);
  fvalue6 = (fvalue5 * 80.0f) + 1.0f;
  gen_callee4_001d70ec(fvalue, gt_fpu_from_bits(0), gt_fpu_from_bits(0x40200000), gt_fpu_from_bits(0x3f800000), entry, 0);
  gen_callee5_001d6f14(fvalue6, gt_fpu_from_bits(0x40800000), fvalue4, gt_fpu_from_bits(0x41000000), entry, 2);
  gen_callee5_001d70ec((fvalue5 * 2.5f), gt_fpu_from_bits(0), fvalue, gt_fpu_from_bits(0x3f800000), entry, 2);
  gen_callee6_001d6f14(gt_fpu_from_bits(0x3f800000), gt_fpu_from_bits(0x40800000), fvalue6, gt_fpu_from_bits(0x41000000), entry, 4);
  fvalue8 = fvalue2 * fvalue7;
  gen_callee6_001d70ec(gt_fpu_from_bits(0), gt_fpu_from_bits(0), (fvalue5 * 2.5f), gt_fpu_from_bits(0x3f800000), entry, 4);
  gen_callee4_001d6f14((fvalue8 + 2.0f), gt_fpu_from_bits(0x40000000), gt_fpu_from_bits(0x42a40000), gt_fpu_from_bits(0x40400000), entry, 6);
  gen_callee4_001d70ec((fvalue2 * 2.5f), gt_fpu_from_bits(0), gt_fpu_from_bits(0x40200000), gt_fpu_from_bits(0x3f800000), entry, 6);
  return;
}
