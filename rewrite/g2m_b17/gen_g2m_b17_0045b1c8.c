/* GT PSP EBOOT 0x0045b1c8 - leaf helper */
#include "g2m_b17.h"
u64 gen_g2m_b17_0045b1c8(u32 value, Arg1Object_98dc67 *object2, Arg2Object_bef09d *value3, u32 value4, u32 value5, s8 value6, s8 value7)
{
  Frame_0045b1c8 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  LocalView_g2m_b17_0045b1c8_ptr *object_ptr;
  u32 state;
  s32 offset;
  u8 *aux_ptr;
  u8 word;
  LocalView_g2m_b17_0045b1c8_ptr3 *item_ptr;
  s32 status = 0; /* original s7 is unwritten on the early error path; 0 matches the allowed deterministic choice. */
  s32 mode;
  (void) value;
  (void) value4;
  frame.slot_48 = (s32) value6;
  frame.slot_44 = (s32) value7;
  item_ptr = (void *) GT_LOAD_P(LocalView_g2m_b17_0045b1c8_ptr3, object2->ptr_0);
  frame.slot_50 = (u32) object2->u8_4;
  frame.slot_4c = value5;
  object_ptr = (void *) FUN_91c7_00360c80(&value3->ptr_6c);
  state = FUN_003582b0(gen_arrs32_00573478);
  if ((GT_LOAD_P(LocalView_g2m_b17_0045b1c8_ptr, value3->ptr_6c)->u32_8 <= state) || ((status = *((s32 *) ((state * 4) + GT_LOAD_P(void, GT_LOAD_P(LocalView_g2m_b17_0045b1c8_ptr, value3->ptr_6c)->voidptr_4))), status == 0)))
  {
    FUN_003569fc();
  }
  if (((s8) object_ptr->s32_1c) == '\0')
  {
    offset = 0;
    aux_ptr = (void *) frame.slot_154;
    do
    {
      *aux_ptr = (s8) offset;
      offset = offset + 1;
      aux_ptr = frame.slot_154 + offset;
    }
    while (offset != 0x100);
    GT_LOAD_FN(Vcall_0045b1c8_1, GT_LOAD_P(Vtable_0045b1c8_ptr, object_ptr->ptr_0)->ptr_1c)(object_ptr, frame.slot_154, frame.slot_154 + 0x100, ((s32) ((__INTPTR_TYPE__) object_ptr)) + 0x1d);
    object_ptr->u8_1c = 1;
    offset = FUN_00332170(frame.slot_154, ((u8 *) object_ptr) + 0x1d, 0x100);
    if (offset == 0)
    {
      frame.slot_160 = GT_LOAD_FN(Vcall_0045b1c8_2, GT_LOAD_P(Vtable_0045b1c8_ptr, object_ptr->ptr_0)->ptr_18)(object_ptr, 0x25);
    }
    else
    {
      object_ptr->u8_1c = 2;
      frame.slot_160 = GT_LOAD_FN(Vcall_0045b1c8_2, GT_LOAD_P(Vtable_0045b1c8_ptr, object_ptr->ptr_0)->ptr_18)(object_ptr, 0x25);
    }
    frame.slot_15f = (u8) frame.slot_48;
    if (frame.slot_44 != 0)
      goto label_1;
    label_2:
    frame.slot_15e = 0;

  }
  else
  {
    frame.slot_160 = object_ptr->u8_42;
    if (frame.slot_44 == 0)
    {
      frame.slot_15f = (u8) frame.slot_48;
      goto label_2;
    }
    label_1:
    frame.slot_15d = 0;

    frame.slot_15f = (u8) frame.slot_44;
    frame.slot_15e = (u8) frame.slot_48;
  }
  FUN_0035d010(status, frame.slot_1f0, 0x80, &frame.slot_160, frame.slot_4c);
  mode = FUN_00331f60(frame.slot_1f0);
  if (frame.slot_50 == 0)
  {
    offset = GT_LOAD_FN(Vcall_0045b1c8_3, GT_LOAD_P(Vtable_0045b1c8_ptr3, item_ptr->ptr_0)->ptr_30)(item_ptr, frame.slot_1f0, mode);
    word = 1;
    if (mode != offset)
      goto label_3;
  }
  word = (u8) frame.slot_50;
  label_3:
  frame.slot_158 = (((u32) (((u32) GenLoadLE(&frame.slot_158, 1, 3)) & 16777215)) << 8) | (((u32) word) & 255);

  return (((u64) frame.slot_158) << 32) | ((u32) ((__UINTPTR_TYPE__) item_ptr));
}
