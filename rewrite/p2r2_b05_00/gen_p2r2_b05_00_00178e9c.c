/* GT PSP EBOOT 0x00178e9c - leaf helper */
#include "p2r2_b05_00.h"
u32 gen_p2r2_b05_00_00178e9c(Arg0Object_06c8b5 *value, u32 value2, u32 value3, Arg3Object_6ddb10 *value4)
{
  Frame_00178e9c frame;
  s8 state;
  LocalView_p2r2_b05_00_00178e9c_ptr *object_ptr;
  s32 offset;
  u32 result;
  LocalView_p2r2_b05_00_00178e9c_ptr2 *item_ptr;
  u32 call_result;
  u32 delta;
  u32 out_value;
  u32 status_value;
  FUN_0031beb8(frame.slot_268);
  GT_STORE_P(frame.slot_268[0] , gen_tbl_004ca018);
  object_ptr = FUN_0031c0f0();
  state = GT_LOAD_FN(Vcall_00178e9c_1, GT_LOAD_P(Vtable_00178e9c_ptr, object_ptr->ptr_0)->ptr_18)(object_ptr, value2, frame.slot_268);
  out_value = 0;
  if (state != '\0')
  {
    out_value = 0x20;
    if ((frame.slot_260 & 0x22) == 0)
    {
      out_value = 0;
    }
    if ((frame.slot_260 & 0x11) != 0)
    {
      out_value = out_value | 0x40;
    }
    if ((frame.slot_260 & 0x44) != 0)
    {
      out_value = out_value | 0x80;
    }
    if ((frame.slot_260 & 0x88) != 0)
    {
      out_value = out_value | 0x100;
    }
  }
  frame.slot_26c = 0xffffffff;
  GT_STORE_P(frame.slot_270 , gen_tbl_004ca048);
  object_ptr = FUN_0031b028();
  offset = GT_LOAD_FN(Vcall_00178e9c_1, GT_LOAD_P(Vtable_00178e9c_ptr, object_ptr->ptr_0)->ptr_18)(object_ptr, value2, &frame.slot_270);
  if ((offset != 0) && ((offset = FUN_e520_001a6544(value3), offset == 0)))
  {
    FUN_001a65a0(value3);
  }
  offset = FUN_4fae_001a6910(gt_ptr_from_u32(value3));
  if ((offset == 0) || ((value4->u32_138 & 0x80) == 0))
  {
    offset = FUN_00178460(value, value2, value3, 0, 0);
    call_result = 1;
    if (offset == 0)
    {
      call_result = 0;
    }
  }
  else
  {
    call_result = 0;
  }
  if (state != '\0')
  {
    FUN_001a695c(value3, &frame.slot_278, &frame.slot_274);
    if (frame.slot_258 != 0)
    {
      for (offset = 1; frame.slot_258 != offset; offset = offset + 1)
      {
      }

    }
    if (frame.slot_154 != 0)
    {
      delta = 0;
      do
      {
        result = FUN_0031c078(frame.slot_268, delta);
        call_result = frame.slot_278;
        status_value = frame.slot_274;
        item_ptr = FUN_00257c20(0x3c, 4);
        FUN_001d2378(gt_fpu_from_bits(call_result), gt_fpu_from_bits(status_value), item_ptr, value3, value4, result, out_value, 0);
        GT_STORE_P(item_ptr->ptr_0 , gen_tbl_004c5888);
        GT_STORE_P(frame.slot_280 , item_ptr);
        thunk_FUN_32e0_00257ab8(frame.slot_27c, &frame.slot_280);
        FUN_0017383c(value, frame.slot_27c);
        FUN_002579ec(frame.slot_27c);
        delta = delta + 1;
      }
      while (delta < frame.slot_154);
      call_result = 1;
      value->u32_17c = 0xffffff;
    }
  }
  return call_result;
}
