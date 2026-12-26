/* GT PSP EBOOT 0x0046c9dc - leaf helper */
#include "g2m_b17.h"
void gen_g2m_b17_0046c9dc(VtableObject_g2m_b17_004d7d94 *object)
{
  VtableObject_g2m_b17_004d7d94 *object_ptr;
  object_ptr = (VtableObject_g2m_b17_004d7d94 *) (((u8 *) object) + (*((s32 *) (((u8 *) GT_LOAD_P(VtableObject_g2m_b17_004d7d94, object->ptr_0)) + (-0xc)))));
  GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004d7d94);
  GT_STORE_P(object_ptr->ptr_4 , (void *) gen_tbl_004d7088);
  FUN_0036143c(&object_ptr->voidptr_4);
  FUN_00360654(object_ptr);
  return;
}
