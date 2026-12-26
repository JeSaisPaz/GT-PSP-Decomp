/* GT PSP EBOOT 0x00362fbc - leaf helper */
#include "p2_b13_01.h"
float gen_p2_b13_01_00362fbc(float fvalue, float fvalue2)
{
  Frame_00362fbc frame;
  s32 state;
  s32 status;
  s32 *aux_ptr;
  u32 *temp_ptr;
  float value_f;
  s32 mode;
  value_f = fn_str_hbinaryreader_00366844(fvalue, fvalue2);
  status = gen_data_00492698;
  if (gen_data_00492698 == (-1))
  {
    return value_f;
  }
  state = FUN_0036acb0(fvalue2);
  if (state != 0)
  {
    return value_f;
  }
  mode = FUN_0036acb0(fvalue);
  if (mode != 0)
  {
    return value_f;
  }
  if (fvalue2 != 0.0f)
  {
    return value_f;
  }
  if (fvalue != 0.0f)
  {
    return value_f;
  }
  frame.slot_48 = (u32) FUN_0036cf28(fvalue);
  frame.slot_40 = (u32) FUN_0036cf28(fvalue2);
  frame.slot_50 = 1;
  GT_STORE_P(frame.slot_4c , (void *) gen_str_004b1e4c);
  frame.slot_30 = 0;
  frame.slot_38 = 0;
  frame.slot_34 = 0;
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
