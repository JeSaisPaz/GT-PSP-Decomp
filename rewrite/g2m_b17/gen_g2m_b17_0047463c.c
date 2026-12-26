/* GT PSP EBOOT 0x0047463c - leaf helper */
#include "g2m_b17.h"
void gen_g2m_b17_0047463c(VtableObject_g2m_b17_004d38f8 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d8298);
  FUN_00474130(object);
  thunk_FUN_0035d674(((void *) object) + 0x24);
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d7df0);
  FUN_0035934c(((void *) object) + 0x1c);
  FUN_00360654(object);
  return;
}
