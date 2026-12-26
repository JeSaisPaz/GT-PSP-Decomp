/* GT PSP EBOOT 0x00363418 - leaf helper */
#include "p2_b13_01.h"
float gen_p2_b13_01_00363418(float fvalue)
{
  Frame_00363418 frame;
  s32 state;
  s32 status;
  u32 *aux_ptr;
  s32 *temp_ptr;
  float value_f;
  value_f = fn_str_hbinaryreader_00366f7c(fvalue);
  status = gen_data_00492698;
  if (((gen_data_00492698 == (-1)) || ((state = FUN_0036acb0(fvalue), state != 0))) || (0.0f < fvalue))
  {
    return value_f;
  }
  GT_STORE_P(frame.slot_4c , gen_arru8_004b1e64);
  frame.slot_30 = 0;
  frame.slot_48 = (u32) FUN_0036cf28(fvalue);
  if (status == 0)
  {
    frame.slot_38 = gen_data_004b2608;
    frame.slot_34 = gen_data_004b260c;
  }
  else
  {
    frame.slot_34 = gen_data_00492694 ^ 0x80000000;
    frame.slot_38 = gen_data_00492690;
  }
  frame.slot_40 = frame.slot_48;
  if (fvalue == 0.0f)
  {
    frame.slot_50 = 2;
    if (status == 2)
    {
      aux_ptr = FUN_00373d40();
      *aux_ptr = 0x22;
      goto label_1;
    }
    label_2:
    status = FUN_0036a524(&frame.slot_50);

    if (status != 0)
      goto label_1;
  }
  else
  {
    frame.slot_50 = 1;
    if (status != 2)
      goto label_2;
  }
  aux_ptr = FUN_00373d40();
  *aux_ptr = 0x21;
  label_1:
  if (frame.slot_30 == 0)
  {
    value_f = FUN_9332_0036dec8(frame.slot_38, frame.slot_34);
  }
  else
  {
    temp_ptr = FUN_7699_00373d40(frame.slot_38);
    *temp_ptr = frame.slot_30;
    value_f = FUN_9332_0036dec8(frame.slot_38, frame.slot_34);
  }

  return value_f;
}
