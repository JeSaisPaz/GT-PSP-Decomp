/* GT PSP EBOOT 0x002c6e20 - query file size and seek back to start. */
#include "r5u_b9.h"

u32 r5u_b9_002c6e20(void *context, s32 fd, u32 *out)
{
  s64 position;
  (void)context;
  if (fd < 0 || out == 0)
  {
    return 0x80001000u;
  }
  position = sceIoLseek(fd, 0, 2);
  if (position >= 0)
  {
    *out = (u32)position;
    position = sceIoLseek(fd, 0, 0);
    if (position >= 0)
    {
      return 0;
    }
  }
  return 0x80001063u;
}
