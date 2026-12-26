/* GT PSP EBOOT 0x003e332c - leaf helper */
#include "g2m_b15.h"
void gen_g2m_b15_003e332c(VtableObject_g2m_b15_004c3e40 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004c35a8);
  FUN_00161a3c(object);
  thunk_FUN_00331254(object, 0x24, 4);
  return;
}
