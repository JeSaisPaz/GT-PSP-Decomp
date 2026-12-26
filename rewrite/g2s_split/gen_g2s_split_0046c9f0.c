/* GT PSP EBOOT 0x0046c9f0 - leaf helper */
#include "g2s_split.h"
void gen_g2s_split_0046c9f0(Arg0Object_c7b62a *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d7d94);
  GT_STORE_P(object->ptr_4 , (void *) gen_tbl_004d7088);
  FUN_0036143c(&object->voidptr_4);
  FUN_00360654(object);
  return;
}
