/* GT PSP EBOOT 0x003ec24c - leaf helper */
#include "g2m_b15.h"
void gen_g2m_b15_003ec24c(VtableObject_g2m_b15_004c3e40 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004ca210);
  FUN_002942d4(object);
  thunk_FUN_00331254(object, 0x2c, 4);
  return;
}
