/* GT PSP EBOOT 0x003f24bc - leaf helper */
#include "g2m_b15.h"
void gen_g2m_b15_003f24bc(VtableObject_g2m_b15_004c3e40 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004baa10);
  FUN_002942d4(object);
  thunk_FUN_00331254(object, 0x2c, 4);
  return;
}
