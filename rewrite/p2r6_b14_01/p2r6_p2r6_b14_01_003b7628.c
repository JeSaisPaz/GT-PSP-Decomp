/* GT PSP EBOOT 0x003b7628 - leaf helper */
#include "p2r6_b14_01.h"
void p2r6_p2r6_b14_01_003b7628(VtableObject_p2r6_b14_01_004bd730 *object)
{
  GT_STORE_P(((GT_PTR32(void) *) object)[-1], (void *) gen_tbl_004bd730);
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004c0020);
  FUN_af41_002ee0e8();
  return;
}
