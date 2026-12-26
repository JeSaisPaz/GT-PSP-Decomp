/* GT PSP EBOOT 0x003e3394 - leaf helper */
#include "g2s_split.h"
void gen_g2s_split_003e3394(Arg0Object_b71827 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004c3e40);
  GT_STORE_P(object->ptr_38 , (void *) gen_tbl_004c400c);
  FUN_0020c1f8(object);
  thunk_FUN_00331254(object, 0xa0, 4);
  return;
}
