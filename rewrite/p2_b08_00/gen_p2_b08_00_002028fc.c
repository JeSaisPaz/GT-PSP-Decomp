/* GT PSP EBOOT 0x002028fc - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_002028fc(Arg0Object_9f9bb6 *object, s32 value2, u32 value3)
{
  Frame_002028fc frame;
  s32 offset;
  LocalView_p2_b08_00_002028fc_ptr *object_ptr;
  if ((value2 < 0) || ((offset = GT_LOAD_FN(Vcall_002028fc_1, GT_LOAD_P(Vtable_002028fc_object, object->ptr_0)->ptr_1c8)(object, value2, value3), offset <= value2)))
  {
    FUN_001d36a8(&frame.slot_80);
    object_ptr = GT_LOAD_P(void, object->voidptr_ac);
    frame.slot_40 = 0x3f800000;
    frame.slot_30 = 0xffffffff;
    GT_STORE_P(frame.slot_80 , gen_tbl_004cbf88);
    frame.slot_54 = 0x3f800000;
    frame.slot_58 = 0x3f800000;
    frame.slot_5c = 0x3f800000;
    frame.slot_60 = 0x3f800000;
    frame.slot_50 = 0xffffffff;
    frame.slot_34 = 0x3f800000;
    frame.slot_38 = 0x3f800000;
    frame.slot_3c = 0x3f800000;
    if (object_ptr == GT_LOAD_P(void, object->voidptr_b0))
    {
      fn_str_vector_m_insert_aux_eefd_0040d600(&object->s32_a8, object_ptr, &frame.slot_80);
    }
    else
    {
      offset = 0;
      if (object_ptr != 0)
      {
        object_ptr->u32_c = frame.slot_74;
        object_ptr->u32_4 = frame.slot_7c;
        object_ptr->u32_10 = frame.slot_70;
        object_ptr->u32_14 = frame.slot_6c;
        object_ptr->u32_8 = frame.slot_78;
        object_ptr->u32_18 = frame.slot_68;
        object_ptr->u32_1c = frame.slot_64;
        GT_STORE_P(object_ptr->ptr_0 , gen_tbl_004cbf88);
        FUN_0043_0016018c(((void *) object_ptr) + 0x20, &frame.slot_60);
        object_ptr->u32_30 = frame.slot_50;
        FUN_0043_0016018c(((void *) object_ptr) + 0x40, &frame.slot_40);
        object_ptr->u32_50 = frame.slot_30;
        offset = object->s32_ac;
      }
      object->s32_ac = offset + 0x60;
    }
    GT_STORE_P(frame.slot_80 , gen_tbl_004cbf88);
    FUN_001d2684(&frame.slot_80);
  }
  else
  {
    offset = object->s32_a8 + (value2 * 0x60);
    FUN_755a_0040da30(&object->s32_a8, offset + 0x60, offset);
  }
  return;
}
