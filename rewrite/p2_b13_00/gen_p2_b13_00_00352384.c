/* GT PSP EBOOT 0x00352384 - leaf helper */
#include "p2_b13_00.h"
void gen_p2_b13_00_00352384(Arg0Object_8e5fb2 *value)
{
  void *aux_ptr;
  aux_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) (((void *) value) + (value->s32_d10 * 4))) + 0xd00)));
  value->u32_d18 = value->u32_d18 | value->u32_d20;
  value->u32_d1c = value->u32_d1c | value->u32_d24;
  FUN_00353f2c(aux_ptr, aux_ptr);
  return;
}
