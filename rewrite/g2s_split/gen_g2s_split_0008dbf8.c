/* GT PSP EBOOT 0x0008dbf8 - leaf helper */
#include "g2s_split.h"
void gen_g2s_split_0008dbf8(Arg0Object_6be506 *object, u32 value2)
{
  void *aux_ptr;
  aux_ptr = (void *) FUN_003274d8(0x10, value2);
  GT_STORE_P(object->ptr_0 , (void *) aux_ptr);
  object->u32_4 = value2;
  FUN_00332018(aux_ptr, 0, value2);
  FUN_0008db40(object);
  object->u8_ad = 1;
  return;
}
