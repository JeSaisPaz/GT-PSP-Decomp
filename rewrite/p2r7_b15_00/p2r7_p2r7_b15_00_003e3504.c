/* GT PSP EBOOT 0x003e3504 - leaf helper */
#include "p2r7_b15_00.h"
void p2r7_p2r7_b15_00_003e3504(VtableObject_p2r7_b15_00_004c3e40 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004c654c);
  GT_STORE_P(((GT_PTR32(void) *) object)[-0xe], (void *) gen_tbl_004c6380);
  FUN_0020c1f8(((void *) object) + (-56));
  return;
}
