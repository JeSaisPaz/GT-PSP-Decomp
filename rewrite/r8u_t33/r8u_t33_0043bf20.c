/* GT PSP EBOOT 0x0043bf20 - invoke a callback per 0x20-byte element. */
#include "r8u_t33.h"

u64 r8u_t33_0043bf20(u8 *first, u8 *last, const struct R8uT33Cb *callback)
{
  u32 mode = callback->mode;
  s32 offset = (s32)mode >> 1;
  u8 *cursor;

  for (cursor = first; cursor != last; cursor += 0x20)
  {
    u8 *arg = cursor + offset;
    R8uT33CallFn handler;
    if ((mode & 1u) != 0u)
    {
      u32 slot = *((const u32 *)arg);
      u32 fnword = *((const u32 *)R8U_P(callback->entry + slot));
      handler = (R8uT33CallFn)R8U_P(fnword);
      arg = (u8 *)arg;
    }
    else
    {
      handler = (R8uT33CallFn)R8U_P(callback->entry);
    }
    handler(arg);
  }
  return ((u64)callback->mode << 32) | callback->entry;
}
