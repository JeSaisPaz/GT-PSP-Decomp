/* GT PSP EBOOT 0x003e3528 - leaf helper */
#include "g2m_b15.h"
void gen_g2m_b15_003e3528(VtableObject_g2m_b15_004c3e40 *object)
{
  GT_STORE_P(((GT_PTR32(void) *) object)[-0xe], (void *) ((void *) gen_tbl_004c6380));
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004c654c);
  FUN_0020c1f8(((void *) object) + (-56));
  thunk_FUN_00331254(((void *) object) + (-56), 0xe0, 4);
  return;
}
