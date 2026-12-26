/* GT PSP EBOOT 0x000c4ae8 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000c4ae8_op(float fvalue, float fvalue2, GenObj_rem_arg2_a67ba5 *value3)
{
  GenFrame_000c4ae8 frame;
  s32 offset;
  GenObj_rem_000c4ae8_tmp2 *entry;
  s32 word;
  s32 handle;
  u32 result;
  s32 offset2;
  s32 index;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
  s32 cursor;
  fvalue6 = GenSubF(fvalue2, fvalue);
  offset = gen_callee_dfe6f6_000cec30(GT_LOAD_P(void, value3->f_4_ptr), 6);
  if (offset == 0)
  {
    value3->f_8 = 0;
  }
  else
    if (fvalue6 < 0.0f)
  {
    value3->f_8 = 0;
  }
  else
  {
    frame.f_5c = 9;
    offset = gen_callee_e57705_fix56a5bb_000cec30(GT_LOAD_P(void, value3->f_4_ptr), 9);
    result = value3->f_4;
    if (offset == 0)
    {
      frame.f_5c = 2;
      offset = gen_callee_e57705_000cec30(result, 2);
      if (offset == 0)
      {
        frame.f_5c = 6;
      }
      result = value3->f_4;
    }
    frame.f_60 = 8;
    offset = gen_callee_e57705_000cec30(result, 8);
    if (offset == 0)
    {
      frame.f_60 = 1;
      offset = gen_callee_e57705_fix56a5bb_000cec30(GT_LOAD_P(void, value3->f_4_ptr), 1);
      if (offset == 0)
      {
        frame.f_60 = 6;
      }
    }
    offset = gt_fpu_trunc_w(GenDivF(fvalue6, 5.0f));
    value3->f_ac8 = offset;
    if (offset < 1)
    {
      value3->f_ac8_u32 = 1;
    }
    GT_STORE_P(value3->f_acc , 0);
    if (0 < value3->f_ac8)
    {
      fvalue6 = 5.0f;
      offset = 0;
      do
      {
        fvalue7 = GenAddF(fvalue, GenMulF(gt_fpu_cvt_s_w(offset), fvalue6));
        if (fvalue2 < fvalue7)
        {
          fvalue7 = fvalue2;
        }
        fvalue4 = GenAddF(fvalue7, fvalue6);
        if (fvalue2 < GenAddF(fvalue7, fvalue6))
        {
          fvalue4 = fvalue2;
        }
        gen_callee_9cbcd8_000cf2e0(fvalue7, &frame.f_c8, GT_LOAD_P(void, value3->f_4_ptr), frame.f_5c);
        gen_callee_9cbcd8_000cf2e0(fvalue4, &frame.f_bc, GT_LOAD_P(void, value3->f_4_ptr), frame.f_5c);
        gen_callee_9cbcd8_000cf2e0(fvalue7, &frame.f_b0, GT_LOAD_P(void, value3->f_4_ptr), frame.f_60);
        gen_callee_9cbcd8_000cf2e0(fvalue4, &frame.f_a4, GT_LOAD_P(void, value3->f_4_ptr), frame.f_60);
        frame.f_98 = frame.f_b0;
        frame.f_94 = frame.f_ac;
        frame.f_90 = frame.f_a8;
        gen_callee_f13ed3_00346a68(&frame.f_98, &frame.f_98, &frame.f_c8);
        frame.f_8c = frame.f_a4;
        frame.f_88 = frame.f_a0;
        frame.f_84 = frame.f_9c;
        gen_callee_f13ed3_00346a68(&frame.f_8c, &frame.f_8c, &frame.f_bc);
        fvalue7 = (float) gen_callee_5996a8_00346720(&frame.f_98);
        fvalue7 = GenSqrtF(fvalue7);
        fvalue4 = (float) gen_callee_5996a8_00346720(&frame.f_8c);
        fvalue5 = (float) gen_callee_5996a8_00346720(&frame.f_98);
        gen_callee_5bf273_003465e8(GenDivF(1.0f, GenSqrtF(fvalue5)), &frame.f_98);
        fvalue5 = (float) gen_callee_5996a8_00346720(&frame.f_8c);
        gen_callee_5bf273_003465e8(GenDivF(1.0f, GenSqrtF(fvalue5)), &frame.f_8c);
        value3->f_ac4 = gt_fpu_trunc_w(GenDivF(fvalue7, fvalue6));
        if (gt_fpu_trunc_w(GenDivF(fvalue7, fvalue6)) < 1)
        {
          value3->f_ac4_u32 = 1;
        }
        if (value3->f_ac4 < 0)
        {
          handle = value3->f_acc_s32;
        }
        else
        {
          handle = 0;
          do
          {
            offset2 = 0;
            index = handle;
            do
            {
              offset2 = offset2 + 1;
              fvalue3 = GenMulF((float) index, fvalue6);
              fvalue5 = fvalue7;
              if (fvalue3 <= fvalue7)
              {
                fvalue5 = fvalue3;
              }
              fvalue8 = GenSqrtF(fvalue4);
              if (fvalue3 <= GenSqrtF(fvalue4))
              {
                fvalue8 = fvalue3;
              }
              frame.f_d4 = frame.f_98;
              frame.f_d0 = frame.f_94;
              frame.f_cc = frame.f_90;
              gen_callee_5bf273_003465e8(fvalue5, &frame.f_d4);
              frame.f_80 = frame.f_c8;
              frame.f_7c = frame.f_c4;
              frame.f_78 = frame.f_c0;
              gen_callee_dd9125_00346a34(&frame.f_80, &frame.f_80, &frame.f_d4);
              frame.f_e0 = frame.f_8c;
              frame.f_dc = frame.f_88;
              frame.f_d8 = frame.f_84;
              gen_callee_5bf273_003465e8(fvalue8, &frame.f_e0);
              frame.f_74 = frame.f_bc;
              frame.f_70 = frame.f_b8;
              frame.f_6c = frame.f_b4;
              gen_callee_dd9125_00346a34(&frame.f_74, &frame.f_74, &frame.f_e0);
              gen_callee_5bd148_000c496c(value3, &frame.f_80);
              gen_callee_5bd148_000c496c(value3, &frame.f_74);
              cursor = value3->f_acc_s32;
              entry = ((void *) (((void *) value3) + (cursor * 0xc))) + 0x250;
              if (((s32) (((u32) cursor))) < 0x8c)
              {
                value3->f_acc_s32 = cursor + 1;
                entry->f_4 = frame.f_80;
                entry->f_8 = frame.f_7c;
                entry->f_c = frame.f_78;
                cursor = value3->f_acc_s32;
                entry = ((void *) (((void *) value3) + (cursor * 0xc))) + 0x250;
                if (((s32) (((u32) cursor))) < 0x8c)
                {
                  value3->f_acc_s32 = cursor + 1;
                  entry->f_4 = frame.f_74;
                  entry->f_8 = frame.f_70;
                  entry->f_c = frame.f_6c;
                }
              }
              index = handle + offset2;
            }
            while (offset2 != 2);
            handle = handle + 1;
          }
          while (handle <= value3->f_ac4);
          handle = value3->f_acc_s32;
        }
        if (((s32) (((u32) handle))) < 0x8c)
        {
          entry = ((void *) (((void *) value3) + (handle * 0xc))) + 0x250;
          value3->f_acc_s32 = handle + 1;
          entry->f_4 = frame.f_a4;
          entry->f_8 = frame.f_a0;
          entry->f_c = frame.f_9c;
          handle = value3->f_acc_s32;
          if (((s32) (((u32) handle))) < 0x8c)
          {
            entry = ((void *) (((void *) value3) + (handle * 0xc))) + 0x250;
            value3->f_acc_s32 = handle + 1;
            entry->f_4 = frame.f_bc;
            entry->f_8 = frame.f_b8;
            entry->f_c = frame.f_b4;
            handle = value3->f_acc_s32;
            if (((s32) (((u32) handle))) < 0x8c)
            {
              entry = ((void *) (((void *) value3) + (handle * 0xc))) + 0x250;
              value3->f_acc_s32 = handle + 1;
              entry->f_4 = frame.f_bc;
              entry->f_8 = frame.f_b8;
              entry->f_c = frame.f_b4;
              handle = value3->f_acc_s32;
              if (((s32) (((u32) handle))) < 0x8c)
              {
                entry = ((void *) (((void *) value3) + (handle * 0xc))) + 0x250;
                value3->f_acc_s32 = handle + 1;
                entry->f_4 = frame.f_bc;
                entry->f_8 = frame.f_b8;
                entry->f_c = frame.f_b4;
              }
            }
            handle = value3->f_ac8;
          }
          else
          {
            handle = value3->f_ac8;
          }
        }
        else
        {
          handle = value3->f_ac8;
        }
        offset = offset + 1;
      }
      while (((s32) (((u32) offset))) < ((s32) (((u32) handle))));
    }
  }
  return;
}
