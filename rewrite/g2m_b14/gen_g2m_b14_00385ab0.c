/* GT PSP EBOOT 0x00385ab0 - leaf helper */
#include "g2m_b14.h"
void gen_g2m_b14_00385ab0(VtableObject_g2m_b14_004b9de8 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004b9348);
  FUN_002740b0(object);
  thunk_FUN_00331254(object, 0x28, 4);
  return;
}
