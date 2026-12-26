/* GT PSP EBOOT 0x003b7654 - leaf helper */
#include "g2s_split.h"
u32 gen_g2s_split_003b7654(Arg0Object_c7b62a *object)
{
  GT_STORE_P(object->ptr_4 , (void *) gen_tbl_004c0020);
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004bd730);
  FUN_1eba_002ee0e8(object);
  FUN_00360654(object);
  return 0;
}
