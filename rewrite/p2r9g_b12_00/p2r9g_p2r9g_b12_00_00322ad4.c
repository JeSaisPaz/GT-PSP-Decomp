/* GT PSP EBOOT 0x00322ad4 - leaf helper */
#include "p2r9g_b12_00.h"
void p2r9g_p2r9g_b12_00_00322ad4(Arg0Object_d3d42b *object)
{
  FUN_00322a80(object);
  object->u32_24 = ((s32) ((__INTPTR_TYPE__) object)) + 0x2a;
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d5648);
  return;
}
