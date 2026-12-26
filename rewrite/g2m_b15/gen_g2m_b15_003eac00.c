/* GT PSP EBOOT 0x003eac00 - leaf helper */
#include "g2m_b15.h"
void gen_g2m_b15_003eac00(VtableObject_g2m_b15_004c3e40 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004ca118);
  FUN_002942d4(object);
  thunk_FUN_00331254(object, 0x18, 4);
  return;
}
