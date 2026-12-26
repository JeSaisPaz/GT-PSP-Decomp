/* GT PSP EBOOT 0x000a976c - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000a976c_op(GenObj_rem_arg0_7c6eee *value)
{
  GenObj_rem_000a976c_tmp *entry;
  GenObj_rem_000a976c_ptr *entry2;
  GenObj_rem_000a976c_tmp2 *entry3;
  u32 offset;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
  offset = 0;
  fvalue7 = 1.0f;
  fvalue8 = 0.0f;
  fvalue3 = GenMulF(value->f_424, 0.5f);
  fvalue4 = GenMulF(value->f_428, value->f_420);
  fvalue = GenMulF(value->f_41c, value->f_428);
  fvalue5 = GenNegF(value->f_420);
  fvalue6 = GenSubF(fvalue4, value->f_420);
  fvalue2 = GenSubF(value->f_41c, fvalue);
  value->f_68 = fvalue2;
  value->f_a8 = GenSubF(fvalue3, fvalue);
  value->f_ac = value->f_41c;
  value->f_ec = GenSubF(fvalue, fvalue3);
  value->f_f0 = value->f_41c;
  value->f_134 = fvalue2;
  value->f_174 = GenNegF(fvalue3);
  value->f_178 = fvalue6;
  value->f_1b8 = GenSubF(fvalue4, fvalue3);
  value->f_1bc = fvalue5;
  value->f_1fc = GenSubF(fvalue3, fvalue4);
  value->f_200 = fvalue5;
  value->f_240 = fvalue3;
  value->f_244 = fvalue6;
  value->f_64 = fvalue3;
  value->f_130 = GenNegF(fvalue3);
  entry2 = (void *) (((void *) value) + 0x60);
  entry3 = ((void *) value) + 0x280;
  do
  {
    offset = offset + 1;
    entry2->f_10 = entry2->f_8;
    entry2->f_c = entry2->f_4;
    fvalue = (float) gen_callee_feadbb_00346708(&entry2->f_c);
    entry = ((void *) (((void *) value) + ((offset & 7) * 0x44))) + 0x60;
    gen_callee_fbcaa0_00346560(GenDivF(fvalue7, GenSqrtF(fvalue)), &entry2->f_c);
    entry2->f_44 = 0xffffffff;
    entry2->f_24 = 0;
    entry2->f_38 = 0;
    entry2->f_40 = 0;
    entry2->f_3c = 0;
    entry3->f_20 = 0;
    entry3->f_4 = entry2->f_4;
    entry3->f_8 = entry2->f_8;
    entry3->f_c = entry->f_4_u32;
    entry3->f_10 = entry->f_8_u32;
    fvalue = (float) entry2->f_4;
    fvalue2 = entry->f_4;
    entry3->f_14 = GenSubF(entry->f_8, (float) entry2->f_8);
    entry3->f_18 = GenNegF(GenSubF(fvalue2, fvalue));
    fvalue = (float) gen_callee_762690_00346708(&entry3->f_14);
    gen_callee_8d6dfe_00346560(GenDivF(fvalue7, GenSqrtF(fvalue)), ((void *) entry3) + 0x14);
    entry3->f_1c = GenSubF(GenMulF(GenNegF(entry3->f_14), (float) entry2->f_4), GenMulF(entry3->f_18, (float) entry2->f_8));
    fvalue = (float) gen_callee_762690_00346708(((void *) entry2) + 4);
    if (fvalue8 < fvalue)
    {
      fvalue8 = fvalue;
    }
    entry2 = ((void *) entry2) + 68;
    entry3 = ((void *) entry3) + 0x28;
  }
  while (offset != 8);
  value->f_43e = 1;
  value->f_438 = 0;
  value->f_3c4 = GenSqrtF(fvalue8);
  gen_callee_331231_000a745c(value);
  return;
}
