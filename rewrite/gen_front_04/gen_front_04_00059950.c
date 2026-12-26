/* GT PSP EBOOT 0x00059950 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_04_00059950(u8 *value, s32 value2, void *value3)
{
  s32 *handle;
  void *handle2;
  s32 offset;
  s32 *handle3;
  offset = 0;
  handle3 = (void *) (value + 0x118);
  handle2 = value + 0xb8;
  while (1)
  {
    handle = (void *) (value + 0x118);
    offset = offset + 1;
    value = value + 4;
    if (((*handle) == (-1)) || ((*handle) == value2))
      break;
    handle2 = ((void *) handle2) + 0x30;
    handle3 = ((void *) handle3) + 4;
    if (offset == 2)
    {
      return 0;
    }
  }

  gen_callee_954852_00093470(handle2, value3);
  *handle3 = value2;
  return 1;
}
