/* GT PSP EBOOT 0x00171d44 - leaf helper */
#include "b05_ui_01.h"
void gen_b05_ui_01_00171d44(Arg0Object_e3675d *object, s32 value2, u32 value3)
{
  Frame_00171d44 frame;
  s32 offset;
  LocalView_b05_ui_01_00171d44_ptr *object_ptr;
  if ((value2 < 0) || ((offset = GT_LOAD_FN(Vcall_00171d44_1, GT_LOAD_P(Vtable_00171d44_object, object->ptr_0)->ptr_1c8)(object, value2, value3), offset <= value2)))
  {
    FUN_001d36a8(&frame.slot_40);
    object_ptr = GT_LOAD_P(void, object->voidptr_ac);
    GT_STORE_P(frame.slot_40 , gen_tbl_004c9e00);
    frame.slot_20 = 0;
    frame.slot_1c = 0;
    frame.slot_18 = 0;
    frame.slot_14 = 0;
    if (object_ptr == GT_LOAD_P(void, object->voidptr_b0))
    {
      fn_str_vector_m_insert_aux_eefd_003e9390(&object->s32_a8, object_ptr, &frame.slot_40);
    }
    else
    {
      offset = 0;
      if (object_ptr != 0)
      {
        object_ptr->u32_c = frame.slot_34;
        object_ptr->u32_10 = frame.slot_30;
        object_ptr->u32_14 = frame.slot_2c;
        object_ptr->u32_4 = frame.slot_3c;
        object_ptr->u32_8 = frame.slot_38;
        object_ptr->u32_18 = frame.slot_28;
        object_ptr->u32_1c = frame.slot_24;
        GT_STORE_P(object_ptr->ptr_0 , gen_tbl_004c9e00);
        object_ptr->u32_20 = 0;
        object_ptr->u32_24 = 0;
        object_ptr->u32_28 = 0;
        object_ptr->u32_2c = 0;
        offset = object->s32_ac;
      }
      object->s32_ac = offset + 0x30;
    }
    GT_STORE_P(frame.slot_40 , gen_tbl_004c9e00);
    FUN_001d2684(&frame.slot_40);
  }
  else
  {
    offset = object->s32_a8 + (value2 * 0x30);
    FUN_755a_003e96fc(&object->s32_a8, offset + 0x30, offset);
  }
  return;
}
