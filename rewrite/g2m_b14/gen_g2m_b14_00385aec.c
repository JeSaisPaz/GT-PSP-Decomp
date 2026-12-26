/* GT PSP EBOOT 0x00385aec - leaf helper */
#include "g2m_b14.h"
void gen_g2m_b14_00385aec(VtableObject_g2m_b14_004b9de8 *object)
{
  GT_STORE_P(((GT_PTR32(void) *) object)[-0xe], (void *) ((void *) gen_tbl_004b9de8));
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004b9fb4);
  FUN_002579ec(((void *) object) + 0x44);
  FUN_0020c1f8(((void *) object) + (-56));
  return;
}
