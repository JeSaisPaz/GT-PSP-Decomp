/* GT PSP EBOOT 0x00367afc - leaf helper */
#include "gen_bulk2_33_h.h"

s32 gen_33_h_00367afc(float fvalue, GenObj_33_h_arg1_0e669a *object2)
{
  GenFrame_00367afc frame;
  float *handle;
  s32 offset;
  s32 offset2;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  fvalue3 = gen_data_004b2494;
  fvalue2 = gen_data_004b248c;
  handle = &frame.f_20;
  frame.f_1c[1] = GenAbsF(fvalue);
  if (gt_fpu_bits(frame.f_1c[1]) < 0x3f490fd9)
  {
    object2->f_0 = fvalue;
    offset2 = 0;
    object2->f_4 = 0.0f;
  }
  else
    if (gt_fpu_bits(frame.f_1c[1]) < 0x4016cbe4)
  {
    if (((s32) gt_fpu_bits(fvalue)) < 1)
    {
      fvalue4 = fvalue + gen_data_004b2488;
      if ((gt_fpu_bits(fvalue) & 0x7ffffff0) == 0x3fc90fd0)
      {
        fvalue4 = fvalue4 + gen_data_004b2490;
        offset2 = -1;
        fvalue2 = fvalue4 + gen_data_004b2494;
        object2->f_0 = fvalue2;
        object2->f_4 = (fvalue4 - fvalue2) + fvalue3;
      }
      else
      {
        offset2 = -1;
        fvalue3 = fvalue4 + gen_data_004b248c;
        object2->f_0 = fvalue3;
        object2->f_4 = (fvalue4 - fvalue3) + fvalue2;
      }
    }
    else
    {
      fvalue4 = fvalue - gen_data_004b2488;
      if ((gt_fpu_bits(fvalue) & 0x7ffffff0) != 0x3fc90fd0)
      {
        fvalue3 = fvalue4 - gen_data_004b248c;
        object2->f_0 = fvalue3;
        object2->f_4 = (fvalue4 - fvalue3) - fvalue2;
        return 1;
      }
      fvalue4 = fvalue4 - gen_data_004b2490;
      offset2 = 1;
      fvalue2 = fvalue4 - gen_data_004b2494;
      object2->f_0 = fvalue2;
      object2->f_4 = (fvalue4 - fvalue2) - fvalue3;
    }
  }
  else
  {
    offset = ((s32) gt_fpu_bits(frame.f_1c[1])) >> 0x17;
    if (gt_fpu_bits(frame.f_1c[1]) < 0x43490f81)
    {
      fvalue2 = (float) gen_callee_003623a4(fvalue);
      offset2 = (s32) ((fvalue2 * gen_data_004b2498) + gen_data_004b249c);
      fvalue4 = (float) offset2;
      fvalue3 = fvalue4 * gen_data_004b248c;
      fvalue2 = fvalue2 + (fvalue4 * gen_data_004b24a0);
      if ((offset2 < 0x20) && ((gt_fpu_bits(fvalue) & 0x7fffff00) != (*((u32 *) (((void *) gen_arru32_0049254c) + (offset2 * 4))))))
      {
        object2->f_0 = fvalue2 - fvalue3;
      }
      else
      {
        object2->f_0 = fvalue2 - fvalue3;
        if (8 < ((s32) (offset - ((gt_fpu_bits(fvalue2 - fvalue3) & 0x7fffffffu) >> 0x17))))
        {
          fvalue5 = fvalue2 - (fvalue4 * gen_data_004b2490);
          fvalue3 = (fvalue4 * gen_data_004b2494) - ((fvalue2 - fvalue5) - (fvalue4 * gen_data_004b2490));
          object2->f_0 = fvalue5 - fvalue3;
          fvalue2 = fvalue5;
          if (0x19 < ((s32) (offset - ((gt_fpu_bits(fvalue5 - fvalue3) & 0x7fffffffu) >> 0x17))))
          {
            fvalue2 = fvalue5 - (fvalue4 * gen_data_004b24a4);
            fvalue3 = (fvalue4 * gen_data_004b24a8) - ((fvalue5 - fvalue2) - (fvalue4 * gen_data_004b24a4));
            object2->f_0 = fvalue2 - fvalue3;
          }
        }
      }
      fvalue3 = (fvalue2 - object2->f_0) - fvalue3;
      object2->f_4 = fvalue3;
      if (((s32) gt_fpu_bits(fvalue)) < 0)
      {
        offset2 = -offset2;
        object2->f_0 = -object2->f_0;
        object2->f_4 = -fvalue3;
      }
    }
    else
      if (gt_fpu_bits(frame.f_1c[1]) < 0x7f800000)
    {
      frame.f_1c[1] = GenBitsF32(gt_fpu_bits(frame.f_1c[1]) + ((offset + (-0x86)) * (-0x800000)));
      do
      {
        *handle = (float) ((s32) frame.f_1c[1]);
        handle = ((void *) handle) + 4;
        frame.f_1c[1] = (frame.f_1c[1] - ((float) ((s32) frame.f_1c[1]))) * gen_data_004b24ac;
      }
      while (handle != &frame.f_1c[1]);
      offset2 = 3;
      while (1)
      {
        fvalue2 = *handle;
        handle = ((void *) handle) + (-4);
        if (fvalue2 != 0.0f)
          break;
        offset2 = offset2 + (-1);
      }

      offset2 = gen_callee_003696b4(&frame.f_20, object2, offset + (-0x86), offset2, 2, gen_arru8_00492238);
      if (((s32) gt_fpu_bits(fvalue)) < 0)
      {
        offset2 = -offset2;
        object2->f_0 = -object2->f_0;
        object2->f_4 = -object2->f_4;
      }
    }
    else
    {
      offset2 = 0;
      object2->f_0 = fvalue - fvalue;
      object2->f_4 = fvalue - fvalue;
    }
  }
  return offset2;
}
