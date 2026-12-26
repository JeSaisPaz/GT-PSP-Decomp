/* GT PSP EBOOT 0x003e5884 - leaf helper */
#include "g2m_b15.h"
void gen_g2m_b15_003e5884(VtableObject_g2m_b15_004c3e40 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004c9dd8);
  FUN_00257b5c(object);
  thunk_FUN_00331254(object, 0x20, 4);
  return;
}
