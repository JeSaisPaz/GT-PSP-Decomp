/* GT PSP EBOOT 0x00362e88 - leaf helper */
#include "p2_b13_01.h"
float fn_str_hbinaryreader_00362e88(float value)
{
  Frame_00362e88 frame;
  s32 state;
  s32 status;
  s32 *aux_ptr;
  u32 *temp_ptr;
  float value_f;
  float scale_f;
  value_f = fn_str_hbinaryreader_00366500(value);
  status = gen_data_00492698;
  if (((gen_data_00492698 == (-1)) || ((state = FUN_0036acb0(value), state != 0))) || ((scale_f = (float) FUN_003623a4(value), !((gen_fdata_004b22b8) < (scale_f)))))
  {
    return value_f;
  }
  frame.slot_50 = 1;
  GT_STORE_P(frame.slot_4c , (void *) gen_str_004b1e44);
  frame.slot_30 = 0;
  frame.slot_48 = (u32) FUN_0036cf28(value);
  frame.slot_38 = 0;
  frame.slot_34 = 0;
  frame.slot_40 = frame.slot_48;
  if (status != 2)
  {
    status = FUN_0036a524(&frame.slot_50);
    if (status != 0)
      goto label_1;
  }
  temp_ptr = FUN_00373d40();
  *temp_ptr = 0x21;
  label_1:
  if (frame.slot_30 == 0)
  {
    value_f = FUN_9332_0036dec8(frame.slot_38, frame.slot_34);
  }
  else
  {
    aux_ptr = FUN_7699_00373d40(frame.slot_38);
    *aux_ptr = frame.slot_30;
    value_f = FUN_9332_0036dec8(frame.slot_38, frame.slot_34);
  }

  return value_f;
}
