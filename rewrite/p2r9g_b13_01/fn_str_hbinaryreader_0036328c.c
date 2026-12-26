/* GT PSP EBOOT 0x0036328c - leaf helper */
#include "p2r9g_b13_01.h"
float fn_str_hbinaryreader_0036328c(float value, float fvalue2)
{
  Frame_0036328c frame;
  s32 state;
  s32 status;
  u32 *aux_ptr;
  s32 *temp_ptr;
  float value_f;
  u64 result;
  s32 mode;
  value_f = FUN_00366d94(value, fvalue2);
  status = gen_data_00492698;
  if ((((gen_data_00492698 == (-1)) || ((state = FUN_0036acb0(fvalue2), state != 0))) || ((mode = FUN_0036acb0(value), mode != 0))) || (fvalue2 != 0.0f))
  {
    return value_f;
  }
  frame.slot_50 = 1;
  GT_STORE_P(frame.slot_4c , (void *) gen_str_004b1e5c);
  frame.slot_30 = 0;
  result = FUN_0036cf28(value);
  frame.slot_48 = result;
  frame.slot_40 = (u32) FUN_0036cf28(fvalue2);
  if (status == 0)
  {
    label_1:
    frame.slot_38 = result;

    status = FUN_0036a524(&frame.slot_50);
    result = frame.slot_38;
    if (status != 0)
      goto label_2;
  }
  else
  {
    frame.slot_38 = FUN_0036d720(0, 0, 0, 0);
    result = frame.slot_38;
    if (status != 2)
      goto label_1;
  }
  aux_ptr = (void *) FUN_00373d40();
  *aux_ptr = 0x21;
  result = frame.slot_38;
  label_2:
  GenStoreLE(&frame.slot_38, 4, 4, (u64) ((u32) (((u64) result) >> 0x20)));

  GenStoreLE(&frame.slot_38, 0, 4, (u64) ((u32) result));
  if (frame.slot_30 == 0)
  {
    value_f = FUN_0036dec8((u32) frame.slot_38, (u32) GenLoadLE(&frame.slot_38, 4, 4));
    frame.slot_38 = result;
  }
  else
  {
    temp_ptr = (void *) FUN_7699_00373d40((u32) frame.slot_38);
    frame.slot_38 = result;
    *temp_ptr = frame.slot_30;
    value_f = FUN_0036dec8((u32) frame.slot_38, (u32) GenLoadLE(&frame.slot_38, 4, 4));
  }
  return value_f;
}
