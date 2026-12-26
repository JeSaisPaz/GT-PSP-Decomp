/* GT PSP EBOOT 0x001f59c0 - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001f59c0(Arg0Object_b63d58 *object, s32 value2, u32 value3)
{
  Frame_001f59c0 frame;
  s32 offset;
  LocalView_b07_proj_03_001f59c0_ptr *object_ptr;
  if ((value2 < 0) || ((offset = GT_LOAD_FN(Vcall_001f59c0_1, GT_LOAD_P(Vtable_001f59c0_object, object->ptr_0)->ptr_1c8)(object, value2, value3), offset <= value2)))
  {
    FUN_001d36a8(&frame.slot_60);
    GT_STORE_P(frame.slot_60 , gen_tbl_004cbc90);
    FUN_001f609c(frame.slot_40);
    FUN_001f609c(frame.slot_30);
    object_ptr = GT_LOAD_P(void, object->voidptr_ac);
    if (object_ptr == GT_LOAD_P(void, object->voidptr_b0))
    {
      fn_str_vector_m_insert_aux_719b_00409100(&object->s32_a8, object_ptr, &frame.slot_60);
    }
    else
    {
      offset = 0;
      if (object_ptr != 0)
      {
        object_ptr->u32_c = frame.slot_54;
        object_ptr->u32_4 = frame.slot_5c;
        object_ptr->u32_10 = frame.slot_50;
        object_ptr->u32_14 = frame.slot_4c;
        object_ptr->u32_8 = frame.slot_58;
        object_ptr->u32_18 = frame.slot_48;
        object_ptr->u32_1c = frame.slot_44;
        GT_STORE_P(object_ptr->ptr_0 , gen_tbl_004cbc90);
        FUN_6c6e_001f6280(((void *) object_ptr) + 0x20, frame.slot_40);
        FUN_6c6e_001f6280(((void *) object_ptr) + 0x30, frame.slot_30);
        offset = object->s32_ac;
      }
      object->s32_ac = offset + 0x40;
    }
    GT_STORE_P(frame.slot_60 , gen_tbl_004cbc90);
    FUN_001f5b74(frame.slot_30);
    FUN_001f5b74(frame.slot_40);
    FUN_001d2684(&frame.slot_60);
  }
  else
  {
    offset = object->s32_a8 + (value2 * 0x40);
    FUN_755a_00409458(&object->s32_a8, offset + 0x40, offset);
  }
  return;
}
