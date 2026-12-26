/* GT PSP EBOOT 0x003f98ec - leaf helper */
#include "g2m_b15.h"
void gen_g2m_b15_003f98ec(VtableObject_g2m_b15_004c3e40 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d0610);
  FUN_00282d24(object);
  thunk_FUN_00331254(object, 0x18, 4);
  return;
}
