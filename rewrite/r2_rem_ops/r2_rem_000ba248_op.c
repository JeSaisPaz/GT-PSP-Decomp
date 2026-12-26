/* GT PSP EBOOT 0x000ba248 - leaf helper */
#include "r2_rem_ops.h"
#include "../include/gt_fpu.h"

float r2_rem_000ba248_op(GenObj_rem_arg0_05828f *object, GenObj_rem_arg1_79636d *object2, float *object3)
{
  GenFrame_000ba248 frame = {0};
  GenObj_rem_000ba248_tmp *entry;
  s32 offset;
  s32 offset2;
  GenObj_rem_000ba248_tmp4 *entry2;
  s32 state;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
  float fvalue9;
  if ((gen_u8_004df070 == '\0') && ((entry = gen_callee2_0036041c(gen_arrs8_004df070), entry != 0)))
  {
    gen_data_004df0b8 = 0.7853982f;
    gen_callee_00360494(gen_arru8_004df070);
  }
  if ((gen_u8_004df068 == '\0') && ((entry = gen_callee2_0036041c(gen_arrs8_004df068), entry != 0)))
  {
    gen_data_004df0b4 = 0.5235988f;
    gen_callee_00360494(gen_arru8_004df068);
  }
  entry = GT_LOAD_P(GenObj_rem_000ba248_tmp, object->f_8);
  entry2 = GT_LOAD_P(GenObj_rem_000ba248_tmp4, object->f_24);
  state = 1;
  if (entry->f_6c4 <= 0.5555556f)
  {
    fvalue = 0.0f;
    if ((-0.5555556f) <= entry->f_6c4)
      goto label_1;
    state = -1;
  }
  if (object2->f_c == 1.4013e-45f)
  {
    fvalue8 = 0.0f;
    offset = 0;
    offset2 = 0;
    do
    {
      offset2 = offset2 + 1;
      entry = gen_callee_0013e68c(GT_LOAD_P(GenObj_rem_000ba248_tmp, object->f_4), offset, *((u8 *) (((void *) (((void *) entry) + (offset * 0x118))) + 0x159)));
      fvalue8 = fvalue8 + entry->f_b8;
      do
      {
        offset = offset + 1;
        if (3 < offset)
        {
          entry = GT_LOAD_P(GenObj_rem_000ba248_tmp, object->f_8);
          if (offset2 != 0)
          {
            fvalue8 = fvalue8 / ((float) offset2);
          }
          fvalue = 0.0f;
          offset = 0;
          offset2 = 0;
          goto label_2;
        }
      }
      while (1 < offset);
      entry = GT_LOAD_P(GenObj_rem_000ba248_tmp, object->f_8);
    }
    while (1);
  }
  if ((gen_u8_004df060 == '\0') && ((entry = gen_callee2_0036041c(gen_arrs8_004df060), entry != 0)))
  {
    gen_data_004df0b0 = 0.34906584f;
    gen_callee_00360494(gen_arru8_004df060);
  }
  fvalue = object2->f_8;
  if (fvalue < (-gen_data_004df0b0))
  {
    fvalue = -gen_data_004df0b4;
  }
  else
    if (gen_data_004df0b0 < fvalue)
  {
    fvalue = gen_data_004df0b4;
  }
  else
  {
    fvalue = fvalue * (gen_data_004df0b4 / gen_data_004df0b0);
  }
  label_3:
  if (state == (-1))
  {
    fvalue = -fvalue;
  }

  label_1:
  fvalue8 = gt_fpu_from_bits(GT_LOAD_P(GenObj_rem_000ba248_tmp, object->f_4)->f_78);

  if ((fvalue <= fvalue8) && ((fvalue8 = -fvalue8, fvalue8 <= fvalue)))
  {
    fvalue8 = fvalue;
  }
  return fvalue8;
  label_2:
  offset2 = offset2 + 1;

  fvalue = fvalue + (*((float *) (((void *) (((void *) entry) + (offset * 0x118))) + 0x98)));
  do
  {
    offset = offset + 1;
    if (3 < offset)
    {
      fvalue9 = 0.0f;
      if (offset2 != 0)
      {
        fvalue9 = (fvalue / ((float) offset2)) + 0.0f;
      }
      if (entry2->f_f == '\0')
      {
        if (((u8) entry2->f_6d) != '\0')
        {
          fvalue2 = object2->f_8;
          goto label_4;
        }
        label_5:
        fvalue = 0.0f;

        fvalue2 = entry->f_6d0;
        label_6:
        fvalue7 = (object2->f_0 * object2->f_0) + (object2->f_4 * object2->f_4);

        fvalue2 = (float) gen_callee_00345d7c((entry->f_6cc * entry->f_6cc) + (fvalue2 * fvalue2));
        entry = GT_LOAD_P(GenObj_rem_000ba248_tmp, object->f_8);
        if (fvalue2 < 1.388889f)
        {
          gen_callee_003458ac(gt_fpu_from_bits(entry->f_704), &frame.f_58, &frame.f_54);
          frame.f_5c = frame.f_54;
          frame.f_60 = frame.f_58;
        }
        else
        {
          fvalue3 = gen_callee2_00346430(-entry->f_6cc, entry->f_6d0);
          gen_callee2_003458ac(fvalue3, &frame.f_60, &frame.f_5c);
        }
        frame.f_60 = -frame.f_60;
        entry = GT_LOAD_P(GenObj_rem_000ba248_tmp, object->f_8);
        fvalue6 = (object2->f_0 * frame.f_5c) - (object2->f_4 * frame.f_60);
        fvalue7 = (fvalue6 * (fvalue2 * (-2.0f))) / fvalue7;
        if (entry->f_6c4 < 0.0f)
        {
          fvalue7 = -fvalue7;
        }
        fvalue2 = entry->f_6f8;
        fvalue5 = GT_LOAD_P(GenObj_rem_GenObjNest_000ba248_2, object->f_18)->f_14;
        if (GT_LOAD_P(GenObj_rem_GenObjNest_000ba248_3, object->f_14)->f_2 != '\0')
        {
          fvalue4 = (-(entry->f_6b0 - fvalue8)) / fvalue8;
          if (fvalue4 <= 1.0f)
          {
            if (fvalue4 < (-1.0f))
            {
              fvalue4 = -1.0f;
            }
            else
              if (0.0f <= fvalue4)
            {
              fvalue5 = fvalue5 * fvalue4;
              goto label_7;
            }
            if ((fvalue6 * entry2->f_24) < 0.0f)
            {
              fvalue5 = fvalue5 * fvalue4;
              goto label_7;
            }
          }
          fvalue5 = fvalue5 * 1.0f;
        }
        label_7:
        if (0.0f < fvalue7)
        {
          if (fvalue2 < fvalue7)
          {
            fvalue2 = fvalue + (fvalue5 * (fvalue7 - fvalue2));
            fvalue = fvalue2 + fvalue9;
            if (fvalue8 < fvalue2)
            {
              *object3 = fvalue2 / fvalue8;
              entry = gen_callee_000ada0c(object->f_0);
              if (((void *) 1) < (((void *) entry) - 2))
                goto label_8;
              fvalue = fvalue2 + fvalue9;
            }
          }
          else
          {
            fvalue = fvalue + fvalue9;
          }
        }
        else
          if (fvalue7 < 0.0f)
        {
          if (fvalue7 < fvalue2)
          {
            fvalue6 = -fvalue8;
            fvalue2 = fvalue - (fvalue5 * (fvalue2 - fvalue7));
            fvalue = fvalue2 + fvalue9;
            if (fvalue2 < fvalue6)
            {
              *object3 = (-fvalue2) / fvalue8;
              entry = gen_callee_000ada0c(object->f_0);
              fvalue8 = fvalue2;
              if (((void *) 1) < (((void *) entry) - 2))
              {
                fvalue8 = fvalue6;
              }
              label_8:
              fvalue = fvalue8 + fvalue9;

            }
          }
          else
          {
            fvalue = fvalue + fvalue9;
          }
        }
        else
        {
          fvalue = fvalue + fvalue9;
        }

      }
      else
      {
        fvalue2 = object2->f_8;
        label_4:
        fvalue = fvalue8;

        if (fvalue2 <= 1.3962634f)
        {
          if ((-1.3962634f) <= fvalue2)
            goto label_5;
          fvalue = -fvalue8;
        }
        if (fvalue == 0.0f)
        {
          fvalue2 = entry->f_6d0;
          goto label_6;
        }
        fvalue = fvalue + fvalue9;
      }
      if (gen_data_004df0b8 < fvalue)
      {
        fvalue = gen_data_004df0b8;
      }
      else
        if (fvalue < (-gen_data_004df0b8))
      {
        fvalue = -gen_data_004df0b8;
      }
      goto label_3;
    }
  }
  while (1 < offset);
  goto label_2;
}
