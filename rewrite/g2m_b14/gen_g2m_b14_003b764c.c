/* GT PSP EBOOT 0x003b764c - leaf helper */
#include "g2m_b14.h"
void gen_g2m_b14_003b764c(VtableObject_g2m_b14_004b9de8 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004c0020);
  GT_STORE_P(((GT_PTR32(void) *) object)[-1], (void *) ((void *) gen_tbl_004bd730));
  FUN_af41_002ee0e8();
  FUN_00360654(((void *) object) + (-4));
  return;
}
