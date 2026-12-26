/* GT PSP EBOOT 0x00388a10 - leaf helper */
#include "g2m_b14.h"
void gen_g2m_b14_00388a10(VtableObject_g2m_b14_004b9de8 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004ba980);
  FUN_002942d4(object);
  thunk_FUN_00331254(object, 0x2c, 4);
  return;
}
