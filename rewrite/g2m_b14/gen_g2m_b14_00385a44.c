/* GT PSP EBOOT 0x00385a44 - leaf helper */
#include "g2m_b14.h"
void gen_g2m_b14_00385a44(VtableObject_g2m_b14_004b9de8 *object)
{
  VtableObject_g2m_b14_004b9de8 *object_ptr;
  object_ptr = ((void *) object) + (-56);
  GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004b9de8);
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004b9fb4);
  FUN_002579ec(((void *) object) + 0x44);
  FUN_0020c1f8(object_ptr);
  thunk_FUN_00331254(object_ptr, 0x88, 4);
  return;
}
