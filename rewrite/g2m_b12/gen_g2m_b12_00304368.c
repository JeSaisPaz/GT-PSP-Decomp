/* GT PSP EBOOT 0x00304368 - leaf helper */
#include "g2m_b12.h"
void gen_g2m_b12_00304368(Arg0Object_5b1c50 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d39e0);
  sceKernelDeleteLwMutex_00324dc4(((void *) object) + 4);
  FUN_00360654(object);
  return;
}
