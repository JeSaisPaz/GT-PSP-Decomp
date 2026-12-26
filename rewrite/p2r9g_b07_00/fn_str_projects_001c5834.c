/* GT PSP EBOOT 0x001c5834 - leaf helper */
#include "p2r9g_b07_00.h"
void fn_str_projects_001c5834(Arg0Object_6ed366 *object)
{
  Frame_001c5834 frame;
  u32 word;
  u32 value;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  u32 bits;
  u32 code_word;
  void *aux_ptr;
  LocalView_p2r9g_b07_00_001c5834_tmp9 *object_ptr;
  FnPtr_001c5834_ptr token;
  void *temp_ptr;
  void *call_ptr;
  void *data_ptr;
  u8 *object_bytes = (u8 *) object;
  FUN_00272acc(object);
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004b7888);
  GT_STORE_P(object->ptr_24 , (void *) (&object->u32_18));
  GT_STORE_P(object->ptr_20 , (void *) (&object->u32_18));
  object->u32_28 = 0;
  object->u32_18 = 0;
  object->u32_1c = 0;
  GT_STORE_P(object->ptr_30 , (void *) (&object->ptr_30));
  object->u32_2c = 0;
  GT_STORE_P(object->ptr_34 , (void *) (&object->ptr_30));
  thunk_FUN_00257ab8(((void *) object) + 0x38, gen_arrs32_004f2ed8);
  FUN_00265b3c(frame.slot_18, gen_str_004a23ac);
  aux_ptr = (void *) FUN_00257c20(0x38, 4);
  FUN_0027a914(aux_ptr, frame.slot_18);
  GT_STORE_P(frame.slot_14 , (void *) aux_ptr);
  thunk_FUN_6c6e_00272ab4(((void *) object) + 0x3c, &frame.slot_14);
  FUN_00265d68(frame.slot_18);
  FUN_00265b3c(frame.slot_20, gen_str_004a23bc);
  temp_ptr = (void *) FUN_00257c20(0x38, 4);
  FUN_0027a914(temp_ptr, frame.slot_20);
  frame.slot_1c = (u32) ((__UINTPTR_TYPE__) temp_ptr);
  thunk_FUN_6c6e_00272ab4((Arg0Object_6ed366 *) (object_bytes + 64), &frame.slot_1c);
  FUN_00265d68(frame.slot_20);
  code_word = gen_data_00488c90;
  bits = gen_data_00488c8c;
  raw_word = gen_data_00488c88;
  field_value = gen_data_00488c84;
  data_word = gen_data_00488c80;
  value = gen_data_00488c7c;
  word = gen_data_00488c78;
  call_ptr = GT_LOAD_P(void, gen_ptr_00488c74);
  object->u8_46 = 1;
  object->u8_44 = 0;
  object->u8_45 = 0;
  object->u8_47 = 0;
  GT_STORE_P(object->ptr_58 , (Arg0Object_6ed366 *) (object_bytes + 76));
  object->u32_5c = 0;
  object->u32_4c = 0;
  object->u32_50 = 0;
  GT_STORE_P(object->ptr_54 , (Arg0Object_6ed366 *) (object_bytes + 76));
  object->u32_7c = code_word;
  GT_STORE_P(object->ptr_60 , (void *) call_ptr);
  object->u32_64 = word;
  object->u32_68 = value;
  object->u32_6c = data_word;
  object->u32_70 = field_value;
  object->u32_74 = raw_word;
  object->u32_78 = bits;
  object_ptr = (void *) FUN_001794ac(0);
  if (object_ptr != 0)
  {
    data_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_4);
    while (1)
    {
      ((u32 (*)(void)) data_ptr)();
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001c5834_tmp9, object_ptr->ptr_c);
      if (object_ptr == 0)
        break;
      data_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_4);
    }

  }
  return;
}
