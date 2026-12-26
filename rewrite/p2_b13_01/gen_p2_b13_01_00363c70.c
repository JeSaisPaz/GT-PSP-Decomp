/* GT PSP EBOOT 0x00363c70 - leaf helper */
#include "p2_b13_01.h"
float gen_p2_b13_01_00363c70(float fvalue)
{
  Frame_00363c70 frame;
  s32 state;
  u32 *aux_ptr;
  s32 status;
  s32 *temp_ptr;
  float value_f;
  s32 mode;
  value_f = fn_str_hbinaryreader_00367e8c(fvalue);
  status = gen_data_00492698;
  if (((gen_data_00492698 == (-1)) || ((state = FUN_0036ac94(value_f), state != 0))) || ((mode = FUN_0036ac94(fvalue), mode == 0)))
  {
    return value_f;
  }
  frame.slot_50 = 3;
  GT_STORE_P(frame.slot_4c , (void *) gen_str_004b1e7c);
  frame.slot_30 = 0;
  frame.slot_48 = (u32) FUN_0036cf28(fvalue);
  frame.slot_40 = frame.slot_48;
  if (status == 0)
  {
    if (0.0f < fvalue)
    {
      frame.slot_38 = gen_data_004b2630;
      frame.slot_34 = gen_data_004b2634;
    }
    else
    {
      frame.slot_38 = gen_data_004b2638;
      frame.slot_34 = gen_data_004b263c;
    }
    label_1:
    status = FUN_0036a524(&frame.slot_50);

    if (status != 0)
      goto label_2;
  }
  else
  {
    if (0.0f < fvalue)
    {
      frame.slot_34 = gen_data_00492694;
    }
    else
    {
      frame.slot_34 = gen_data_00492694 ^ 0x80000000;
    }
    frame.slot_38 = gen_data_00492690;
    if (status != 2)
      goto label_1;
  }
  aux_ptr = FUN_00373d40();
  *aux_ptr = 0x22;
  label_2:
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
