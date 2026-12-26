/* GT PSP EBOOT 0x004406a8 - leaf helper */
#include "g2m_b17.h"
void gen_g2m_b17_004406a8(VtableObject_g2m_b17_004d38f8 *object)
{
  GT_STORE_P(((GT_PTR32(void) *) object)[-0x35], (void *) ((void *) gen_tbl_004d38f8));
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004bb428);
  FUN_002f712c();
  FUN_00360654(((void *) object) + (-212));
  return;
}
