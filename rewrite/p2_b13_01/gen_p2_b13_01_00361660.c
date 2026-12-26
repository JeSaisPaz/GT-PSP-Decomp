/* GT PSP EBOOT 0x00361660 - leaf helper */
#include "p2_b13_01.h"
void gen_p2_b13_01_00361660(VtableObject_p2_b13_01_004d81b8 *object)
{
  VtableObject_p2_b13_01_004d81b8 *object_ptr;
  s32 offset;
  GT_STORE_P(object->ptr_0 , gen_tbl_004d81b8);
  offset = 8;
  object->u32_4 = 0;
  object->u32_8 = 0;
  object->u32_c = 0;
  object->u32_10 = 0;
  object->u32_14 = 0;
  object->u32_18 = 0;
  object->u32_1c = 0;
  object->u32_20 = 0;
  object_ptr = ((void *) object) + 0x24;
  do
  {
    offset = offset + (-1);
    object_ptr->u32_0 = 0;
    object_ptr->u32_4 = 0;
    object_ptr = ((void *) object_ptr) + 8;
  }
  while (offset != 0);
  object->u32_64 = 8;
  GT_STORE_P(object->ptr_68 , ((void *) object) + 0x24);
  FUN_0035a0ec(((void *) object) + 0x6c);
  return;
}
