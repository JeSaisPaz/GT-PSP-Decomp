/* GT PSP EBOOT 0x003aa39c - leaf helper */
#include "g2m_b14.h"
void gen_g2m_b14_003aa39c(VtableObject_g2m_b14_004bec30 *object)
{
  Frame_003aa39c frame;
  VtableObject_g2m_b14_004bec30 *object_ptr;
  object_ptr = ((void *) object) + (-4);
  GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004bec30);
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004bec4c);
  FUN_000a4420(object);
  FUN_003aa078(object->u32_1c, object->u32_20, frame.slot_1f);
  if (object->u32_1c != 0)
  {
    FUN_00331254(object->u32_1c);
  }
  FUN_003a8238(object->u32_10, object->u32_14, &frame.slot_20);
  if (object->u32_10 != 0)
  {
    FUN_00331254(object->u32_10);
  }
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004bea98);
  GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004beab0);
  FUN_00360654(object_ptr);
  return;
}
