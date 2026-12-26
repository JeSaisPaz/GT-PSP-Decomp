/* GT PSP EBOOT 0x000a99e0 - leaf helper */
#include "r2_rem_ops.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000a99e0_op(GenObj_rem_arg0_b1d445 *value)
{
  GenFrame_000a99e0 frame;
  s32 state;
  GenObj_rem_000a99e0_fval2 *entry;
  GenObj_rem_000a99e0_fval2 *entry2;
  float *handle;
  GenObj_rem_000a99e0_tmp2 *entry3;
  GenObj_rem_000a99e0_tmp3 *entry4;
  s32 offset;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  GT_STORE_P(frame.f_48 , ((void *) value) + 0x3c);
  GT_STORE_P(frame.f_50 , ((void *) value) + 8);
  offset = 0;
  entry4 = ((void *) value) + 0x80;
  entry3 = ((void *) value) + 0x70;
  GT_STORE_P(frame.f_4c , value);
  do
  {
    if ((value->f_84 & 1) != 0)
    {
      entry2 = GT_LOAD_P(GenObj_rem_000a99e0_fval2, value->f_98);
      entry = ((void *) entry2) + 0x10;
      if (entry2->f_c < 0)
      {
        entry = ((void *) entry) + ((entry2->f_c * 4) * 4);
      }
      handle = ((void *) entry4) + 0x10;
      frame.f_74 = GenAddF(entry3->f_8, entry2->f_8);
      frame.f_78 = GenSubF(entry3->f_4, entry2->f_0);
      fvalue = (float) gen_callee_863a8b_00346bcc(&frame.f_78, handle);
      if (fvalue < 0.0f)
      {
        state = (s32) GT_LOAD_P(GenObj_rem_000a99e0_fval2, value->f_98)->f_c;
        entry = ((void *) GT_LOAD_P(GenObj_rem_000a99e0_fval2, value->f_98)) + (-0x10);
        if (0 < state)
        {
          entry = ((void *) entry) + ((state * 4) * 4);
        }
        frame.f_6c = GenSubF(entry->f_8, entry2->f_8);
        frame.f_70 = GenSubF(entry2->f_0, entry->f_0);
        label_1:
        fvalue = (float) gen_callee_762690_00346708(&frame.f_70);

        gen_callee_8d6dfe_00346560(GenDivF(1.0f, GenSqrtF(fvalue)), &frame.f_70);
        entry4->f_10 = frame.f_70;
        entry4->f_14 = frame.f_6c;
        GT_STORE_P(value->f_98_ptr1 , entry);
        frame.f_74 = GenAddF(entry3->f_8, entry->f_8);
        frame.f_78 = GenSubF(entry3->f_4, entry->f_0);
        fvalue = (float) gen_callee_863a8b_00346bcc(&frame.f_78, &frame.f_70);
        entry2 = entry;
      }
      else
        if (GenSubF(GenMulF(GenSubF(entry->f_0, entry2->f_0), entry4->f_10), GenMulF(GenSubF(entry->f_8, entry2->f_8), entry4->f_14)) < fvalue)
      {
        entry2 = ((void *) entry) + 16;
        if (entry->f_c < 0)
        {
          entry2 = ((void *) entry2) + ((entry->f_c * 4) * 4);
        }
        frame.f_70 = GenSubF(entry2->f_0, entry->f_0);
        frame.f_6c = GenSubF(entry->f_8, entry2->f_8);
        goto label_1;
      }
      fvalue4 = 0.0f;
      fvalue2 = (float) gen_callee_9615a4_00346bec(GT_LOAD_P(GenObj_rem_GenObjNest_000a99e0_2, frame.f_48), handle);
      if ((fvalue2 < fvalue4) || ((fvalue2 = (float) gen_callee_561545_00346bec(&frame.f_78, handle), fvalue2 <= fvalue4)))
      {
        value->f_84 = value->f_84 & 0xfffffffe;
      }
      else
      {
        frame.f_6c = GenSubF(GenSubF(GenMulF(fvalue, entry4->f_14), entry2->f_8), entry3->f_8);
        frame.f_70 = GenSubF(GenAddF(entry2->f_0, GenMulF(fvalue, *handle)), entry3->f_4);
        gen_callee_3171eb_00346c0c(GT_LOAD_P(void, frame.f_50), GT_LOAD_P(void, frame.f_50), &frame.f_70);
        frame.f_64 = GT_LOAD_P(GenObj_rem_GenObjNest_000a99e0_2, frame.f_48)->f_4;
        frame.f_68 = GT_LOAD_P(GenObj_rem_arg0_b1d445, frame.f_4c)->f_3c_u32;
        fvalue3 = gen_callee_c91b6f_00346bcc(handle, GT_LOAD_P(GenObj_rem_GenObjNest_000a99e0_2, frame.f_48));
        frame.f_80 = *handle;
        frame.f_7c = entry4->f_14;
        gen_callee_8d6dfe_00346560(fvalue3, &frame.f_80);
        GT_LOAD_P(GenObj_rem_arg0_b1d445, frame.f_4c)->f_3c = frame.f_80;
        GT_LOAD_P(GenObj_rem_GenObjNest_000a99e0_2, frame.f_48)->f_4 = gt_fpu_bits(frame.f_7c);
        gen_callee_5c72b1_00346c30(&frame.f_68, &frame.f_68, GT_LOAD_P(GenObj_rem_GenObjNest_000a99e0_2, frame.f_48));
        frame.f_5c = entry3->f_8_u32;
        frame.f_60 = entry3->f_4;
        gen_callee_04f9fe_00346c30(&frame.f_60, &frame.f_60, GT_LOAD_P(void, frame.f_50));
        fvalue2 = GT_LOAD_P(GenObj_rem_arg0_b1d445, frame.f_4c)->f_48;
        fvalue = (float) gen_callee_fbeb3b_00346bec(&frame.f_60, &frame.f_68);
        GT_LOAD_P(GenObj_rem_arg0_b1d445, frame.f_4c)->f_48 = GenAddF(fvalue2, GenMulF(GenMulF(fvalue, GT_LOAD_P(GenObj_rem_arg0_b1d445, frame.f_4c)->f_42c), GenDivF(-1.0f, GT_LOAD_P(GenObj_rem_arg0_b1d445, frame.f_4c)->f_430)));
      }
    }
    offset = offset + 1;
    entry4 = ((void *) entry4) + 0x44;
    entry3 = ((void *) entry3) + 0x44;
    value = ((void *) value) + 0x44;
    if (offset == 8)
    {
      return;
    }
  }
  while (1);
}
