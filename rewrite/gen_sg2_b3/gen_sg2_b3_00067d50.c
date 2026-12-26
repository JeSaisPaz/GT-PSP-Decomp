/* GT PSP EBOOT 0x00067d50 - leaf helper */
#include "gen_sg2_b3.h"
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

void gen_sg2_b3_00067d50(GenObj_sg2_b3_arg0_0e4afc *value, GenObj_sg2_b3_arg1_ca4d3a *object2)
{
  GenObj_sg2_b3_00067d50_tmp *entry;
  GenObj_sg2_b3_00067d50_ptr *entry2;
  u32 word;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  entry = (void *) GT_LOAD_P(GenObj_sg2_b3_00067d50_ptr, value->f_4);
  if (0 < entry->f_158)
  {
    entry->f_158 = entry->f_158 + (-1);
    if (GT_LOAD_P(GenObj_sg2_b3_00067d50_ptr, value->f_4)->f_158 != 0)
    {
      GT_LOAD_P(GenObj_sg2_b3_00067d50_ptr, value->f_4)->f_68_u8 = 0;
      goto label_1;
    }
    gen_callee_94d8ea_00067af8(value);
    entry = (void *) GT_LOAD_P(GenObj_sg2_b3_00067d50_ptr, value->f_4);
  }
  entry->f_68 = 0;
  label_1:
  fvalue = (float) GT_LOAD_FN(GenVfn_00067d50_2, GT_LOAD_P(GenVt_00067d50_object2, object2->f_0)->f_1c)(object2);

  fvalue2 = (float) gen_callee_f6b8b6_000670f8(value);
  entry = (void *) GT_LOAD_P(GenObj_sg2_b3_00067d50_ptr, value->f_4);
  fvalue6 = GenMulF(fvalue, fvalue2);
  if (entry->f_14c == '\0')
  {
    fvalue4 = entry->f_144;
    fvalue2 = (float) GT_LOAD_FN(GenVfn_00067d50_2, GT_LOAD_P(GenVt_00067d50_object2, object2->f_0)->f_1c)(object2);
    entry->f_144 = GenAddF(fvalue4, fvalue2);
    entry = (void *) GT_LOAD_P(GenObj_sg2_b3_00067d50_ptr, value->f_4);
  }
  gen_callee_415cab_00079990(fvalue6, ((void *) entry) + 0x88);
  entry = (void *) GT_LOAD_P(GenObj_sg2_b3_00067d50_ptr, value->f_4);
  fvalue2 = GenMulF(fvalue6, 60.0f);
  fvalue4 = entry->f_178;
  if (entry->f_170 <= fvalue4)
  {
    entry->f_174 = gt_fpu_from_bits(entry->f_16c_u32);
    entry->f_17c = (entry->f_17c & 0xfffffffc) | ((entry->f_17c & 1) << 1);
  }
  else
  {
    word = entry->f_17c;
    fvalue3 = GenDivF(fvalue4, entry->f_170);
    if (((s32) (word << 0x1d)) < 0)
    {
      fvalue3 = (float) gen_callee_08e445_00362524(GenMulF(GenSubF(fvalue3, 0.5f), 3.1415927f));
      fvalue3 = GenMulF(GenAddF(fvalue3, 1.0f), 0.5f);
    }
    fvalue5 = entry->f_164;
    fvalue3 = (float) gen_callee_6a7862_00363720(fvalue3, gt_fpu_from_bits(entry->f_160));
    entry->f_17c = word | 2;
    entry->f_174 = GenAddF(fvalue5, GenMulF(fvalue3, GenSubF(entry->f_16c, fvalue5)));
    if ((word & 1) == 0)
    {
      entry->f_178 = GenAddF(fvalue2, fvalue4);
    }
    else
    {
      entry->f_17c = (word & 0xfffffffe) | 2;
    }
  }
  entry = (void *) GT_LOAD_P(GenObj_sg2_b3_00067d50_ptr, value->f_4);
  if (entry->f_44 == 0)
  {
    entry2 = GT_LOAD_P(GenObj_sg2_b3_00067d50_ptr, entry->f_4);
  }
  else
  {
    gen_callee_32f802_002ee654(entry->f_44, ((void *) entry) + 0x38);
    entry2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_00067d50_ptr, value->f_4)->f_4_ptr1);
  }
  for (; entry2 != 0; entry2 = GT_LOAD_P(GenObj_sg2_b3_00067d50_ptr, entry2->f_8))
  {
    GT_LOAD_FN(GenVfn_00067d50_1, GT_LOAD_P(GenVt_00067d50_obj1, ((GenObj_sg2_b3_00067d50_obj1 *) ((void *) GT_LOAD_P(void, entry2->f_0)))->f_0)->f_14)(fvalue6, GT_LOAD_P(void, entry2->f_0));
  }

  return;
}
