/* GT PSP EBOOT 0x00426070 - leaf helper */
#include "g2m_b16.h"
void gen_g2m_b16_00426070(Arg0Object_5b1c50 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004ca9a0);
  FUN_002942d4(object);
  thunk_FUN_00331254(object, 0x2c, 4);
  return;
}
