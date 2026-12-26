/* GT PSP EBOOT 0x0033ee74 - leaf helper */
#include "p2r9g_b12_01.h"
u32 p2r9g_p2r9g_b12_01_0033ee74(Arg0Object_3f205d *object, s16 value2, s16 value3, s16 value4, u32 value5, u32 value6, void *value7, u32 value8, s32 value9)
{
  Frame_0033ee74 frame;
  s32 offset;
  u32 word;
  s32 delta;
  s32 *aux_ptr;
  frame.slot_50 = (s32) value2;
  frame.slot_4c = (s32) value3;
  frame.slot_48 = (s32) value4;
  frame.slot_44 = value8 & 0xff;
  delta = GT_LOAD_FN(Vcall_0033ee74_1, GT_LOAD_P(Vtable_0033ee74_object, object->ptr_0)->ptr_98)(object);
  if ((1 < delta) && ((aux_ptr = (void *) FUN_9d48_0033abd0(((void *) object) + 0x154, frame.slot_4c), aux_ptr != 0)))
  {
    delta = 0x18;
    if (value7 != 0)
    {
      delta = (*aux_ptr) + 0x18;
    }
    offset = (s32) ((u8 *) __builtin_alloca((delta + 0x1eU) & 0xfffffff0) + 0x10 - (u8 *) frame.slot_40);
    FUN_deaa_00332018((((u8 *) frame.slot_40) + offset) + (-0x10), 0, delta);
    *((u32 *) (((u8 *) frame.slot_40) + offset)) = value5;
    *((s16 *) ((((u8 *) frame.slot_40) + offset) + (-8))) = (s16) frame.slot_50;
    *((u32 *) ((((u8 *) frame.slot_40) + offset) + 4)) = value6;
    *((s16 *) ((((u8 *) frame.slot_40) + offset) + (-6))) = (s16) frame.slot_4c;
    *((((u8 *) frame.slot_40) + offset) + (-2)) = value7 != 0;
    *((s16 *) ((((u8 *) frame.slot_40) + offset) + (-4))) = (s16) frame.slot_48;
    word = frame.slot_44;
    *((s8 *) ((((u8 *) frame.slot_40) + offset) + (-0x10))) = (s8) (-(value9 >> 0x1f));
    *((s8 *) ((((u8 *) frame.slot_40) + offset) + (-1))) = (s8) word;
    *((u32 *) ((((u8 *) frame.slot_40) + offset) + (-0xc))) = 0xffffffff;
    if (value7 != 0)
    {
      FUN_00375a88(frame.slot_38 + offset, value7, *aux_ptr);
    }
    if ((-(value9 >> 0x1f)) == 0)
    {
      delta = FUN_0033d1d4(object, value9, 0x4e27, (((u8 *) frame.slot_40) + offset) + (-0x10), delta, 1);
    }
    else
    {
      delta = FUN_0033ea90(object, 0x4e27, (((u8 *) frame.slot_40) + offset) + (-0x10), delta, 0, 1, 0, 0);
    }
    if (delta != 0)
    {
      return 1;
    }
  }
  return 0;
}
