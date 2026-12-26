/* GT PSP EBOOT 0x0009d980 - leaf helper */
#include "gen_sg2_c5.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

s32 gen_sg2_c5_0009d980(u32 value, s32 value2)
{
  u8 word;
  s32 offset;
  s32 offset2;
  u8 *handle;
  (void) value;
  offset = gen_callee_624a2f_0009d978();
  offset2 = 0;
  while (1)
  {
    word = offset <= offset2;
    handle = (u8 *)(__INTPTR_TYPE__) (value2 + offset2);
    offset2 = offset2 + 1;
    if (word)
      break;
    *handle = 0xfe;
  }

  return offset + value2;
}
