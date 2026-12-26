/* GT PSP EBOOT 0x00021030 - leaf helper */
#include "g2m_b00.h"
void gen_g2m_b00_00021030(Arg0Object_5b1c50 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004b9458);
  FUN_002740b0(object);
  thunk_FUN_00331254(object, 0x18, 4);
  return;
}
