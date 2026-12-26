/* GT PSP EBOOT 0x0046fa28 - leaf helper */
#include "r8u_t27.h"

s32 r8u_t27_0046fa28(GT_PTR32(u8) *object, s8 value2, u32 value3)
{
  u8 *cursor;
  u8 *cursor2;
  cursor2 = GT_LOAD_P(u8, *object);
  if (value3 < (*((u32 *) (void *) (cursor2 + (-0xc)))))
  {
    cursor = gen_callee_00375998(cursor2 + value3, (u32) value2, (*((u32 *) (void *) (cursor2 + (-0xc)))) - value3);
    if (cursor != 0)
    {
      return (s32) (cursor - cursor2);
    }
  }
  return -1;
}
