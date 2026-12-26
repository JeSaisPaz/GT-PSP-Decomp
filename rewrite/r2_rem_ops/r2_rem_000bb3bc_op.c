/* GT PSP EBOOT 0x000bb3bc - leaf helper */
#include "r2_rem_ops.h"
#include "../include/gt_fpu.h"

void r2_rem_000bb3bc_op(GenObj_rem_arg0_806c42 *object, void *value2, GenObj_rem_arg2_bf6ac8 *object3)
{
  GenFrame_000bb3bc frame = {0};
  GenObj_rem_000bb3bc_tmp *entry;
  u32 offset;
  GenObj_rem_000bb3bc_tmp3 *entry2;
  s32 offset2;
  s32 offset3;
  GenObj_rem_000bb3bc_tmp6 *entry3;
  float fvalue;
  float fvalue2;
  float fvalue3;
  fvalue3 = 0.0f;
  entry2 = GT_LOAD_P(GenObj_rem_000bb3bc_tmp3, object->f_14);
  entry3 = GT_LOAD_P(GenObj_rem_000bb3bc_tmp6, object->f_24);
  if ((entry2->f_9 & 1) != 0)
  {
    gen_callee_000bb1fc(0, object, entry3->f_10_u8, entry3->f_11, value2, &frame.f_48);
    if (entry3->f_20 == 0.0f)
    {
      entry2 = GT_LOAD_P(GenObj_rem_000bb3bc_tmp3, object->f_8);
    }
    else
    {
      gen_callee_000bb1fc(0, object, entry3->f_15, entry3->f_11, value2, &frame.f_40);
      frame.f_48 = frame.f_48 + ((frame.f_40 - frame.f_48) * entry3->f_20);
      frame.f_44 = ((frame.f_3c - frame.f_44) * entry3->f_20) + frame.f_44;
      entry2 = GT_LOAD_P(GenObj_rem_000bb3bc_tmp3, object->f_8);
    }
    gen_callee_003458ac(gt_fpu_from_bits(entry2->f_704), &frame.f_50, &frame.f_4c);
    entry2 = GT_LOAD_P(GenObj_rem_000bb3bc_tmp3, object->f_14);
    fvalue3 = entry2->f_7c;
    if (((u8) (entry3->f_10 - 3U)) < 2)
    {
      fvalue3 = entry2->f_84;
    }
    fvalue3 = (fvalue3 * ((frame.f_48 * frame.f_4c) + (frame.f_44 * frame.f_50))) + 0.0f;
  }
  if (((entry2->f_9 & 2) != 0) && (entry3->f_10 != '\x04'))
  {
    fvalue2 = 0.0f;
    if (entry3->f_58 < 2.0f)
    {
      fvalue2 = (2.0f - entry3->f_58) + 0.0f;
    }
    if (entry3->f_5c < 2.0f)
    {
      fvalue3 = fvalue3 + (fvalue2 - (2.0f - entry3->f_5c));
    }
    else
    {
      fvalue3 = fvalue3 + fvalue2;
    }
  }
  entry2 = gen_callee_000ada0c(object->f_0);
  if ((((void *) entry2) - 2) < ((void *) 2))
  {
    entry2 = GT_LOAD_P(GenObj_rem_000bb3bc_tmp3, object->f_8);
  }
  else
    if ((GT_LOAD_P(GenObj_rem_000bb3bc_tmp3, object->f_14)->f_9 & 4) == 0)
  {
    entry2 = GT_LOAD_P(GenObj_rem_000bb3bc_tmp3, object->f_8);
  }
  else
    if (object->f_20 == 0)
  {
    entry2 = GT_LOAD_P(GenObj_rem_000bb3bc_tmp3, object->f_8);
  }
  else
  {
    entry2 = GT_LOAD_P(GenObj_rem_000bb3bc_tmp3, object->f_8);
    if ((((u8) entry3->f_12) == '\0') || (entry3->f_96 == '\0'))
    {
      offset = 0;
      offset3 = 0;
      offset2 = 0;
      entry = (void *) entry2;
      do
      {
        if (entry->f_15d != '\0')
        {
          if ((offset & 1) == 0)
          {
            offset2 = 1;
          }
          else
          {
            offset3 = 1;
          }
        }
        offset = offset + 1;
        entry = ((void *) entry) + 0x118;
      }
      while (offset != 4);
      if ((offset2 - offset3) != 0)
      {
        fvalue3 = fvalue3 + (((float) (offset2 - offset3)) * 0.5f);
      }
    }
  }
  if (fvalue3 < 0.0f)
  {
    if (((u8) entry3->f_12) == '\x02')
    {
      label_1:
      fvalue3 = fvalue3 * 0.75f;

      goto label_2;
    }
    entry = GT_LOAD_P(GenObj_rem_000bb3bc_tmp, object->f_2c);
  }
  else
    if (0.0f < fvalue3)
  {
    if (((u8) entry3->f_12) == '\x01')
      goto label_1;
    entry = GT_LOAD_P(GenObj_rem_000bb3bc_tmp, object->f_2c);
  }
  else
  {
    label_2:
    entry = GT_LOAD_P(GenObj_rem_000bb3bc_tmp, object->f_2c);

  }
  fvalue2 = entry->f_24;
  fvalue = entry->f_20;
  if (entry3->f_10 == '\x02')
  {
    fvalue = fvalue * 0.5f;
  }
  else
    if (entry3->f_10 == '\x01')
  {
    fvalue2 = fvalue2 * 0.5f;
  }
  if ((-fvalue) <= fvalue3)
  {
    if (fvalue3 <= fvalue2)
    {
      fvalue2 = fvalue3;
    }
    fvalue3 = entry3->f_54;
  }
  else
  {
    fvalue3 = entry3->f_54;
    fvalue2 = -fvalue;
  }
  fvalue = gt_fpu_from_bits(GT_LOAD_P(GenObj_rem_000bb3bc_tmp3, object->f_14)->f_88) * entry2->f_4f4;
  if (fvalue3 < fvalue2)
  {
    fvalue3 = fvalue3 + fvalue;
    if (fvalue3 <= fvalue2)
    {
      entry3->f_54 = fvalue3;
      goto label_3;
    }
  }
  else
  {
    if (fvalue3 <= fvalue2)
    {
      entry3->f_54 = fvalue3;
      goto label_3;
    }
    fvalue3 = fvalue3 - fvalue;
    if (fvalue2 <= fvalue3)
    {
      entry3->f_54 = fvalue3;
      goto label_3;
    }
  }
  entry3->f_54 = fvalue2;
  fvalue3 = fvalue2;
  label_3:
  object3->f_0 = object3->f_0 + (fvalue3 * gt_fpu_from_bits(GT_LOAD_P(GenObj_rem_000bb3bc_tmp3, object->f_8)->f_28));

  object3->f_4 = object3->f_4 + (fvalue3 * gt_fpu_from_bits(GT_LOAD_P(GenObj_rem_000bb3bc_tmp3, object->f_8)->f_2c));
  return;
}
