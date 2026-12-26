/* GT PSP EBOOT 0x00441ce0 - leaf helper */
#include "g2s_split.h"
u32 gen_g2s_split_00441ce0(Arg0Object_14447c *object)
{
  GT_STORE_P(object->ptr_d4 , (void *) gen_tbl_004bb428);
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d38f8);
  return FUN_af41_002f712c(object);
}
