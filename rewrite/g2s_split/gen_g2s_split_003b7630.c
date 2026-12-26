/* GT PSP EBOOT 0x003b7630 - leaf helper */
#include "g2s_split.h"
void *gen_g2s_split_003b7630(Arg0Object_c7b62a *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004bd730);
  GT_STORE_P(object->ptr_4 , (void *) gen_tbl_004c0020);
  return FUN_002ee0e8(object);
}
