/* GT PSP EBOOT 0x00393538 - leaf helper */
#include "p2_b14_00.h"
u32 gen_p2_b14_00_00393538(Arg0Object_98c85a *value)
{
  LocalView_p2_b14_00_00393538_tmp *object_ptr;
  u32 word;
  object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) (((void *) value) + ((s32) ((1 - ((u32) value->u8_25)) * 8)))) + 0x14)));
  word = 0;
  if (object_ptr != 0)
  {
    word = object_ptr->u32_4;
  }
  return word;
}
