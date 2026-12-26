/* GT PSP EBOOT 0x00177fec - leaf helper */
#include "p2r2_b05_00.h"
u32 fn_str_hvariable_00177fec(u32 value, u32 value2, s32 value3, u32 value4)
{
  Frame_00177fec frame;
  s32 result;
  u32 call_result;
  FnPtr_00177fec_ptr word;
  (void) value;
  (void) value2;
  FUN_00174000(frame.slot_28, gt_ptr_from_u32(value2));
  if (0 < value3)
  {
    FUN_002592d4(&frame.slot_2c, value4);
    if (GT_LOAD_P(LocalView_p2r2_b05_00_00177fec_obj1, frame.slot_2c) == 0)
    {
      FUN_00257b7c(gen_str_0049f2cc);
    }
    result = frame.slot_28[0];
    word = GT_LOAD_FN(FnPtr_00177fec_ptr, GT_LOAD_P(Vtable_00177fec_obj1, GT_LOAD_P(LocalView_p2r2_b05_00_00177fec_obj1, frame.slot_2c)->ptr_0)->ptr_c4);
    if (frame.slot_28[0] == 0)
    {
      FUN_00257b7c(gen_str_0049ef94);
    }
    call_result = FUN_001748a8(result);
    FUN_00281b1c(frame.slot_30, call_result);
    (*word)(GT_LOAD_P(LocalView_p2r2_b05_00_00177fec_obj1, frame.slot_2c), frame.slot_30);
    FUN_002579ec(frame.slot_30);
    FUN_002579ec(&frame.slot_2c);
  }
  if (frame.slot_28[0] == 0)
  {
    FUN_00257b7c(gen_str_0049ef94);
  }
  FUN_00177c08(frame.slot_28[0]);
  return FUN_4202_002579ec(frame.slot_28);
}
