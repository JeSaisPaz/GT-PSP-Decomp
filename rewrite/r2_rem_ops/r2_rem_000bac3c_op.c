/* GT PSP EBOOT 0x000bac3c - leaf helper */
#include "r2_rem_ops.h"
#include "../include/gt_fpu.h"

float r2_rem_000bac3c_op(GenObj_rem_arg0_2b14f6 *object)
{
  GenFrame_000bac3c frame = {0};
  s8 state;
  float *handle;
  u32 result;
  u32 result2;
  u32 offset;
  GenObj_rem_000bac3c_tmp4 *entry;
  u32 result3;
  GenObj_rem_000bac3c_ptr *entry2;
  void *handle2;
  GenObj_rem_000bac3c_tmp7 *entry3;
  GenObj_rem_000bac3c_fval2 *entry4;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float distance;
  float fvalue5;
  float fvalue6;
  entry3 = GT_LOAD_P(GenObj_rem_000bac3c_tmp7, object->f_24);
  entry4 = GT_LOAD_P(GenObj_rem_000bac3c_fval2, object->f_18);
  entry3->f_96 = 0;
  if (((u8) entry3->f_10) == '\x04')
  {
    return 1.0f;
  }
  entry2 = GT_LOAD_P(GenObj_rem_000bac3c_ptr, object->f_1c);
  gen_callee_000c10b8(frame.f_50, entry2, ((u8) entry3->f_10));
  fvalue = (float) GT_LOAD_FN(GenVfn_000bac3c_1, GT_LOAD_P(GenVt_000bac3c_ptr, entry2->f_0)->f_14)(entry2);
  handle = gen_callee_000db13c(object->f_c, object->f_10);
  offset = (u32) entry3->f_11_u8;
  fvalue6 = *handle;
  if ((offset != 0) || (fvalue6 <= (fvalue * 0.5f)))
  {
    if (((s32) offset) < ((s32) frame.f_50[0]))
    {
      entry = gen_callee3_000c10c4(frame.f_50, offset);
      if (entry->f_14 <= fvalue6)
      {
        entry3->f_11 = entry3->f_11 + '\x01';
        goto label_1;
      }
      offset = (u32) entry3->f_11_u8;
    }
    if ((frame.f_50[0] != offset) || ((fvalue * 0.5f) <= fvalue6))
    {
      if (offset == 0)
      {
        offset = 0;
      }
      else
      {
        entry = gen_callee_000c10c4(frame.f_50, offset - 1);
        if (fvalue6 < entry->f_14)
        {
          entry3->f_11 = entry3->f_11 + (-1);
          goto label_1;
        }
        offset = (u32) entry3->f_11_u8;
      }
    }
    else
    {
      offset = 0;
      entry3->f_11_u8 = 0;
    }
  }
  else
  {
    entry3->f_11 = (s8) frame.f_50[0];
    label_1:
    gen_callee_000ba160(object);

    offset = (u32) entry3->f_11_u8;
  }
  if (frame.f_50[0] == offset)
  {
    offset = 0;
  }
  state = entry3->f_13;
  fvalue = entry3->f_1c;
  result = gen_callee_000c1324(frame.f_50, offset);
  if (((u8) (entry3->f_12 - 3U)) < 2)
  {
    label_2:
    fvalue = 1.0f;

    entry3->f_96 = 2;
  }
  else
  {
    if ((state != '\0') && ((entry = GT_LOAD_P(GenObj_rem_000bac3c_tmp4, object->f_8), fvalue < entry->f_6c4)))
    {
      fvalue2 = entry4->f_0;
      fvalue6 = entry4->f_4;
      if (entry->f_3 == '\0')
      {
        fvalue6 = 1.0f;
      }
      if (((GT_LOAD_P(GenObj_rem_GenObjNest_000bac3c_1, object->f_14)->f_f != '\0') && (entry->f_3 == '\x02')) && (entry3->f_a5 == '\0'))
      {
        fvalue6 = (float) gen_callee_000bab4c(fvalue6, object, result);
        entry = GT_LOAD_P(GenObj_rem_000bac3c_tmp4, object->f_8);
      }
      fvalue6 = fvalue6 * fvalue2;
      fvalue5 = gt_fpu_from_bits(entry->f_6c4_u32);
      result2 = gen_callee4_000c10c4(frame.f_50, result);
      handle2 = GT_LOAD_P(GenObj_rem_GenObjNest_000bac3c_1, object->f_14);
      entry = gen_callee_000ada0c(object->f_0);
      result3 = 1;
      if ((entry != ((void *) 2)) && ((result3 = 2, entry != ((void *) 3))))
      {
        result3 = 0;
      }
      fvalue = (float) gen_callee_000b9288(fvalue5, fvalue, result2, ((void *) object) + 4, entry4, handle2, result3);
      entry = GT_LOAD_P(GenObj_rem_000bac3c_tmp4, object->f_8);
      if ((entry->f_3 != '\x02') && (((u8) entry->f_e) == '\0'))
      {
        fvalue = fvalue + entry->f_6c4;
      }
      result2 = gen_callee4_000c10c4(frame.f_50, result);
      fvalue = (float) gen_callee_000b923c(fvalue, result2);
      if (1.0f < fvalue6)
      {
        fvalue2 = fvalue / fvalue6;
        label_3:
        entry = GT_LOAD_P(GenObj_rem_000bac3c_tmp4, object->f_8);

      }
      else
      {
        fvalue2 = fvalue;
        if (1.0f <= entry4->f_4)
          goto label_3;
        if (GT_LOAD_P(GenObj_rem_GenObjNest_000bac3c_1, object->f_14)->f_1 != '\0')
        {
          fvalue2 = fvalue * ((1.0f / (fvalue6 + fvalue6)) + 0.5f);
          goto label_3;
        }
        entry = GT_LOAD_P(GenObj_rem_000bac3c_tmp4, object->f_8);
      }
      if (entry->f_3 == '\x02')
      {
        fvalue3 = (float) gen_callee_000c0a30(object);
        fvalue2 = fvalue2 + (fvalue3 * ((float) *((u8 *) (void *) &entry3->f_50)));
        if ((entry3->f_c != 0) || (entry3->f_44 <= 0.0f))
        {
          if (((entry3->f_48 & 3) == 0) && (((entry3->f_48 & 0x3e) != 0) && ((entry = gen_callee_000c0a08(object), entry != 0))))
          {
            fvalue3 = (float) gen_callee_000c0b30(object, entry);
            fvalue2 = fvalue2 * fvalue3;
          }
        }
        else
        {
          fvalue2 = fvalue2 + 10.0f;
          if (((entry3->f_51 != (-1)) && ((entry = gen_callee2_000ae9fc(object->f_0, entry3->f_51), entry != 0))) && (0.0f < GT_LOAD_P(GenObj_rem_GenObjNest_000bac3c_2, entry->f_28)->f_44))
          {
            fvalue2 = fvalue2 + 8.0f;
          }
        }
      }
      entry = gen_callee_000c10c4(frame.f_50, result);
      fvalue4 = entry->f_4 - gt_fpu_from_bits(GT_LOAD_P(GenObj_rem_000bac3c_tmp4, object->f_8)->f_10);
      entry = gen_callee_000c10c4(frame.f_50, result);
      fvalue3 = entry->f_8 - GT_LOAD_P(GenObj_rem_000bac3c_tmp4, object->f_8)->f_14;
      distance = (fvalue4 * fvalue4) + (fvalue3 * fvalue3);
      if (distance <= (fvalue2 * fvalue2))
      {
        if (entry3->f_12 == '\0')
        {
          entry3->f_12_u8 = 3;
        }
        else
        {
          entry3->f_12_u8 = 4;
        }
        goto label_2;
      }
      fvalue4 = 25.0f;
      fvalue3 = 0.0f;
      if (fvalue6 < 1.0f)
      {
        fvalue3 = (fvalue / fvalue6) - fvalue2;
        if (fvalue3 < 0.0f)
        {
          fvalue3 = 0.0f;
        }
        else
        {
          fvalue4 = fvalue3 + 25.0f;
        }
      }
      fvalue = (float) gen_callee2_00345d7c(distance);
      fvalue = fvalue - fvalue2;
      if (fvalue < fvalue4)
      {
        entry3->f_96 = 1;
      }
      if ((0.0f < fvalue3) && (fvalue < fvalue3))
      {
        fvalue = fvalue / fvalue3;
        goto label_4;
      }
    }
    fvalue = 1.0f;
  }
  label_4:
  if (((u8) entry3->f_10) == '\x03')
  {
    return fvalue;
  }

  fvalue6 = entry4->f_40;
  if (fvalue6 < 1.0f)
  {
    fvalue3 = gt_fpu_from_bits(GT_LOAD_P(GenObj_rem_000bac3c_tmp4, object->f_8)->f_580);
    fvalue2 = gt_fpu_from_bits(GT_LOAD_P(GenObj_rem_000bac3c_tmp4, object->f_8)->f_57c);
    fvalue4 = fvalue2 + fvalue3;
    if (fvalue4 == 0.0f)
    {
      fvalue = fvalue * fvalue6;
    }
    else
    {
      fvalue = fvalue * ((fvalue3 + (fvalue6 * fvalue2)) / fvalue4);
    }
  }
  else
  {
    fvalue = fvalue * fvalue6;
  }
  return fvalue;
}
