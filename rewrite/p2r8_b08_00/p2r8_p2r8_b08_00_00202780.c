/* GT PSP EBOOT 0x00202780 - leaf helper */
#include "p2r8_b08_00.h"
void p2r8_p2r8_b08_00_00202780(Arg0Object_6dcad2 *object, s32 value2, u32 value3)
{
  Frame_00202780 frame;
  void *aux_ptr;
  LocalView_p2r8_b08_00_00202780_ptr *object_ptr;
  s32 state;
  if ((value2 < 0) || ((state = GT_LOAD_FN(Vcall_00202780_1, GT_LOAD_P(Vtable_00202780_object, object->ptr_0)->ptr_1c8)(object, value2, value3), state <= value2)))
  {
    FUN_001d36a8(&frame.slot_80);
    object_ptr = GT_LOAD_P(LocalView_p2r8_b08_00_00202780_ptr, object->ptr_ac);
    frame.slot_40 = 0x3f800000;
    frame.slot_30 = 0xffffffff;
    GT_STORE_P(frame.slot_80 , (void *) gen_tbl_004cbf88);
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
      fn_str_vector_m_insert_aux_0040d600(&object->voidptr_a8, object_ptr, &frame.slot_80);
    }
    else
    {
      state = 0;
      if (object_ptr != 0)
      {
        object_ptr->u32_c = frame.slot_74;
        object_ptr->u32_4 = frame.slot_7c;
        object_ptr->u32_10 = frame.slot_70;
        object_ptr->u32_14 = frame.slot_6c;
        object_ptr->u32_8 = frame.slot_78;
        object_ptr->u32_18 = frame.slot_68;
        object_ptr->u32_1c = frame.slot_64;
        GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004cbf88);
        FUN_0016018c(((void *) object_ptr) + 0x20, &frame.slot_60);
        object_ptr->u32_30 = frame.slot_50;
        FUN_0016018c(((void *) object_ptr) + 0x40, &frame.slot_40);
        object_ptr->u32_50 = frame.slot_30;
      }
      aux_ptr = GT_LOAD_P(LocalView_p2r8_b08_00_00202780_ptr, object->ptr_ac);
      GT_STORE_P(object->ptr_ac , (void *) (((u8 *) aux_ptr) + 0x60));
    }
    GT_STORE_P(frame.slot_80 , (void *) gen_tbl_004cbf88);
    FUN_001d2684(&frame.slot_80);
  }
  else
  {
    aux_ptr = ((u8 *) GT_LOAD_P(void, object->voidptr_a8)) + (value2 * 0x60);
    FUN_0040da30(&object->voidptr_a8, aux_ptr, aux_ptr);
  }
  return;
}
