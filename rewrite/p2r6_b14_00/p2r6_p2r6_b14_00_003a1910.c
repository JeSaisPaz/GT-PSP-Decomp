/* GT PSP EBOOT 0x003a1910 - leaf helper */
#include "p2r6_b14_00.h"
void p2r6_p2r6_b14_00_003a1910(Arg0Object_5b1c50 *object)
{
  GT_STORE_P(((GT_PTR32(void) *) object)[-1], (void *) gen_tbl_004bb428);
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004bd6a0);
  FUN_af41_00360654();
  return;
}
