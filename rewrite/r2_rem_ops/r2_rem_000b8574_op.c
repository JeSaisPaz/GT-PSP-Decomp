/* GT PSP EBOOT 0x000b8574 - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000b8574_op(float fvalue, GenObj_rem_arg1_fb6e56 *object2, GenObj_rem_arg2_0e669a *object3, GenObj_rem_arg2_0e669a *object4)
{
  s8 state;
  GenObj_rem_000b8574_tmp *entry;
  GenObj_rem_000b8574_tmp2 *entry2;
  GenObj_rem_000b8574_tmp3 *entry3;
  GenObj_rem_000b8574_tmp4 *entry4;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
  float fvalue9;
  entry3 = GT_LOAD_P(GenObj_rem_000b8574_tmp3, object2->f_24);
  if (entry3->f_10 != '\x06')
  {
    return;
  }
  entry4 = GT_LOAD_P(GenObj_rem_000b8574_tmp4, object2->f_2c);
  fvalue5 = -0.5f;
  fvalue7 = entry4->f_20;
  fvalue9 = entry4->f_24;
  fvalue4 = 1.0f;
  if (fvalue9 <= fvalue7)
  {
    fvalue5 = -1.0f;
    fvalue4 = 0.5f;
  }
  fvalue2 = (float) gen_callee_000b763c(fvalue5, fvalue4, entry3);
  fvalue6 = entry3->f_98 - 5.0f;
  fvalue2 = fvalue2 * fvalue;
  fvalue3 = (float) gen_callee_000b763c(-30.0f, 30.0f, entry3);
  entry2 = GT_LOAD_P(GenObj_rem_000b8574_tmp2, object2->f_8);
  fvalue8 = entry2->f_4f4;
  if (entry3->f_a0 != (-1))
  {
    if (entry3->f_9c <= fvalue6)
    {
      state = entry3->f_a1;
      goto label_1;
    }
    entry = gen_callee_000ae9fc(gt_fpu_bits(object2->f_0), (u32) (s32) entry3->f_a0);
    if (entry != 0)
    {
      entry2 = GT_LOAD_P(GenObj_rem_000b8574_tmp2, object2->f_8);
      fvalue9 = ((GT_LOAD_P(GenObj_rem_GenObjNest_000b8574_1, entry->f_c)->f_10 - object3->f_0) * entry2->f_28) + ((GT_LOAD_P(GenObj_rem_GenObjNest_000b8574_1, entry->f_c)->f_14 - object3->f_4) * entry2->f_2c);
      if ((fvalue9 < (-0.3f)) || (0.3f < fvalue9))
      {
        fvalue7 = -1.5f;
        fvalue3 = entry3->f_90;
        if (0.0f < fvalue9)
        {
          fvalue7 = fvalue8 * 1.5f;
        }
        else
        {
          label_2:
          fvalue7 = fvalue7 * fvalue8;

        }
        fvalue3 = fvalue3 + fvalue7;
        entry3->f_90 = fvalue3;
        fvalue9 = entry4->f_24;
        fvalue7 = entry4->f_20;
        entry2 = GT_LOAD_P(GenObj_rem_000b8574_tmp2, object2->f_8);
        goto label_3;
      }
      fvalue9 = entry4->f_24;
      label_4:
      fvalue3 = entry3->f_90;

      fvalue7 = entry4->f_20;
      goto label_3;
    }
    fvalue9 = entry4->f_24;
    label_5:
    fvalue3 = entry3->f_90;

    fvalue7 = entry4->f_20;
    entry2 = GT_LOAD_P(GenObj_rem_000b8574_tmp2, object2->f_8);
    goto label_3;
  }
  state = entry3->f_a1;
  label_1:
  if (state == (-1))
  {
    fvalue3 = entry3->f_90;
  }
  else
  {
    if ((((s32) fvalue3) + 0x78) < ((s32) ((u32) entry3->f_a2)))
    {
      entry = gen_callee_000ae9fc(gt_fpu_bits(object2->f_0), (u32) (s32) state);
      if (entry != 0)
      {
        entry2 = GT_LOAD_P(GenObj_rem_000b8574_tmp2, object2->f_8);
        fvalue9 = ((GT_LOAD_P(GenObj_rem_GenObjNest_000b8574_1, entry->f_c)->f_10 - object3->f_0) * entry2->f_28) + ((GT_LOAD_P(GenObj_rem_GenObjNest_000b8574_1, entry->f_c)->f_14 - object3->f_4) * entry2->f_2c);
        if ((-1.0f) <= fvalue9)
        {
          if (fvalue9 <= 1.0f)
          {
            fvalue7 = -0.3f;
            fvalue3 = entry3->f_90;
            if (fvalue9 < 0.0f)
            {
              fvalue7 = 0.3f;
            }
            goto label_2;
          }
          fvalue9 = entry4->f_24;
        }
        else
        {
          fvalue9 = entry4->f_24;
        }
        goto label_4;
      }
      fvalue9 = entry4->f_24;
      goto label_5;
    }
    fvalue3 = entry3->f_90;
  }

  if (fvalue3 == 0.0f)
    goto label_3;
  fvalue9 = GT_LOAD_P(GenObj_rem_GenObjNest_000b8574_2, object2->f_14)->f_78 * 0.5f;
  if (0.0f < fvalue3)
  {
    fvalue6 = 0.0f;
    if ((fvalue8 * fvalue9) <= fvalue3)
    {
      fvalue6 = fvalue3 - (fvalue8 * fvalue9);
    }
    label_6:
    entry3->f_90 = fvalue6;

  }
  else
  {
    if (fvalue3 < 0.0f)
    {
      fvalue6 = 0.0f;
      if (fvalue3 <= (fvalue8 * (-fvalue9)))
      {
        fvalue6 = fvalue3 + (fvalue8 * fvalue9);
      }
      goto label_6;
    }
    entry3->f_90 = fvalue3;
    fvalue6 = fvalue3;
  }
  fvalue9 = entry4->f_24;
  fvalue7 = entry4->f_20;
  entry2 = GT_LOAD_P(GenObj_rem_000b8574_tmp2, object2->f_8);
  fvalue3 = fvalue6;
  label_3:
  fvalue2 = fvalue2 + fvalue3;

  fvalue = fvalue * GT_LOAD_P(GenObj_rem_GenObjNest_000b8574_3, object2->f_4)->f_8;
  fvalue3 = -fvalue;
  if ((fvalue3 <= fvalue2) && ((fvalue3 = fvalue2, fvalue < fvalue2)))
  {
    fvalue3 = fvalue;
  }
  fvalue9 = fvalue9 - 1.0f;
  fvalue2 = -0.0f;
  if (0.0f <= (fvalue7 - 1.0f))
  {
    fvalue2 = -(fvalue7 - 1.0f);
  }
  if (fvalue9 < 0.0f)
  {
    fvalue9 = 0.0f;
  }
  if (fvalue2 <= fvalue3)
  {
    if (fvalue3 <= fvalue9)
    {
      fvalue9 = fvalue3;
    }
    fvalue7 = entry2->f_28;
  }
  else
  {
    fvalue7 = entry2->f_28;
    fvalue9 = fvalue2;
  }
  object4->f_0 = object4->f_0 + (fvalue9 * fvalue7);
  object4->f_4 = object4->f_4 + (fvalue9 * GT_LOAD_P(GenObj_rem_000b8574_tmp2, object2->f_8)->f_2c);
  return;
}
