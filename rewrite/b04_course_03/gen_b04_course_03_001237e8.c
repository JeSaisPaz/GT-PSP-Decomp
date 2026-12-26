/* GT PSP EBOOT 0x001237e8 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_001237e8(Arg0Object_3b2d25 *value, u32 value2)
{
  s32 offset;
  s32 state;
  state = value->s32_1fb0;
  offset = FUN_73c9_001233b4(value);
  if (offset == 0)
  {
    if ((state < 0) || ((offset = FUN_000ddadc(gt_ptr_from_u32(value2), state), offset != 0)))
    {
      offset = FUN_000d6168(value2);
      if (state < offset)
      {
        offset = value->s32_1fb8;
      }
      else
      {
        offset = FUN_000d6168(value2);
        value->s32_1fb0 = offset + (-1);
        offset = value->s32_1fb8;
      }
      if ((((offset != 4) && (offset != 0xc)) && (offset != 10)) && (((offset = FUN_001237bc(value), (offset != 2) && ((offset = FUN_001237bc(value), offset != 8)))) && ((offset = FUN_001237bc(value), offset != 9))))
      {
        FUN_00123148(value, 4);
        return;
      }
    }
    else
      if (state != value->s32_1fb0)
    {
      FUN_1eba_00123440(value, *((u32 *) (((u8 *) value) + 0x1fb0)));
      return;
    }
  }
  return;
}
