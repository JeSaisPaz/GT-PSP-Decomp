/* GT PSP EBOOT 0x003e3588 - leaf helper */
#include "g2m_b15.h"
void gen_g2m_b15_003e3588(VtableObject_g2m_b15_004c3e40 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004c7088);
  FUN_002740b0(object);
  thunk_FUN_00331254(object, 0xd8, 4);
  return;
}
