/* GT PSP EBOOT 0x00385af4 - leaf helper */
#include "g2s_split.h"
u32 gen_g2s_split_00385af4(Arg0Object_b71827 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004b9de8);
  GT_STORE_P(object->ptr_38 , (void *) gen_tbl_004b9fb4);
  FUN_002579ec(((void *) object) + 0x7c);
  return FUN_0020c1f8(object);
}
