/* GT PSP EBOOT 0x00333640 - leaf helper */
#include "gen_bulk2_2c_t.h"

u32 gen_2c_t_00333640(u32 value, u32 value2, ...)
{
  /* sprintf: the original spills a2..t3 next to the caller's stack arguments and hands
     vsprintf (0x3333ec) a pointer to that word list */
  __builtin_va_list args;
  u32 words[22] __attribute__((aligned(8)));
  s32 index;
  __builtin_va_start(args, value2);
  for (index = 0; index < 22; index = index + 1)
  {
    /* shortcut: reads 22 words whatever the format consumes; the callers pass at most 19 */
    words[index] = __builtin_va_arg(args, u32);
  }
  __builtin_va_end(args);
  return gen_callee_003333ec(value, value2, words);
}
