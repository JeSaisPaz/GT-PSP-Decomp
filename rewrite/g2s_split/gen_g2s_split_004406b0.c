/* GT PSP EBOOT 0x004406b0 - leaf helper */
#include "g2s_split.h"
u32 gen_g2s_split_004406b0(Arg0Object_14447c *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d38f8);
  GT_STORE_P(object->ptr_d4 , (void *) gen_tbl_004bb428);
  FUN_002f712c(object);
  FUN_00360654(object);
  return 0;
}
