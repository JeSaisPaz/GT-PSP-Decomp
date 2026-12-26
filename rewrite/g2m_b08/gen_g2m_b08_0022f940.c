/* GT PSP EBOOT 0x0022f940 - leaf helper */
#include "g2m_b08.h"
void gen_g2m_b08_0022f940(Arg0Object_5b1c50 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004cd900);
  FUN_002740b0(object);
  thunk_FUN_00331254(object, 0x20, 4);
  return;
}
