/* GT PSP EBOOT 0x00104f54 - leaf helper */
#include "p2r4_b04_00.h"
void gen_p2r4_b04_00_00104f54(Arg0Object_af057c *value)
{
  s32 offset;
  offset = value->s32_8;
  GT_STORE_P(value->ptr_8 , (void *) ((void *) value));
  FUN_fix979247_003d1c88(((u8 *) value) - offset, ((void *) value) + 0x14, value->u32_10);
  return;
}
