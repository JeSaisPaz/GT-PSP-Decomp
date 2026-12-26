/* GT PSP EBOOT 0x002402a0 - leaf helper */
#include "g2m_b09.h"
void gen_g2m_b09_002402a0(Arg0Object_5b1c50 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004cce60);
  FUN_002740b0(object);
  thunk_FUN_00331254(object, 0x14, 4);
  return;
}
