/* GT PSP EBOOT 0x0046fb40 - leaf helper */
#include "r8u_t27.h"

u32 r8u_t27_0046fb40(GT_PTR32(u8) *object, void *value2, u32 value3, s32 value4)
{
  u8 *cursor;
  u32 offset;
  u32 offset2;
  cursor = GT_LOAD_P(u8, *object);
  if ((*((s32 *) (void *) (cursor + (-0xc)))) == 0)
  {
    label_1:
    offset = 0xffffffff;
  }
  else if (value4 == 0)
  {
    offset = 0xffffffff;
  }
  else
  {
    offset = (u32) ((*((s32 *) (void *) (cursor + (-0xc)))) - 1);
    if (offset <= value3)
    {
      value3 = offset;
    }
    offset2 = 0;
    offset = value3;
    while (1)
    {
      cursor = gen_callee_00375998(value2, (u32) (*((s8 *) (void *) (cursor + (s32) offset))), (u32) value4);
      offset2 = offset2 + 1;
      if (cursor != 0)
        break;
      offset = offset - 1;
      if ((value3 + 1) == offset2)
        goto label_1;
      cursor = GT_LOAD_P(u8, *object);
    }
  }
  return offset;
}
