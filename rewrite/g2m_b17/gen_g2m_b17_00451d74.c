/* GT PSP EBOOT 0x00451d74 - leaf helper */
#include "g2m_b17.h"
void gen_g2m_b17_00451d74(VtableObject_g2m_b17_004d7174 *object)
{
  VtableObject_g2m_b17_004d7174 *object_ptr;
  object_ptr = (VtableObject_g2m_b17_004d7174 *) (((u8 *) object) + (*((s32 *) (((u8 *) GT_LOAD_P(VtableObject_g2m_b17_004d7174, object->ptr_0)) + (-0xc)))));
  GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004d7174);
  GT_STORE_P(object_ptr->ptr_8 , (void *) gen_tbl_004d7088);
  object_ptr->u32_4 = 0;
  FUN_0036143c(&object_ptr->voidptr_8);
  FUN_00360654(object_ptr);
  return;
}
