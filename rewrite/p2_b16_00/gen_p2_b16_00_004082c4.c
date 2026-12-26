/* GT PSP EBOOT 0x004082c4 - leaf helper */
#include "p2_b16_00.h"
void gen_p2_b16_00_004082c4(Arg0Object_a31912 *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004cbc90);
  FUN_001f5b74(((void *) object) + 0x30);
  FUN_001f5b74(((void *) object) + 0x20);
  FUN_001d2684(object);
  FUN_00360654(object);
  return;
}
