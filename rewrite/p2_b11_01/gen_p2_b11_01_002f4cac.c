/* GT PSP EBOOT 0x002f4cac - leaf helper */
#include "p2_b11_01.h"
float gen_p2_b11_01_002f4cac(Arg0Object_3618a2 *object)
{
  Frame_002f4cac frame;
  u32 *aux_ptr;
  float *temp_ptr;
  float *call_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  call_ptr = &frame.slot_50;
  frame.slot_34 = (u32) object->u8_12;
  if ((-1) < ((s32) gen_data_004dca04))
  {
    aux_ptr = gen_arru32_004dca04;
    if (((s32) (__INTPTR_TYPE__) ((u32) ((s32) ((u32) object->u8_12)))) <= ((s32) (__INTPTR_TYPE__) gen_data_004dca04))
    {
      aux_ptr = &frame.slot_34;
    }
    frame.slot_34 = *aux_ptr;
  }
  value_f = 0.0f;
  if (0 < ((s32) frame.slot_34))
  {
    value_f = (float) FUN_0035020c(((void *) object) + 4, gen_data_004dca08);
    frame.slot_44[3] = 1.0f;
    frame.slot_30 = GenMulF(GenMulF(value_f, object->f32_0), gen_fdata_004dca1c);
    temp_ptr = &frame.slot_30;
    frame.slot_44[2] = 0.0f;
    if (frame.slot_30 <= 0.0f)
    {
      temp_ptr = (float *) (((u8 *) frame.slot_44) + 8);
    }
    value_f = *temp_ptr;
    if (1.0f <= value_f)
    {
      value_f = 1.0f;
    }
    if (0.99f < gen_data_0054326c)
    {
      frame.slot_2c[0] = 1.0f;
    }
    else
    {
      ratio_f = gen_data_0054326c;
      frame.slot_2c[0] = value_f;
      scale_f = fn_str_hbinaryreader_b592_00363720(GenBitsF32((u32) 0x40000000), gen_fdata_00543270);
      value_f = (float) fn_str_hbinaryreader_b592_00363720(value_f, scale_f);
      frame.slot_2c[0] = GenDivF(GenSubF(value_f, ratio_f), GenSubF(1.0f, ratio_f));
    }
    frame.slot_44[1] = 1.0f;
    temp_ptr = frame.slot_2c;
    frame.slot_44[0] = 0.0f;
    if (frame.slot_2c[0] <= 0.0f)
    {
      temp_ptr = frame.slot_44;
    }
    value_f = *temp_ptr;
    ratio_f = 1.0f;
    if (1.0f <= value_f)
    {
      value_f = 1.0f;
    }
    factor_f = GenMulF(GenSubF(1.0f, value_f), gt_fpu_cvt_s_w((s32) (frame.slot_34 - 1)));
    value_f = (float) fn_str_hbinaryreader_003623b4(factor_f);
    frame.slot_4c[0] = 0.0f;
    frame.slot_50 = GenAddF(GenDivF(GenSubF(GenSubF(factor_f, value_f), 0.5f), gen_fdata_004dca18), 0.5f);
    if (frame.slot_50 <= 0.0f)
    {
      call_ptr = frame.slot_4c;
    }
    factor_f = *call_ptr;
    if (1.0f <= (*call_ptr))
    {
      factor_f = ratio_f;
    }
    value_f = GenAddF(value_f, factor_f);
  }
  return value_f;
}
