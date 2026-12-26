/* GT PSP EBOOT 0x000be724 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000be724_op(GenObj_rem_arg0_b5dd86 *object)
{
  GenFrame_000be724 frame;
  s8 state;
  u8 result;
  GenObj_rem_000be724_tmp *entry;
  u32 *handle;
  GenObj_rem_000be724_ptr2 *entry2;
  GenObj_rem_000be724_tmp2 *entry3;
  GenObj_rem_000be724_ptr3 *entry4;
  GenObj_rem_000be724_tmp3 *entry5;
  float fvalue;
  u32 word;
  u32 mode_v;
  u32 seg_idx;
  entry3 = GT_LOAD_P(GenObj_rem_000be724_tmp2, object->f_24);
  entry3->f_68_u16 = 1;
  if (((GT_LOAD_P(GenObj_rem_000be724_tmp3, object->f_4) == 0) || (GT_LOAD_P(GenObj_rem_000be724_tmp3, object->f_8) == 0)) || (object->f_c == 0))
  {
    entry5 = (GenObj_rem_000be724_tmp3 *) 6U;
    entry3->f_1c = 0x429c0000;
    entry3->f_18 = 0x429c0000;
  }
  else
  {
    if (GT_LOAD_P(GenObj_rem_000be724_tmp3, object->f_8)->f_3 == '\x02')
    {
      entry3->f_68 = ((s16) object->f_10) + 1;
      word = GT_LOAD_P(GenObj_rem_000be724_tmp3, object->f_4)->f_1360;
    }
    else
    {
      word = GT_LOAD_P(GenObj_rem_000be724_tmp3, object->f_4)->f_1360;
    }
    entry5 = (GenObj_rem_000be724_tmp3 *) 7;
    entry3->f_1c = word;
    entry3->f_18 = word;
    if (GT_LOAD_P(GenObj_rem_000be724_tmp3, object->f_8)->f_3 != '\0')
    {
      entry5 = (GenObj_rem_000be724_tmp3 *) (-1);
    }
  }
  if (object->f_0 == 0)
  {
    state = ((u8) entry3->f_e);
  }
  else
  {
    result = gen_callee_958e5e_000ada18(gt_ptr_from_u32(object->f_0));
    entry3->f_e_u8 = result;
    state = ((u8) entry3->f_e);
  }
  if ((state == '\0') && ((mode_v = gen_callee_1277c9_000ada0c(object->f_0), (mode_v - 2U) < 2U)))
  {
    entry3->f_e_u8 = 1;
  }
  entry3->f_78 = 0x3f800000;
  entry3->f_70 = 0x3f800000;
  entry3->f_74 = 0x3f800000;
  gen_callee_028c14_000b757c(entry3);
  entry3->f_6a = entry3->f_68_u16 | 1;
  gen_callee_93ac19_000b75a0(entry3);
  gen_callee_ab5417_000c0d20(object);
  entry4 = GT_LOAD_P(GenObj_rem_000be724_ptr3, object->f_1c);
  if ((entry4 != 0) && ((entry = (void *) GT_LOAD_FN(GenVfn_000be724_1, GT_LOAD_P(GenVt_000be724_ptr3, entry4->f_0)->f_8)(entry4), entry != 0)))
  {
    if (entry5 == (GenObj_rem_000be724_tmp3 *) (-1))
    {
      if (GT_LOAD_P(GenObj_rem_000be724_tmp3, object->f_4) == 0)
      {
        entry5 = (GenObj_rem_000be724_tmp3 *) (-1);
      }
      else
        if (GT_LOAD_P(GenObj_rem_000be724_tmp3, object->f_8) == 0)
      {
        entry5 = (GenObj_rem_000be724_tmp3 *) (-1);
      }
      else
        if (object->f_c == 0)
      {
        entry5 = (GenObj_rem_000be724_tmp3 *) (-1);
      }
      else
      {
        entry5 = gen_callee_d69c99_000bb760(entry4, &object->f_4);
      }
      entry = (void *) GT_LOAD_P(GenVt_000be724_ptr3, entry4->f_0);
    }
    else
    {
      entry = (void *) GT_LOAD_P(GenVt_000be724_ptr3, entry4->f_0);
    }
    entry5 = (void *) GT_LOAD_FN(GenVfn_000be724_2, GT_LOAD_P(GenVt_000be724_ptr3, entry4->f_0)->f_24)(entry4, entry5);
    gen_callee_4214fd_000bb94c(entry5, object);
    if (entry5 == ((void *) 3))
    {
      entry3->f_e_u8 = 1;
      state = ((u8) entry3->f_e);
    }
    else
    {
      state = ((u8) entry3->f_e);
    }
    if (state == '\0')
    {
      gen_callee_ed44f2_000c10b8(frame.f_88, entry4, entry3->f_10);
      seg_idx = (((u32) frame.f_88[0]) + ((u32) entry3->f_11)) - 1U;
      if (((u32) frame.f_88[0]) <= seg_idx)
      {
        for (seg_idx = seg_idx - ((u32) frame.f_88[0]); ((u32) frame.f_88[0]) <= seg_idx; seg_idx = seg_idx - ((u32) frame.f_88[0]))
        {
        }

      }
      entry = gen_callee_51c444_000c10c4(frame.f_88, (s32) seg_idx);
      fvalue = entry->f_18;
      if (fvalue < 0.0f)
      {
        fvalue = GenNegF(fvalue);
      }
      if ((fvalue == 0.0f) || (1200.0f <= fvalue))
      {
        frame.f_80 = 1;
        frame.f_7c = 1;
        frame.f_74 = (u32) entry3->f_11;
        GT_STORE_P(frame.f_78 , entry5);
        handle = gen_callee_6e8e86_000db13c(object->f_c, object->f_10);
        frame.f_70 = *handle;
        entry5 = GT_LOAD_P(GenObj_rem_000be724_tmp3, object->f_8);
        frame.f_6c = 0x43480000;
        frame.f_58 = entry5->f_10;
        frame.f_54 = entry5->f_14;
        frame.f_50 = entry5->f_18;
        entry2 = (void *) GT_LOAD_FN(GenVfn_000be724_1, GT_LOAD_P(GenVt_000be724_ptr3, entry4->f_0)->f_1c)(entry4);
        GT_LOAD_FN(GenVfn_000be724_3, GT_LOAD_P(GenVt_000be724_ptr2, entry2->f_0)->f_8)(entry2, entry4, &frame.f_80);
        frame.f_8c = gen_callee_4ddb84_00346430(GenNegF(GenSubF(frame.f_58, GT_LOAD_P(GenObj_rem_000be724_tmp3, object->f_8)->f_10)), GenSubF(frame.f_54, GT_LOAD_P(GenObj_rem_000be724_tmp3, object->f_8)->f_14));
        frame.f_90 = GT_LOAD_P(GenObj_rem_000be724_tmp3, object->f_8)->f_704;
        fvalue = (float) gen_callee_f0b7fc_0013860c(&frame.f_8c, &frame.f_90);
        if (fvalue < 0.0f)
        {
          fvalue = GenNegF(fvalue);
        }
        if (0.10471976f < fvalue)
        {
          entry3->f_e_u8 = 1;
        }
      }
      else
      {
        entry3->f_e_u8 = 1;
      }
    }
  }
  return;
}
