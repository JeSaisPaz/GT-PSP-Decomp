/* GT PSP EBOOT 0x0026eb94 - leaf helper */
#include "r5_up41.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up41_0026eb94(GenObj_up41_arg0_9266ff *value)
{
  s32 word;
  word = value->f_4;
  gen_callee_185d6c_0026eaf4(value);
  gen_callee_5f5d22_00257c54(value, (word * 4) + 0x20, 4);
  return;
}
