/* GT PSP EBOOT 0x00340348 - leaf helper */
#include "p2r4_b13_00.h"
u32 gen_p2r4_b13_00_00340348(Arg0Object_4ad464 *object, u16 value2, u32 value3)
{
  u8 *object_bytes = (u8 *) object;
  Frame_00340348 frame;
  s16 state;
  s32 status;
  u32 result;
  s32 mode;
  mode = (s32) ((s16) value2);
  if ((mode < 0x20) && ((state = *((s16 *) ((object_bytes + (mode * 2)) + 0x948)), status = GT_LOAD_FN(Vcall_00340348_1, GT_LOAD_P(Vtable_00340348_object, object->ptr_0)->ptr_90)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3)), state == status)))
  {
    status = GT_LOAD_FN(Vcall_00340348_2, GT_LOAD_P(Vtable_00340348_object, object->ptr_0)->ptr_a0)(object);
    if (status == 0)
    {
      frame.slot_30 = 0;
      frame.slot_2c = 0;
      frame.slot_28 = (u32) value2;
      result = FUN_0033e9d0(object, 10, &frame.slot_30, 0xc, 1);
    }
    else
    {
      FUN_0033cb48(object, mode, 0);
      FUN_0033f370(object, mode, (s32) (*((s16 *) ((object_bytes + (mode * 2)) + 0x948))));
      result = 1;
    }
  }
  else
  {
    result = 0;
  }
  return result;
}
