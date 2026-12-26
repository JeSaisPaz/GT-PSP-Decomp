/* GT PSP EBOOT 0x00470068 - leaf helper */
#include "g2m_b17.h"
void *fn_str_basic_string_compare_00470068(Arg0Object_9eba0d *object, u32 value2, u32 value3, Arg0Object_9eba0d *object4, u32 value5, void *value6)
{
  Frame_00470068 frame;
  u32 *aux_ptr;
  void *temp_ptr;
  u32 offset;
  void *call_ptr;
  void *data_ptr;
  offset = *((u32 *) (((u8 *) GT_LOAD_P(void, object->voidptr_0)) + (-0xc)));
  if (value2 <= offset)
  {
    call_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(void, object4->voidptr_0)) + (-0xc))));
    data_ptr = ((u8 *) call_ptr) - value5;
    if (value5 <= ((u32) ((__UINTPTR_TYPE__) call_ptr)))
    {
      offset = offset - value2;
      if (data_ptr <= value6)
      {
        value6 = data_ptr;
      }
      if (offset <= value3)
      {
        value3 = offset;
      }
      aux_ptr = (void *) frame.slot_1c;
      if (value3 <= ((u32) ((__UINTPTR_TYPE__) value6)))
      {
        aux_ptr = &frame.slot_20;
      }
      frame.slot_20 = value3;
      GT_STORE_P(((GT_PTR32(void) *) frame.slot_1c)[0], (void *) value6);
      temp_ptr = (void *) FUN_1a73_00332170((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_0)) + value2), (void *) (((u8 *) GT_LOAD_P(void, object4->voidptr_0)) + value5), *aux_ptr);
      if (temp_ptr == 0)
      {
        temp_ptr = (void *) ((__INTPTR_TYPE__) (value3 - ((s32) ((__INTPTR_TYPE__) value6))));
      }
      return temp_ptr;
    }
  }
  frame.slot_20 = value3;
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_1c)[0], (void *) value6);
  FUN_00356edc(gen_str_004b1830);
}
