/* GT PSP EBOOT 0x002f72a8 - leaf helper */
#include "g2m_b11.h"
void gen_g2m_b11_002f72a8(Arg0Object_5b1c50 *object, float fvalue2)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d36f8);
  FUN_002f6c58(object, fvalue2);
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004bb428);
  return;
}
