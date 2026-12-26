/* GT PSP EBOOT 0x001f1400 - leaf helper */
#include "g2m_b07.h"
void gen_g2m_b07_001f1400(Arg0Object_5b1c50 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004cbb80);
  FUN_001e0c98(object);
  thunk_FUN_00331254(object, 0x24, 4);
  return;
}
