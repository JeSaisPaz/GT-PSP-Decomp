/* GT PSP EBOOT 0x00319048 - leaf helper */
#include "g2m_b12.h"
void gen_g2m_b12_00319048(Arg0Object_5b1c50 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d5350);
  sceKernelDeleteLwMutex_00324dc4(((void *) object) + 4);
  FUN_00360654(object);
  return;
}
