/* GT PSP EBOOT 0x00419d4c - leaf helper */
#include "p2_b16_00.h"
void gen_p2_b16_00_00419d4c(Arg0Object_a31912 *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004cdf18);
  FUN_002579ec(((void *) object) + 8);
  GT_STORE_P(object->ptr_0 , gen_tbl_004cdf30);
  FUN_002579ec(((void *) object) + 4);
  FUN_00360654(object);
  return;
}
