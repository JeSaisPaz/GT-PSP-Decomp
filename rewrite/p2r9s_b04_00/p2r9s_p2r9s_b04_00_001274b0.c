/* GT PSP EBOOT 0x001274b0 - leaf helper */
#include "p2r9s_b04_00.h"
u32 *p2r9s_p2r9s_b04_00_001274b0(u32 *object, Arg1Object_285c24 *object2)
{
  u16 word;
  u16 value;
  u16 data_word;
  u32 field_value;
  u32 raw_word;
  u32 bits;
  LocalView_p2r9s_b04_00_001274b0_ptr *object_ptr;
  u32 *aux_ptr;
  aux_ptr = ((void *) object2) + 0x20;
  object_ptr = (void *) object;
  if (((((u32) ((__UINTPTR_TYPE__) object2)) | ((u32) ((__UINTPTR_TYPE__) object))) & 3) == 0)
  {
    do
    {
      field_value = object2->u32_4;
      raw_word = object2->u32_8;
      bits = object2->u32_c;
      object_ptr->u32_0 = object2->u32_0;
      object2 = ((void *) object2) + 0x10;
      object_ptr->u32_4 = field_value;
      object_ptr->u32_8 = raw_word;
      object_ptr->u32_c = bits;
      object_ptr = ((void *) object_ptr) + 0x10;
    }
    while (((void *) object2) != aux_ptr);
    return object;
  }
  do
  {
    word = object2->u16_2;
    value = object2->u16_4;
    data_word = object2->u16_6;
    object_ptr->u16_0 = object2->u16_0;
    object2 = (void *) (&object2->u32_8);
    object_ptr->u16_2 = word;
    object_ptr->u16_4 = value;
    object_ptr->u16_6 = data_word;
    object_ptr = (void *) (&object_ptr->u32_8);
  }
  while (((void *) object2) != aux_ptr);
  return object;
}
