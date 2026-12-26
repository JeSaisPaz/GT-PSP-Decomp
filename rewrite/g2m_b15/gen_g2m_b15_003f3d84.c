/* GT PSP EBOOT 0x003f3d84 - leaf helper */
#include "g2m_b15.h"
void gen_g2m_b15_003f3d84(VtableObject_g2m_b15_004c3e40 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004ca9a0);
  FUN_002942d4(object);
  thunk_FUN_00331254(object, 0x14, 4);
  return;
}
