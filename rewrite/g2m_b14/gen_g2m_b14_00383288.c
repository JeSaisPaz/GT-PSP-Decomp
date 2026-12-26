/* GT PSP EBOOT 0x00383288 - leaf helper */
#include "g2m_b14.h"
void gen_g2m_b14_00383288(VtableObject_g2m_b14_004b9de8 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004b3440);
  FUN_002794e4(object);
  thunk_FUN_00331254(object, 0x38, 4);
  return;
}
