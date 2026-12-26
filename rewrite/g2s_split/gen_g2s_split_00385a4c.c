/* GT PSP EBOOT 0x00385a4c - leaf helper */
#include "g2s_split.h"
void gen_g2s_split_00385a4c(Arg0Object_b71827 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004b9de8);
  GT_STORE_P(object->ptr_38 , (void *) gen_tbl_004b9fb4);
  FUN_002579ec(((void *) object) + 0x7c);
  FUN_0020c1f8(object);
  thunk_FUN_00331254(object, 0x88, 4);
  return;
}
