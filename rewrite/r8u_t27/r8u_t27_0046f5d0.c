/* GT PSP EBOOT 0x0046f5d0 - leaf helper */
#include "r8u_t27.h"

s32 r8u_t27_0046f5d0(GT_PTR32(u8) *object, s32 value2, s32 value3, s32 value4)
{
  u8 *cursor;
  u8 *handle;
  void *found;
  cursor = GT_LOAD_P(u8, *object);
  handle = cursor + (*((u32 *) (void *) (cursor + (-0xc))));
  if (((u32) (value3 + value4)) <= (*((u32 *) (void *) (cursor + (-0xc)))))
  {
    found = gen_callee_003895d8(cursor + value3, handle, value2, value4 + value2, gen_code_003895c4);
    if ((handle != (u8 *) found) || (value4 == 0))
    {
      return (s32) ((u8 *) found - cursor);
    }
  }
  return -1;
}
