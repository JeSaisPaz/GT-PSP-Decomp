/* GT PSP EBOOT 0x001f1660 - leaf helper */
#include "p2r9_b07_00.h"
void fn_str_mfocusleaveevent_001f1660(u32 value, u32 value2, s32 value3, s32 value4)
{
  Frame_001f1660 frame;
  LocalView_p2r9_b07_00_001f1660_tmp *object_ptr;
  (void) value;
  (void) value2;
  if (value3 == 2)
  {
    FUN_001f1620(&frame.slot_30, gt_ptr_from_u32(value2));
    FUN_001a7370(&frame.slot_2c, value4);
    FUN_70d5_00165244(frame.slot_28, value4 + 4);
    object_ptr = GT_LOAD_P(LocalView_p2r9_b07_00_001f1660_tmp, frame.slot_30);
    if (GT_LOAD_P(LocalView_p2r9_b07_00_001f1660_tmp, frame.slot_30) == 0)
    {
      FUN_00257b7c(gen_str_004a42d8);
    }
    object_ptr->u32_1c = frame.slot_2c;
    if (GT_LOAD_P(LocalView_p2r9_b07_00_001f1660_tmp, frame.slot_30) == 0)
    {
      FUN_00257b7c(gen_str_004a42d8);
    }
    object_ptr = 0;
    if (GT_LOAD_P(LocalView_p2r9_b07_00_001f1660_tmp, frame.slot_28[0]) != 0)
    {
      FUN_1eba_00257a08(GT_LOAD_P(LocalView_p2r9_b07_00_001f1660_tmp, frame.slot_28[0]));
      object_ptr = GT_LOAD_P(LocalView_p2r9_b07_00_001f1660_tmp, frame.slot_28[0]);
    }
    if (GT_LOAD_P(LocalView_p2r9_b07_00_001f1660_tmp, frame.slot_30)->s32_20 != 0)
    {
      FUN_af41_00257930(GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9_b07_00_001f1660_tmp, frame.slot_30)->ptr_20));
    }
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9_b07_00_001f1660_tmp, frame.slot_30)->ptr_20 , object_ptr);
    FUN_002579ec(frame.slot_28);
    FUN_002579ec(&frame.slot_2c);
    FUN_002579ec(&frame.slot_30);
  }
  return;
}
