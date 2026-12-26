/* GT PSP EBOOT 0x00340420 - leaf helper */
#include "p2r4_b13_00.h"
u32 gen_p2r4_b13_00_00340420(Arg0Object_16bf98 *object, u16 value2, u32 value3, u32 value4)
{
  u8 *object_bytes = (u8 *) object;
  Frame_00340420 frame;
  s16 state;
  u16 result;
  s32 status;
  u32 call_result;
  s32 mode;
  mode = (s32) ((s16) value2);
  if ((mode < 0x20) && ((state = *((s16 *) ((object_bytes + (mode * 2)) + 0x948)), status = GT_LOAD_FN(Vcall_00340420_1, GT_LOAD_P(Vtable_00340420_object, object->ptr_0)->ptr_90)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), value4), state != status)))
  {
    status = GT_LOAD_FN(Vcall_00340420_2, GT_LOAD_P(Vtable_00340420_object, object->ptr_0)->ptr_a0)(object);
    if (status == 0)
    {
      frame.slot_30 = 0;
      frame.slot_28 = (u32) value2;
      frame.slot_2c = 0;
      result = GT_LOAD_FN(Vcall_00340420_1, GT_LOAD_P(Vtable_00340420_object, object->ptr_0)->ptr_90)(object, 0, 0, 0);
      frame.slot_28 = (((u32) ((u16) result)) << 16) | ((u16) frame.slot_28);
      call_result = FUN_0033e9d0(object, 9, &frame.slot_30, 0xc, 1);
    }
    else
      if ((*((s16 *) ((object_bytes + (mode * 2)) + 0x948))) == 0)
    {
      state = GT_LOAD_FN(Vcall_00340420_1, GT_LOAD_P(Vtable_00340420_object, object->ptr_0)->ptr_90)(object, 0, 0, 0);
      FUN_0033cb48(object, mode, (s32) state);
      FUN_0033f370(object, mode, (s32) (*((s16 *) ((object_bytes + (mode * 2)) + 0x948))));
      call_result = 1;
    }
    else
    {
      call_result = 0;
    }
  }
  else
  {
    call_result = 0;
  }
  return call_result;
}
