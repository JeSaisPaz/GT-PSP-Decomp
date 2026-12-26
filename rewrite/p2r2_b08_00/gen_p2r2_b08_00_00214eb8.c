/* GT PSP EBOOT 0x00214eb8 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_00214eb8(Arg0Object_a31912 *object, u32 value2)
{
  Frame_00214eb8 frame;
  u32 result;
  result = FUN_e520_00277cc0(value2);
  FUN_002595a0(object, result);
  GT_STORE_P(object->ptr_0 , gen_tbl_004cc618);
  frame.slot_20[0] = value2;
  thunk_FUN_32e0_00257ab8(((void *) object) + 0x14, frame.slot_20);
  return;
}
