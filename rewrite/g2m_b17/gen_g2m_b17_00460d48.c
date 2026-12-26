/* GT PSP EBOOT 0x00460d48 - leaf helper */
#include "g2m_b17.h"
u64 gen_g2m_b17_00460d48(u32 value, Arg1Object_cd63f9 *object2, Arg1Object_cd63f9 *object3, s8 value4, s32 value5, void *value6, u32 value7)
{
  Frame_00460d48 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  s32 offset;
  u64 word;
  u8 *aux_ptr;
  LocalView_g2m_b17_00460d48_ptr2 *object_ptr;
  s32 delta;
  u32 *temp_ptr;
  s32 distance;
  u64 data_word;
  frame.slot_174 = object2->u32_4;
  frame.slot_178 = object2->u32_0;
  frame.slot_180 = object3->u32_0;
  frame.slot_17c = object3->u32_4;
  frame.slot_4c = value7;
  object_ptr = (void *) FUN_00360c80(value5 + 0x6c);
  GT_STORE_P(frame.slot_18c , (void *) gen_arru8_005734a4);
  if (value4 == '\0')
  {
    frame.slot_170 = FUN_0098_0045dc54(value, &frame.slot_178, &frame.slot_180, value5, value6, &frame.slot_18c);
  }
  else
  {
    frame.slot_170 = FUN_0098_0045f7bc(value, &frame.slot_178, &frame.slot_180, value5, value6, &frame.slot_18c);
  }
  aux_ptr = (void *) GT_LOAD_P(u8, frame.slot_18c);
  distance = *((s32 *) (GT_LOAD_P(u8, frame.slot_18c) + (-0xc)));
  word = frame.slot_170;
  data_word = frame.slot_170; /* original holds the word loaded before the distance==0 branch */
  frame.slot_60 = frame.slot_170;
  if (distance == 0)
    goto label_1;
  offset = (s32) ((u8 *) __builtin_alloca((distance + 0x1eU) & 0xfffffff0) - (u8 *) frame.slot_190);
  GT_STORE_P(frame.slot_50 , (void *) (GT_LOAD_P(u8, frame.slot_18c) + distance));
  if (((s8) object_ptr->s32_1c) == '\x01')
  {
    FUN_00375a88(frame.slot_190 + offset, GT_LOAD_P(u8, frame.slot_18c), GT_LOAD_P(u8, frame.slot_50) - GT_LOAD_P(u8, frame.slot_18c));
  }
  else
  {
    if (((s8) object_ptr->s32_1c) == '\0')
    {
      delta = 0;
      do
      {
        frame.slot_168[delta] = (s8) delta;
        delta = delta + 1;
      }
      while (delta != 0x100);
      GT_LOAD_FN(Vcall_00460d48_1, GT_LOAD_P(Vtable_00460d48_ptr2, object_ptr->ptr_0)->ptr_1c)(object_ptr, frame.slot_168, frame.slot_68, ((s32) ((__INTPTR_TYPE__) object_ptr)) + 0x1d);
      object_ptr->u8_1c = 1;
      delta = FUN_00332170(frame.slot_168, ((u8 *) object_ptr) + 0x1d, 0x100);
      if (delta != 0)
      {
        object_ptr->u8_1c = 2;
        GT_LOAD_FN(Vcall_00460d48_1, GT_LOAD_P(Vtable_00460d48_ptr2, object_ptr->ptr_0)->ptr_1c)(object_ptr, aux_ptr, GT_LOAD_P(u8, frame.slot_50), frame.slot_190 + offset);
        goto label_2;
      }
    }
    GT_LOAD_FN(Vcall_00460d48_1, GT_LOAD_P(Vtable_00460d48_ptr2, object_ptr->ptr_0)->ptr_1c)(object_ptr, aux_ptr, GT_LOAD_P(u8, frame.slot_50), frame.slot_190 + offset);
  }
  label_2:
  fn_str_basic_string_assign_fix474b0b_00470dd8(frame.slot_4c, frame.slot_190 + offset, distance);

  data_word = frame.slot_170;
  label_1:
  GenStoreLE(&frame.slot_170, 4, 4, (u64) ((u32) (((u64) data_word) >> 0x20)));

  GenStoreLE(&frame.slot_170, 0, 4, (u64) ((u32) data_word));
  temp_ptr = (void *) (GT_LOAD_P(u8, frame.slot_18c) + (-0xc));
  frame.slot_184 = (u32) GenLoadLE(&frame.slot_170, 4, 4);
  if (temp_ptr != gen_arru32_00573498)
  {
    frame.slot_188 = (u32) frame.slot_170;
    frame.slot_170 = data_word;
    distance = FUN_0035c804(GT_LOAD_P(u8, frame.slot_18c) + (-4), 0xffffffff);
    if (distance < 1)
    {
      thunk_FUN_fc43_00360654(temp_ptr, frame.slot_190);
      GenStoreLE(&frame.slot_170, 0, 4, (u64) frame.slot_188);
    }
    else
    {
      GenStoreLE(&frame.slot_170, 0, 4, (u64) frame.slot_188);
    }
  }
  return (((u64) frame.slot_184) << 32) | ((u32) frame.slot_170);
}
