/* GT PSP EBOOT 0x00309e04 - leaf helper */
#include "g2m_b12.h"
void gen_g2m_b12_00309e04(Arg0Object_5b1c50 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d3c38);
  thunk_FUN_003306b4(((void *) object) + 4);
  FUN_00360654(object);
  return;
}
