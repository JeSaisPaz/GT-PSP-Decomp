/* GT PSP EBOOT 0x003e350c - leaf helper */
#include "g2s_split.h"
u32 gen_g2s_split_003e350c(Arg0Object_b71827 *object)
{
  GT_STORE_P(object->ptr_38 , (void *) gen_tbl_004c654c);
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004c6380);
  return FUN_af41_0020c1f8(object);
}
