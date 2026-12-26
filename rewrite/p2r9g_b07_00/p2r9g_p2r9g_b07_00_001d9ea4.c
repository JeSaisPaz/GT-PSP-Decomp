/* GT PSP EBOOT 0x001d9ea4 - leaf helper */
#include "p2r9g_b07_00.h"
void *p2r9g_p2r9g_b07_00_001d9ea4(void *value, Arg1Object_c56dc9 *value2)
{
  Frame_001d9ea4 frame;
  LocalView_p2r9g_b07_00_001d9ea4_tmp *object_ptr;
  s32 *aux_ptr;
  u32 *temp_ptr;
  u8 *call_ptr;
  u32 offset;
  u32 state;
  object_ptr = (LocalView_p2r9g_b07_00_001d9ea4_tmp *) (((u8 *) (((void *) value2) + (((value2->s32_140 << 0x17) >> 0x1f) * (-0xc)))) + 0x100);
  state = (object_ptr->s32_8 - object_ptr->s32_4) >> 3;
  FUN_00294c1c(&frame.slot_38, state);
  if (state != 0)
  {
    offset = 0;
    do
    {
      FUN_00294c1c(&frame.slot_34, 2);
      temp_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b07_00_NestedView_001d9ea4_1, frame.slot_34)->voidptr_14);
      FUN_00283eec(&frame.slot_3c, GenBitsF32(*((u32 *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) (((void *) value2) + (((value2->s32_140 << 0x17) >> 0x1f) * (-0xc)))) + 0x104)))) + (offset * 8)))));
      if (temp_ptr != (&frame.slot_3c))
      {
        FUN_70d5_00257ad8(temp_ptr, frame.slot_3c);
      }
      FUN_002579ec(&frame.slot_3c);
      call_ptr = ((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b07_00_NestedView_001d9ea4_1, frame.slot_34)->voidptr_14)) + 4;
      FUN_00283eec(&frame.slot_40, GenBitsF32(*((u32 *) (((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) (((void *) value2) + (((value2->s32_140 << 0x17) >> 0x1f) * (-0xc)))) + 0x104)))) + (offset * 8)) + 4))));
      if (((void *) call_ptr) != (&frame.slot_40))
      {
        FUN_70d5_00257ad8(call_ptr, frame.slot_40);
      }
      FUN_002579ec(&frame.slot_40);
      object_ptr = (LocalView_p2r9g_b07_00_001d9ea4_tmp *) ((__INTPTR_TYPE__) (offset * 4));
      offset = offset + 1;
      aux_ptr = ((void *) object_ptr) + GT_LOAD_P(LocalView_p2r9g_b07_00_NestedView_001d9ea4_2, frame.slot_38)->s32_14;
      if (((void *) aux_ptr) != (&frame.slot_34))
      {
        FUN_b3b3_00257ad8(aux_ptr, GT_LOAD_P(LocalView_p2r9g_b07_00_NestedView_001d9ea4_1, frame.slot_34));
      }
      FUN_002579ec(&frame.slot_34);
    }
    while (offset < state);
  }
  thunk_FUN_03b0_00257a78(value, &frame.slot_38);
  FUN_002579ec(&frame.slot_38);
  return value;
}
