/* GT PSP EBOOT 0x000bbe70 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

GenObj_rem_000bbe70_tmp4 *r2_rem_000bbe70_op(GenObj_rem_arg0_50e2a1 *value, GenObj_rem_arg1_0e669a *object2)
{
  GenFrame_000bbe70 frame;
  u8 offset;
  s8 offset2;
  GenObj_rem_000bbe70_tmp *entry;
  u32 *handle;
  u32 offset3;
  u16 word;
  GenObj_rem_000bbe70_tmp3 *entry2;
  GenObj_rem_000bbe70_tmp4 *entry3;
  void *handle2;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
  entry = GT_LOAD_P(GenObj_rem_000bbe70_tmp, value->f_8);
  entry2 = GT_LOAD_P(GenObj_rem_000bbe70_tmp3, value->f_24);
  frame.f_54 = entry->f_10;
  frame.f_50 = entry->f_14;
  frame.f_4c = entry->f_18;
  fvalue8 = gen_callee_d9fabe_000b831c(value);
  fvalue = (float) gen_callee_b5e84d_000bb1fc(fvalue8, value, entry2->f_10_u8, entry2->f_11, &frame.f_54, object2);
  if (0.0f < entry2->f_20)
  {
    gen_callee_fbb736_000bb1fc(fvalue, value, entry2->f_15_u8, entry2->f_11, &frame.f_54, &frame.f_5c);
    if (((u8) GT_LOAD_P(GenObj_rem_GenObjNest_000bbe70_1, value->f_14)->f_8) == '\x01')
    {
      offset3 = gen_callee_f611cc_000c0a08(value);
      fvalue3 = 2.0f;
      if (offset3 != 0)
      {
        fvalue3 = GenMulF((float) (100 - offset3), 0.01f);
        fvalue3 = GenAddF(fvalue3, fvalue3);
      }
      if (entry2->f_58 <= fvalue3)
      {
        offset2 = entry2->f_10;
        if (offset2 != '\x02')
        {
          fvalue4 = entry2->f_5c;
          goto label_1;
        }
      }
      else
      {
        fvalue4 = entry2->f_5c;
        label_1:
        if ((fvalue3 < fvalue4) || ((offset2 = '\x01', entry2->f_10 != '\x01')))
        {
          fvalue3 = (float) gen_callee_077832_00345d7c(GenAddF(GenMulF(GenSubF(object2->f_0, frame.f_5c), GenSubF(object2->f_0, frame.f_5c)), GenMulF(GenSubF(object2->f_4, frame.f_58), GenSubF(object2->f_4, frame.f_58))));
          fvalue4 = GenMulF(GT_LOAD_P(GenObj_rem_GenObjNest_000bbe70_1, value->f_14)->f_78, GT_LOAD_P(GenObj_rem_000bbe70_tmp, value->f_8)->f_4f4);
          if (fvalue3 < fvalue4)
          {
            fvalue3 = 0.0f;
            entry2->f_20 = GenBitsF32((u32) 0);
          }
          else
          {
            fvalue3 = GenSubF(entry2->f_20, GenDivF(fvalue4, fvalue3));
            entry2->f_20 = fvalue3;
            if (fvalue3 < 0.0f)
            {
              fvalue3 = 0.0f;
              entry2->f_20 = GenBitsF32((u32) 0);
            }
          }
          goto label_2;
        }

      }
      if (entry2->f_58 < 0.4f)
      {
        if (offset2 != '\x02')
        {
          fvalue3 = entry2->f_5c;
          goto label_3;
        }
        offset2 = entry2->f_15;
        label_4:
        if (((u8) (offset2 - 8U)) < 2)
        {
          fvalue3 = entry2->f_20;
        }
        else
          if (offset3 < 0x4b)
        {
          gen_callee_284712_000bb978(offset2, 0, value);
          fvalue3 = entry2->f_20;
        }
        else
        {
          fvalue3 = entry2->f_20;
        }

      }
      else
      {
        fvalue3 = entry2->f_5c;
        label_3:
        if (fvalue3 < 0.4f)
        {
          if (offset2 == '\x01')
          {
            offset2 = entry2->f_15;
            goto label_4;
          }
          fvalue3 = entry2->f_20;
        }
        else
        {
          fvalue3 = entry2->f_20;
        }

      }
    }
    else
    {
      fvalue3 = entry2->f_20;
    }
    label_2:
    fvalue4 = GenAddF(GenMulF(GenSubF(frame.f_5c, object2->f_0), fvalue3), object2->f_0);

    fvalue3 = GenAddF(GenMulF(GenSubF(frame.f_58, object2->f_4), fvalue3), object2->f_4);
    object2->f_0 = fvalue4;
    object2->f_4 = fvalue3;
  }
  else
  {
    fvalue4 = object2->f_0;
    fvalue3 = object2->f_4;
  }
  entry = GT_LOAD_P(GenObj_rem_000bbe70_tmp, value->f_8);
  if ((entry->f_3 == '\x02') || (entry->f_e != '\0'))
  {
    word = entry2->f_2;
    if ((entry2->f_94 != '\0') || ((word & 2) != 0))
      goto label_5;
    entry3 = 0;
    if (entry2->f_f != '\0')
      goto label_6;
    if (entry2->f_6d == '\0')
    {
      if (1 < ((u8) (entry2->f_10 - 3U)))
      {
        entry3 = GT_LOAD_P(GenObj_rem_000bbe70_tmp4, value->f_28);
        gen_callee_672f78_000b4f38(entry3, GT_LOAD_P(void, value->f_2c_ptr));
        entry = gen_callee_30c997_000b1da4(entry3);
        if (entry == 0)
        {
          entry = GT_LOAD_P(GenObj_rem_000bbe70_tmp, value->f_8);
          word = entry2->f_2;
        }
        else
        {
          if (entry3->f_198 == 0)
          {
            entry3 = 0;
          }
          else
          {
            gen_callee_34e290_000b1e68(&frame.f_5c, entry3);
            fvalue6 = GenSubF(frame.f_5c, frame.f_54);
            fvalue7 = GenSubF(GenNegF(frame.f_58), frame.f_50);
            fvalue5 = GenAddF(GenMulF(fvalue6, fvalue6), GenMulF(fvalue7, fvalue7));
            frame.f_60 = gen_callee_4ddb84_00346430(GenNegF(fvalue6), fvalue7);
            fvalue2 = (float) gen_callee_a24511_0013860c(&frame.f_60, value->f_2c + 0x10);
            if (16.0f < fvalue5)
            {
              if (GenAbsF(fvalue2) < 0.17453292f)
              {
                if (GenMulF(fvalue, fvalue) < fvalue5)
                {
                  if (0.0f < fvalue)
                  {
                    if ((entry3->f_198 != 1) || (fvalue5 < 40000.0f))
                    {
                      entry3 = (GenObj_rem_000bbe70_tmp4 *) 1;
                      fvalue4 = (float) gen_callee_077832_00345d7c(fvalue5);
                      fvalue3 = GenMulF(fvalue7, GenDivF(fvalue, fvalue4));
                      fvalue4 = GenMulF(fvalue6, GenDivF(fvalue, fvalue4));
                    }
                    else
                    {
                      entry3 = 0;
                    }
                    goto label_7;
                  }
                  entry = (void *) GT_LOAD_P(void, entry3->f_198_ptr);
                }
                else
                {
                  entry = (void *) GT_LOAD_P(void, entry3->f_198_ptr);
                }
                entry3 = 0;
                if (entry != ((void *) 1))
                {
                  fvalue2 = 10.0f;
                  if (fvalue <= 10.0f)
                  {
                    fvalue2 = fvalue;
                  }
                  if (4.0f < fvalue5)
                  {
                    entry3 = (GenObj_rem_000bbe70_tmp4 *) 1;
                    fvalue = (float) gen_callee_077832_00345d7c(fvalue5);
                    fvalue3 = GenMulF(fvalue7, GenDivF(fvalue2, fvalue));
                    fvalue4 = GenMulF(fvalue6, GenDivF(fvalue2, fvalue));
                  }
                  else
                  {
                    entry3 = 0;
                  }
                }
              }
              else
              {
                entry3 = 0;
              }
            }
            else
            {
              entry3 = 0;
            }
          }
          label_7:
          if (((((s32) entry2->f_96) - 1U) & 0xff) < 2)
          {
            entry = GT_LOAD_P(GenObj_rem_000bbe70_tmp, value->f_8);
          }
          else
          {
            if (entry2->f_96 != 5)
            {
              entry = GT_LOAD_P(GenObj_rem_000bbe70_tmp, value->f_8);
              word = entry2->f_2;
              goto label_6;
            }
            entry = GT_LOAD_P(GenObj_rem_000bbe70_tmp, value->f_8);
          }

          word = entry2->f_2;
        }
      }
      goto label_5;
    }
    offset = entry2->f_a3;
  }
  else
  {
    word = entry2->f_2;
    label_5:
    entry3 = 0;

    label_6:
    offset = entry2->f_a3;

  }
  fvalue = 0.0f;
  if (0x77 < offset)
  {
    fvalue = GenDivF((float) (offset - 0x78), 60.0f);
  }
  if ((word & 1) == 0)
  {
    offset2 = entry->f_3;
  }
  else
  {
    if (fvalue < 0.4f)
    {
      fvalue = 0.4f;
    }
    offset2 = entry->f_3;
  }
  if (offset2 == '\0')
  {
    entry2->f_90 = 0;
  }
  else
    if (entry3 == 0)
  {
    if (0.0f < fvalue)
    {
      if (entry2->f_51 == (-1))
      {
        gen_callee_608230_000b8574(fvalue, value, &frame.f_54, object2);
      }
      else
      {
        entry2->f_90 = 0;
      }
    }
    else
    {
      entry2->f_90 = 0;
    }
  }
  else
  {
    entry2->f_90 = 0;
  }
  if (((GT_LOAD_P(GenObj_rem_GenObjNest_000bbe70_1, value->f_14)->f_9 == '\0') || (entry2->f_f != '\0')) || (entry2->f_6d != '\0'))
  {
    fvalue = entry2->f_7c;
    if (entry3 == 0)
      goto label_8;
  }
  else
  {
    if (entry3 == 0)
    {
      gen_callee_0e9624_000bb3bc(value, &frame.f_54, object2);
      fvalue = entry2->f_7c;
      label_8:
      if (0.0f < fvalue)
      {
        entry2->f_7c = GenNegF(GenSubF(1.0f, fvalue));
        handle2 = GT_LOAD_P(void, value->f_1c);
        handle = gen_callee_6e8e86_000db13c(value->f_c, value->f_10);
        offset3 = gen_callee_ced69b_000b7ed4(gt_fpu_from_bits(*handle), gt_fpu_from_bits(GT_LOAD_P(GenObj_rem_000bbe70_tmp, value->f_8)->f_10_u32), gt_fpu_from_bits(GT_LOAD_P(GenObj_rem_000bbe70_tmp, value->f_8)->f_14_u32), handle2, 0);
        if (offset3 == entry2->f_10_u8)
        {
          fvalue4 = object2->f_0;
        }
        else
        {
          gen_callee_284712_000bb978(offset3, 0, value);
          fvalue4 = object2->f_0;
        }
      }
      else
        if (fvalue < 0.0f)
      {
        fvalue = GenAddF(fvalue, GT_LOAD_P(GenObj_rem_000bbe70_tmp, value->f_8)->f_4f4);
        entry2->f_7c = fvalue;
        if (0.0f < fvalue)
        {
          entry2->f_7c = GenBitsF32((u32) 0);
        }
        fvalue4 = GenAddF(GenMulF(GenNegF(entry2->f_7c), GenSubF(entry2->f_80, object2->f_0)), object2->f_0);
        object2->f_4 = GenAddF(GenMulF(GenNegF(entry2->f_7c), GenSubF(entry2->f_84, object2->f_4)), object2->f_4);
        object2->f_0 = fvalue4;
      }
      else
      {
        fvalue4 = object2->f_0;
      }

      goto label_9;
    }
    fvalue = entry2->f_7c;
  }
  if (fvalue < 0.0f)
  {
    entry2->f_7c = GenAddF(fvalue, 1.0f);
  }
  else
    if (0.0f < fvalue)
  {
    fvalue = GenSubF(fvalue, GT_LOAD_P(GenObj_rem_000bbe70_tmp, value->f_8)->f_4f4);
    entry2->f_7c = fvalue;
    if (fvalue <= 0.0f)
    {
      entry2->f_7c = GenBitsF32((u32) 0x3c23d70a);
    }
  }
  else
  {
    entry2->f_7c = GenBitsF32((u32) 0x3f800000);
  }
  entry2->f_80 = fvalue4;
  entry2->f_84 = fvalue3;
  fvalue = entry2->f_7c;
  fvalue4 = GenAddF(GenMulF(GenSubF(object2->f_0, fvalue4), fvalue), fvalue4);
  object2->f_0 = fvalue4;
  object2->f_4 = GenAddF(fvalue3, GenMulF(GenSubF(object2->f_4, fvalue3), fvalue));
  label_9:
  entry2->f_3c = GenAddF(frame.f_54, fvalue4);

  entry2->f_40 = GenAddF(frame.f_50, object2->f_4);
  return entry3;
}
