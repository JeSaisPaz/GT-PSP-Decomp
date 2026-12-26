/* GT PSP EBOOT 0x00352468 - leaf helper */
#include "p2_b13_00.h"
void gen_p2_b13_00_00352468(Arg0Object_8e5fb2 *value)
{
  LocalView_p2_b13_00_00352468_tmp *object_ptr;
  object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) (((void *) value) + (value->s32_d10 * 4))) + 0xd00)));
  object_ptr->u32_30 = 0;
  object_ptr->u32_38 = 0;
  object_ptr->u32_34 = 0;
  value->u32_d18 = value->u32_d18 | value->u32_d20;
  value->u32_d1c = value->u32_d1c | value->u32_d24;
  return;
}
