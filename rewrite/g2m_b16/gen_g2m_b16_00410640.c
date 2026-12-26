/* GT PSP EBOOT 0x00410640 - leaf helper */
#include "g2m_b16.h"
void gen_g2m_b16_00410640(Arg0Object_5b1c50 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004ca540);
  FUN_002942d4(object);
  thunk_FUN_00331254(object, 0x24, 4);
  return;
}
