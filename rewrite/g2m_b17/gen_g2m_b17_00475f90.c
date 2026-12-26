/* GT PSP EBOOT 0x00475f90 - leaf helper */
#include "g2m_b17.h"
void gen_g2m_b17_00475f90(VtableObject_g2m_b17_004d8374 *object)
{
  u8 *aux_ptr;
  s32 offset;
  VtableObject_g2m_b17_004d8374 *object_ptr;
  object_ptr = (VtableObject_g2m_b17_004d8374 *) (((u8 *) object) + (*((s32 *) (((u8 *) GT_LOAD_P(VtableObject_g2m_b17_004d8374, object->ptr_0)) + (-0xc)))));
  GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004d8374);
  GT_STORE_P(object_ptr->ptr_a8 , (void *) gen_tbl_004d8388);
  FUN_004746b4(((void *) object_ptr) + 4);
  aux_ptr = GT_LOAD_P(void, gen_ptr_004d8360);
  offset = *((s32 *) (((u8 *) GT_LOAD_P(void, gen_ptr_004d835c)) + (-0xc)));
  GT_STORE_P(object_ptr->voidptr_0 , (void *) GT_LOAD_P(void, gen_ptr_004d835c));
  GT_STORE_P(*((GT_PTR32(u8) *) (((u8 *) object_ptr) + offset)), aux_ptr);
  GT_STORE_P(object_ptr->ptr_a8 , (void *) gen_tbl_004d7088);
  FUN_0036143c(&object_ptr->voidptr_a8);
  FUN_00360654(object_ptr);
  return;
}
