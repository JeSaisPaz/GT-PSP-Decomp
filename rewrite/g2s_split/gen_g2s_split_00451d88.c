/* GT PSP EBOOT 0x00451d88 - leaf helper */
#include "g2s_split.h"
void gen_g2s_split_00451d88(Arg0Object_76af90 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d7174);
  GT_STORE_P(object->ptr_8 , (void *) gen_tbl_004d7088);
  object->u32_4 = 0;
  FUN_0036143c(&object->voidptr_8);
  FUN_00360654(object);
  return;
}
