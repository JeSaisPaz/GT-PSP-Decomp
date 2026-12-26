/* GT PSP EBOOT 0x00171c10 - leaf helper */
#include "p2r8_b05_00.h"
void p2r8_p2r8_b05_00_00171c10(Arg0Object_b99041 *object, s32 value2, u32 value3)
{
  Frame_00171c10 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  void *aux_ptr;
  LocalView_p2r8_b05_00_00171c10_ptr *object_ptr;
  s32 state;
  if ((value2 < 0) || ((state = GT_LOAD_FN(Vcall_00171c10_1, GT_LOAD_P(Vtable_00171c10_object, object->ptr_0)->ptr_1c8)(object, value2, value3), state <= value2)))
  {
    FUN_001d36a8(&frame.slot_40);
    object_ptr = GT_LOAD_P(LocalView_p2r8_b05_00_00171c10_ptr, object->ptr_ac);
    GT_STORE_P(frame.slot_40 , (void *) gen_tbl_004c9e00);
    frame.slot_20 = 0;
    frame.slot_1c = 0;
    frame.slot_18 = 0;
    frame.slot_14 = 0;
    if (object_ptr == GT_LOAD_P(void, object->voidptr_b0))
    {
      fn_str_vector_m_insert_aux_003e9390(&object->voidptr_a8, object_ptr, &frame.slot_40);
    }
    else
    {
      state = 0;
      aux_ptr = GT_LOAD_P(LocalView_p2r8_b05_00_00171c10_ptr, object->ptr_ac); /* original reloads ptr_ac on both paths at 0x171d08/0x171d0c */
      if (object_ptr != 0)
      {
        object_ptr->u32_c = frame.slot_34;
        object_ptr->u32_10 = frame.slot_30;
        object_ptr->u32_14 = frame.slot_2c;
        object_ptr->u32_4 = frame.slot_3c;
        object_ptr->u32_8 = frame.slot_38;
        object_ptr->u32_18 = frame.slot_28;
        object_ptr->u32_1c = frame.slot_24;
        GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004c9e00);
        object_ptr->u32_20 = 0;
        object_ptr->u32_24 = 0;
        object_ptr->u32_28 = 0;
        object_ptr->u32_2c = 0;
      }
      GT_STORE_P(object->ptr_ac , (void *) (((u8 *) aux_ptr) + 0x30));
    }
    GT_STORE_P(frame.slot_40 , (void *) gen_tbl_004c9e00);
    FUN_001d2684(&frame.slot_40);
  }
  else
  {
    aux_ptr = ((u8 *) GT_LOAD_P(void, object->voidptr_a8)) + (value2 * 0x30);
    FUN_003e96fc(&object->voidptr_a8, aux_ptr, aux_ptr);
  }
  return;
}
