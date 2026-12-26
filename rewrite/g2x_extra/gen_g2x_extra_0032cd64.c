/* GT PSP EBOOT 0x0032cd64 - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_0032cd64(Arg0Object_0508bb *value, s32 value2, u32 value3, u32 value4, void *object5)
{
  if (1 < (value2 - 1U))
  {
    FUN_0032ca6c(value, value2, gt_ptr_from_u32(value3), value4, object5);
    return;
  }
  if (value->u8_7 == '\0')
  {
    return;
  }
  FUN_0032be44(value, value3, 0, 0);
  return;
}
