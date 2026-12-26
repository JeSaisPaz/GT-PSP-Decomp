/* GT PSP EBOOT 0x00474744 - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_00474744(Arg0Object_a3eeb1 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d8454);
  GT_STORE_P(object->ptr_b0 , (void *) gen_tbl_004d847c);
  GT_STORE_P(object->ptr_8 , (void *) gen_tbl_004d8468);
  FUN_004746b4(((void *) object) + 0xc);
  FUN_004513b0(object, gen_tbl_004d8424);
  GT_STORE_P(object->ptr_b0 , (void *) gen_tbl_004d7088);
  FUN_0036143c(&object->voidptr_b0);
  FUN_00360654(object);
  return;
}
