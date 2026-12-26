/* GT PSP EBOOT 0x003954f4 - leaf helper */
#include "p2_b14_00.h"
void gen_p2_b14_00_003954f4(Arg0Object_98c85a *value, u32 value2)
{
  LocalView_p2_b14_00_003954f4_tmp *object_ptr;
  object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) (((void *) value) + ((s32) ((1 - ((u32) value->u8_25)) * 8)))) + 0x14)));
  if (object_ptr != 0)
  {
    object_ptr->u32_4 = value2;
  }
  return;
}
