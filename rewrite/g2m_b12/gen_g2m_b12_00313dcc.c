/* GT PSP EBOOT 0x00313dcc - leaf helper */
#include "g2m_b12.h"
void gen_g2m_b12_00313dcc(Arg0Object_35d2f8 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d51c8);
  GT_STORE_P(object->ptr_a0 , (void *) gen_tbl_004d3c98);
  FUN_0031bd74(&object->voidptr_a0);
  FUN_0030d918(object);
  FUN_00360654(object);
  return;
}
