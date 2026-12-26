/* GT PSP EBOOT 0x002169d8 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_002169d8(Arg0Object_a31912 *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004cc698);
  sceKernelDeleteLwMutex_00324dc4(((void *) object) + 0x68);
  FUN_002cbfc4(object);
  FUN_00360654(object);
  return;
}
