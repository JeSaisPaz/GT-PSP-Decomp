/* GT PSP EBOOT 0x000a9d60 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u32 r2_rem_000a9d60_op(GenObj_rem_arg0_473b86 *value, GenObj_rem_arg1_47396a *value2)
{
  GenFrame_000a9d60 frame;
  GenObj_rem_000a9d60_tmp *entry;
  s32 offset;
  GenObj_rem_000a9d60_tmp3 *entry2;
  s32 offset2;
  s32 state;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  s32 word;
  if (GenAbsF(GenSubF(value->f_10, value2->f_10)) <= 4.0f)
  {
    fvalue4 = GenSubF(value2->f_54, value->f_4c);
    fvalue3 = GenSubF(value2->f_58, value->f_50);
    if (0.0f <= fvalue4)
    {
      if (fvalue3 < 0.0f)
      {
        return 0;
      }
      if (GenAddF(value2->f_5c, value->f_5c) < fvalue4)
      {
        return 0;
      }
      if (GenAddF(value2->f_60, value->f_60) < fvalue3)
      {
        return 0;
      }
      frame.f_bc = value2->f_30;
      frame.f_c0 = value2->f_2c;
      gen_callee_96176e_00346c30(&frame.f_c0, &frame.f_c0, ((void *) value) + 0x2c);
      fvalue3 = (float) gen_callee_762690_00346708(&frame.f_c0);
      frame.f_b4 = value2->f_c;
      frame.f_b8 = value2->f_8;
      gen_callee_96176e_00346c30(&frame.f_b8, &frame.f_b8, ((void *) value) + 8);
      frame.f_b0 = frame.f_b8;
      fvalue4 = GenSubF(GenMulF(GenNegF(frame.f_b8), frame.f_c0), GenMulF(frame.f_b4, frame.f_bc));
      frame.f_ac = frame.f_b4;
      if (0.0f < fvalue4)
      {
        if (fvalue3 <= fvalue4)
        {
          gen_callee_3171eb_00346c0c(&frame.f_b0, &frame.f_b0, &frame.f_c0);
        }
        else
        {
          frame.f_c8 = frame.f_c0;
          frame.f_c4 = frame.f_bc;
          gen_callee_8d6dfe_00346560(GenDivF(fvalue4, fvalue3), &frame.f_c8);
          gen_callee_3171eb_00346c0c(&frame.f_b0, &frame.f_b0, &frame.f_c8);
        }
      }
      fvalue3 = (float) gen_callee_762690_00346708(&frame.f_b0);
      if (GenAddF(value->f_3c4, value2->f_3c4) < GenSqrtF(fvalue3))
      {
        return 0;
      }
      frame.f_a8 = value2->f_1c;
      frame.f_a4 = value2->f_20;
      state = -1;
      fvalue4 = 0.0f;
      gen_callee_96176e_00346c30(&frame.f_a8, &frame.f_a8, ((void *) value) + 0x1c);
      fvalue = value->f_14;
      fvalue6 = value2->f_14;
      fvalue5 = GenSubF(value2->f_28, value->f_28);
      gen_callee_057fd9_00363c24(GenNegF(fvalue), &frame.f_110, &frame.f_10c);
      frame.f_60 = -1;
      fvalue7 = 0.0f;
      gen_callee_057fd9_00363c24(GenNegF(value->f_28), &frame.f_108, &frame.f_104);
      frame.f_9c = GenAddF(GenMulF(frame.f_b8, frame.f_110), GenMulF(frame.f_10c, frame.f_b4));
      frame.f_a0 = GenSubF(GenMulF(frame.f_b8, frame.f_10c), GenMulF(frame.f_b4, frame.f_110));
      frame.f_94 = GenAddF(GenMulF(frame.f_a8, frame.f_108), GenMulF(frame.f_104, frame.f_a4));
      frame.f_98 = GenSubF(GenMulF(frame.f_a8, frame.f_104), GenMulF(frame.f_a4, frame.f_108));
      fvalue3 = 2.0f;
      offset2 = 0;
      gen_callee_258e26_00363c24(GenSubF(fvalue6, fvalue), &frame.f_100, &frame.f_fc);
      gen_callee_258e26_00363c24(fvalue5, &frame.f_f8, &frame.f_f4);
      entry2 = (void *) value2;
      do
      {
        if (entry2->f_84 == 0)
        {
          entry = ((void *) (((void *) value2) + (offset2 * 0x28))) + 0x280;
          fvalue5 = entry->f_8;
          fvalue = entry->f_4;
          frame.f_8c = GenAddF(GenMulF(fvalue, frame.f_100), GenMulF(fvalue5, frame.f_fc));
          frame.f_90 = GenSubF(GenMulF(fvalue, frame.f_fc), GenMulF(fvalue5, frame.f_100));
          frame.f_84 = GenAddF(GenMulF(fvalue, frame.f_f8), GenMulF(fvalue5, frame.f_f4));
          frame.f_88 = GenSubF(GenMulF(fvalue, frame.f_f4), GenMulF(fvalue5, frame.f_f8));
          offset = 0;
          gen_callee_3171eb_00346c0c(&frame.f_90, &frame.f_90, &frame.f_a0);
          gen_callee_3171eb_00346c0c(&frame.f_88, &frame.f_88, &frame.f_98);
          do
          {
            entry = (GenObj_rem_000a9d60_tmp *) (void *) (((u8 *) value) + (offset * 0x28) + 0x280);
            fvalue5 = GenAddF(GenAddF(GenMulF(frame.f_88, entry->f_14), GenMulF(frame.f_84, entry->f_18)), entry->f_1c);
            fvalue = GenAddF(GenAddF(GenMulF(frame.f_90, entry->f_14), GenMulF(frame.f_8c, entry->f_18)), entry->f_1c);
            if ((fvalue5 <= 0.0f) && (0.0f <= fvalue))
            {
              frame.f_d0 = entry->f_4_u32;
              frame.f_cc = entry->f_8_u32;
              gen_callee_f5ccf1_00346c30(&frame.f_d0, &frame.f_d0, &frame.f_90);
              frame.f_80 = frame.f_d0;
              frame.f_7c = frame.f_cc;
              frame.f_d8 = entry->f_c;
              frame.f_d4 = entry->f_10;
              gen_callee_f5ccf1_00346c30(&frame.f_d8, &frame.f_d8, &frame.f_90);
              frame.f_78 = frame.f_d8;
              frame.f_74 = frame.f_d4;
              frame.f_e0 = frame.f_88;
              frame.f_dc = frame.f_84;
              gen_callee_04f9fe_00346c30(&frame.f_e0, &frame.f_e0, &frame.f_90);
              frame.f_6c = frame.f_dc;
              frame.f_70 = frame.f_e0;
              fvalue6 = (float) gen_callee_9615a4_00346bec(&frame.f_80, &frame.f_70);
              fvalue2 = (float) gen_callee_9615a4_00346bec(&frame.f_78, &frame.f_70);
              if (((0.0f <= fvalue6) || (0.0f <= fvalue2)) && ((fvalue6 <= 0.0f) || (fvalue2 <= 0.0f)))
              {
                fvalue6 = 1.0f;
                if (GenSubF(fvalue, fvalue5) != 0.0f)
                {
                  fvalue6 = GenDivF(fvalue, GenSubF(fvalue, fvalue5));
                }
                fvalue = GenAddF(value->f_4, GenMulF(fvalue6, GenSubF(value->f_18, value->f_4)));
                if (((0.0f <= fvalue) && (fvalue <= 1.0f)) && (fvalue < fvalue3))
                {
                  frame.f_f0 = frame.f_70;
                  frame.f_ec = frame.f_6c;
                  gen_callee_f0a5b3_00346560(fvalue6, &frame.f_f0);
                  frame.f_e8 = frame.f_90;
                  frame.f_e4 = frame.f_8c;
                  frame.f_60 = offset;
                  gen_callee_3171eb_00346c0c(&frame.f_e8, &frame.f_e8, &frame.f_f0);
                  state = offset2;
                  fvalue3 = fvalue;
                  fvalue4 = frame.f_e4;
                  fvalue7 = frame.f_e8;
                }
              }
            }
            offset = offset + 1;
            word = offset * 8;
          }
          while (offset != 8);
        }
        offset2 = offset2 + 1;
        entry2 = ((void *) entry2) + 0x44;
      }
      while (offset2 != 8);
      if (state < 0)
      {
        return 0;
      }
      if ((value->f_439 != '\0') && (value->f_3c8 < fvalue3))
      {
        return 0;
      }
      value->f_3c8 = fvalue3;
      value->f_3cc = frame.f_60;
      value->f_3d0 = state;
      value->f_3f0 = fvalue7;
      value->f_3f4 = fvalue4;
      value->f_439 = 1;
      GT_STORE_P(value->f_3d4_ptr3 , (void *) value2);
      if (frame.f_60 < 3)
      {
        value->f_43c = 1;
      }
      else
        if ((frame.f_60 - 4U) < 3)
      {
        value->f_43d = 1;
      }
      if (value->f_3d0 < 4)
      {
        value2->f_43c = 1;
        return 1;
      }
      value2->f_43d = 1;
      return 1;
    }
  }
  return 0;
}
