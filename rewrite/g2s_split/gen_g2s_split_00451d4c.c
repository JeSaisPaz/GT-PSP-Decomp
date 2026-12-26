/* GT PSP EBOOT 0x00451d4c - leaf helper */
#include "g2s_split.h"
u32 gen_g2s_split_00451d4c(Arg0Object_76af90 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d7174);
  GT_STORE_P(object->ptr_8 , (void *) gen_tbl_004d7088);
  object->u32_4 = 0;
  return FUN_0036143c(&object->voidptr_8);
}
