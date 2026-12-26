/* GT PSP EBOOT 0x0042459c - leaf helper */
#include "p2_b16_01.h"
void gen_p2_b16_01_0042459c(Arg0Object_a31912 *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004d0168);
  FUN_002579ec(((void *) object) + 8);
  GT_STORE_P(object->ptr_0 , gen_tbl_004cdf30);
  FUN_002579ec(((void *) object) + 4);
  FUN_00360654(object);
  return;
}
