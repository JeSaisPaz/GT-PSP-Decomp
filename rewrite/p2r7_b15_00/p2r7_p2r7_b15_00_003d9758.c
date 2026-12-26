/* GT PSP EBOOT 0x003d9758 - leaf helper */
#include "p2r7_b15_00.h"
void p2r7_p2r7_b15_00_003d9758(Arg0Object_347aeb *object)
{
  GT_STORE_P(((GT_PTR32(void) *) object)[-1], (void *) gen_tbl_004bb428);
  GT_STORE_P(object->ptr_8 , (void *) gen_tbl_004be760);
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004c1978);
  return;
}
