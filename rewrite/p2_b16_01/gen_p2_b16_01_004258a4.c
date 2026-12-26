/* GT PSP EBOOT 0x004258a4 - leaf helper */
#include "p2_b16_01.h"
void gen_p2_b16_01_004258a4(Arg0Object_a31912 *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004d01c8);
  FUN_002579ec(((void *) object) + 8);
  GT_STORE_P(object->ptr_0 , gen_tbl_004cdf30);
  FUN_002579ec(((void *) object) + 4);
  FUN_00360654(object);
  return;
}
