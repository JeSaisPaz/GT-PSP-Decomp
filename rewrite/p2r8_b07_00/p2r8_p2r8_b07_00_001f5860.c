/* GT PSP EBOOT 0x001f5860 - leaf helper */
#include "p2r8_b07_00.h"
void p2r8_p2r8_b07_00_001f5860(Arg0Object_bcd4e9 *object, s32 value2, u32 value3)
{
  Frame_001f5860 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  void *aux_ptr;
  LocalView_p2r8_b07_00_001f5860_ptr *object_ptr;
  s32 state;
  if ((value2 < 0) || ((state = GT_LOAD_FN(Vcall_001f5860_1, GT_LOAD_P(Vtable_001f5860_object, object->ptr_0)->ptr_1c8)(object, value2, value3), state <= value2)))
  {
    FUN_001d36a8(&frame.slot_60);
    GT_STORE_P(frame.slot_60 , (void *) gen_tbl_004cbc90);
    FUN_001f609c(frame.slot_40);
    FUN_001f609c(frame.slot_30);
    object_ptr = GT_LOAD_P(LocalView_p2r8_b07_00_001f5860_ptr, object->ptr_ac);
    if (object_ptr == GT_LOAD_P(void, object->voidptr_b0))
    {
      fn_str_vector_m_insert_aux_00409100(&object->voidptr_a8, object_ptr, &frame.slot_60);
    }
    else
    {
      state = 0;
      aux_ptr = GT_LOAD_P(LocalView_p2r8_b07_00_001f5860_ptr, object->ptr_ac); /* original reloads ptr_ac on both paths */
      if (object_ptr != 0)
      {
        object_ptr->u32_c = frame.slot_54;
        object_ptr->u32_4 = frame.slot_5c;
        object_ptr->u32_10 = frame.slot_50;
        object_ptr->u32_14 = frame.slot_4c;
        object_ptr->u32_8 = frame.slot_58;
        object_ptr->u32_18 = frame.slot_48;
        object_ptr->u32_1c = frame.slot_44;
        GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004cbc90);
        FUN_001f6280(((void *) object_ptr) + 0x20, frame.slot_40);
        FUN_001f6280(((void *) object_ptr) + 0x30, frame.slot_30);
      }
      GT_STORE_P(object->ptr_ac , (void *) (((u8 *) aux_ptr) + 0x40));
    }
    GT_STORE_P(frame.slot_60 , (void *) gen_tbl_004cbc90);
    FUN_001f5b74(frame.slot_30);
    FUN_001f5b74(frame.slot_40);
    FUN_001d2684(&frame.slot_60);
  }
  else
  {
    aux_ptr = ((u8 *) GT_LOAD_P(void, object->voidptr_a8)) + (value2 * 0x40);
    FUN_00409458(&object->voidptr_a8, aux_ptr, aux_ptr);
  }
  return;
}
