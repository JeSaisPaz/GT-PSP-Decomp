/* GT PSP EBOOT 0x004758e8 - leaf helper */
#include "g2m_b17.h"
void gen_g2m_b17_004758e8(VtableObject_g2m_b17_004d8314 *object)
{
  u8 *aux_ptr;
  s32 offset;
  VtableObject_g2m_b17_004d8314 *object_ptr;
  object_ptr = (VtableObject_g2m_b17_004d8314 *) (((u8 *) object) + (*((s32 *) (((u8 *) GT_LOAD_P(VtableObject_g2m_b17_004d8314, object->ptr_0)) + (-0xc)))));
  GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004d8314);
  GT_STORE_P(object_ptr->ptr_ac , (void *) gen_tbl_004d8328);
  FUN_004746b4(((void *) object_ptr) + 8);
  aux_ptr = GT_LOAD_P(void, gen_ptr_004d8300);
  offset = *((s32 *) (((u8 *) GT_LOAD_P(void, gen_ptr_004d82fc)) + (-0xc)));
  GT_STORE_P(object_ptr->voidptr_0 , (void *) GT_LOAD_P(void, gen_ptr_004d82fc));
  GT_STORE_P(*((GT_PTR32(u8) *) (((u8 *) object_ptr) + offset)), aux_ptr);
  object_ptr->u32_4 = 0;
  GT_STORE_P(object_ptr->ptr_ac , (void *) gen_tbl_004d7088);
  FUN_0036143c(&object_ptr->voidptr_ac);
  FUN_00360654(object_ptr);
  return;
}
