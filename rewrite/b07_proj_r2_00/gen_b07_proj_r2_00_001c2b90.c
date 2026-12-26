/* GT PSP EBOOT 0x001c2b90 - leaf helper */
#include "b07_proj_r2_00.h"
void gen_b07_proj_r2_00_001c2b90(Arg0Object_a31912 *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004c9190);
  FUN_002f70f8(((void *) object) + 0x188);
  FUN_001aa074(object);
  thunk_FUN_00331254(object, 0x260, 4);
  return;
}
