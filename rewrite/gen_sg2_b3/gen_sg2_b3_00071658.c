/* GT PSP EBOOT 0x00071658 - leaf helper */
#include "gen_sg2_b3.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void gen_sg2_b3_00071658(u32 value, u32 *object2, u32 value3, s32 value4)
{
  u32 result;
  s32 offset;
  u8 *handle;
  (void) value;
  if (0 < value4)
  {
    offset = 0;
    do
    {
      handle = gen_callee_cd5568_002b456c(value3);
      result = gen_callee_5eb279_00373bfc(handle);
      offset = offset + 1;
      *object2 = result;
      object2 = (u32 *) (((u8 *) object2) + 4);
    }
    while (value4 != offset);
  }
  return;
}
