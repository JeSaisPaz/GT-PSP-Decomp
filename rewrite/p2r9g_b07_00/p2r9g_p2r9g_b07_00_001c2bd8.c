/* GT PSP EBOOT 0x001c2bd8 - leaf helper */
#include "p2r9g_b07_00.h"
void *p2r9g_p2r9g_b07_00_001c2bd8(void *value)
{
  Frame_001c2bd8 frame;
  u16 word;
  u16 data_word;
  u16 field_value;
  u16 *aux_ptr;
  void *temp_ptr;
  u8 *call_ptr;
  LocalView_p2r9g_b07_00_001c2bd8_ptr4 *object_ptr;
  LocalView_p2r9g_b07_00_001c2bd8_ptr5 *item_ptr;
  u16 *data_ptr;
  FUN_0032efdc(frame.slot_100, gen_arru8_005651b4);
  aux_ptr = (void *) frame.slot_1ee;
  data_ptr = (void *) frame.slot_100;
  do
  {
    item_ptr = (void *) data_ptr;
    object_ptr = (void *) aux_ptr;
    word = item_ptr->u16_2;
    data_word = item_ptr->u16_4;
    field_value = item_ptr->u16_6;
    object_ptr->u16_0 = item_ptr->u16_0;
    data_ptr = ((void *) item_ptr) + 8;
    object_ptr->u16_2 = word;
    object_ptr->u16_4 = data_word;
    object_ptr->u16_6 = field_value;
    aux_ptr = &object_ptr->u16_8;
  }
  while (data_ptr != ((u16 *) (((u8 *) frame.slot_100) + 232)));
  word = item_ptr->u16_a;
  object_ptr->u16_8 = *data_ptr;
  object_ptr->u16_a = word;
  object_ptr->u8_c = item_ptr->u8_c;
  temp_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001c2bd8_1, GT_LOAD_P(Vtable_001c2bd8_gen_ptr_005651b4, gen_ptr_005651b4)->ptr_10)(gen_arru8_005651b4));
  call_ptr = (void *) ((__INTPTR_TYPE__) ((FnPtr_001c2bd8_ptr2_0) temp_ptr)(frame.slot_1ee[1], frame.slot_20f, 0x20));
  if (call_ptr == 0)
  {
    call_ptr = (void *) gen_arru8_00488c2c;
  }
  FUN_00381eb8(value, call_ptr, &frame.slot_210);
  return value;
}
