/* GT PSP EBOOT 0x0041750c - leaf helper */
#include "p2_b16_00.h"
void gen_p2_b16_00_0041750c(Arg0Object_a31912 *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004cde60);
  sceKernelDeleteLwMutex_00324dc4(((void *) object) + 0x110);
  FUN_00417490(object);
  FUN_00360654(object);
  return;
}
