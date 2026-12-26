/* GT PSP EBOOT 0x000b9ee0 - leaf helper */
#include "r2_rem_ops.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

float r2_rem_000b9ee0_op(GenObj_rem_arg0_16a54e *object, u32 value2)
{
  GenFrame_000b9ee0 frame;
  s8 state;
  GenObj_rem_000b9ee0_tmp *entry;
  GenObj_rem_000b9ee0_tmp2 *entry2;
  float fvalue;
  void *handle;
  GenObj_rem_000b9ee0_tmp5 *entry3;
  GenObj_rem_000b9ee0_ptr *entry4;
  GenObj_rem_000b9ee0_tmp6 *entry5;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  entry4 = ((void *) object) + 4;
  entry5 = GT_LOAD_P(GenObj_rem_000b9ee0_tmp6, object->f_24);
  entry3 = GT_LOAD_P(GenObj_rem_000b9ee0_tmp5, object->f_18);
  gen_callee_4aac8e_000c10b8(frame.f_50, object->f_1c, entry5->f_10);
  entry = gen_callee_b991ae_000c10c4(frame.f_50, value2);
  handle = GT_LOAD_P(GenObj_rem_000b9ee0_tmp2, object->f_14);
  entry2 = gen_callee_e8b3db_000ada0c(object->f_0);
  fvalue = GenBitsF32((u32) 1);
  if ((entry2 != ((void *) 2)) && ((fvalue = GenBitsF32((u32) 2), entry2 != ((void *) 3))))
  {
    fvalue = GenBitsF32((u32) 0);
  }
  fvalue = gen_callee_433972_000b96bc(entry, entry3, entry4, handle, gt_fpu_bits(fvalue));
  fvalue2 = (float) gen_callee_7abac9_000b7664(fvalue, entry, entry3);
  fvalue4 = entry3->f_c;
  fvalue6 = entry3->f_8;
  fvalue5 = entry3->f_10;
  if (GT_LOAD_P(GenObj_rem_GenObjNest_000b9ee0_1, object->f_8)->f_3 == '\0')
  {
    fvalue4 = 1.0f;
  }
  entry2 = GT_LOAD_P(GenObj_rem_000b9ee0_tmp2, object->f_14);
  if (entry2->f_e == '\0')
  {
    state = entry2->f_d;
  }
  else
    if (GT_LOAD_P(GenObj_rem_GenObjNest_000b9ee0_1, object->f_8)->f_3 == '\x02')
  {
    if (entry5->f_a5 == '\0')
    {
      fvalue = gen_callee_98b763_001428c0(fvalue4, ((void *) entry2) + 0xb4);
      handle = gt_ptr_from_u32(gt_fpu_bits(gen_callee_181297_001428c0(fvalue4, ((void *) GT_LOAD_P(GenObj_rem_000b9ee0_tmp2, object->f_14)) + 0xc0)));
      fvalue3 = (float) gen_callee_54df7b_000b75c4(fvalue, gt_fpu_from_bits(gt_u32_from_ptr(handle)), entry5);
      fvalue4 = GenAddF(fvalue4, fvalue3);
      entry2 = GT_LOAD_P(GenObj_rem_000b9ee0_tmp2, object->f_14);
      state = entry2->f_d;
    }
    else
    {
      state = entry2->f_d;
    }
  }
  else
  {
    state = entry2->f_d;
  }
  fvalue4 = GenMulF(fvalue4, fvalue6);
  if (state == '\0')
  {
    label_1:
    state = entry->f_2;

  }
  else
  {
    if ((entry5->f_48 & 0x3e) != 0)
    {
      fvalue6 = entry5->f_78;
      if (GT_LOAD_P(GenObj_rem_GenObjNest_000b9ee0_1, object->f_8)->f_3 == '\0')
      {
        fvalue6 = 1.0f;
      }
      fvalue4 = GenMulF(fvalue4, GenSubF(1.0f, GenMulF(fvalue6, entry2->f_98)));
      goto label_1;
    }
    state = entry->f_2;
  }
  fvalue6 = 0.0f;
  if ((-0x7f) < state)
  {
    fvalue6 = GenMulF((float) ((s32) state), 0.2777778f);
  }
  fvalue5 = GenAddF(fvalue5, fvalue6);
  if (*(u8 *) gt_ptr_from_u32(entry4->f_0_u32 + ((s32) entry->f_12) + 0x1318) == '\0')
  {
    fvalue6 = (float) gen_callee_c1efd9_001428c0(gt_fpu_from_bits(GT_LOAD_P(GenObj_rem_000b9ee0_tmp, entry4->f_0)->f_4b0), ((void *) entry2) + 0x160);
    fvalue4 = GenMulF(fvalue4, fvalue6);
  }
  fvalue5 = GenAddF(GenMulF(fvalue4, fvalue2), fvalue5);
  if (gen_u8_004df090 == '\0')
  {
    entry = gen_callee_156196_0036041c(gen_arrs8_004df090);
    if (entry == 0)
    {
      entry = GT_LOAD_P(GenObj_rem_000b9ee0_tmp, entry4->f_0);
      goto label_2;
    }
    gen_fdata_004df0ac = 5.555556f;
    gen_callee_a3228d_00360494(gen_arru8_004df090);
  }
  entry = GT_LOAD_P(GenObj_rem_000b9ee0_tmp, entry4->f_0);
  label_2:
  fvalue7 = entry->f_1360;
  if ((entry->f_1360 < fvalue5) || ((fvalue7 = gen_fdata_004df0ac), fvalue5 < gen_fdata_004df0ac))
  {
    fvalue5 = fvalue7;
  }
  return fvalue5;
}
