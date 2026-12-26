/* GT PSP EBOOT 0x00360968 - leaf helper */
#include "g2m_b13.h"
void gen_g2m_b13_00360968(Arg0Object_5b1c50 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d8110);
  FUN_0035dbc8(((void *) object) + 8);
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d7768);
  FUN_00358280(object);
  return;
}
