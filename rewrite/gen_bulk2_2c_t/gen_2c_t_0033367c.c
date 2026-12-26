/* GT PSP EBOOT 0x0033367c - leaf helper */
#include "gen_bulk2_2c_t.h"

u32 gen_2c_t_0033367c(void *object, u32 value2, const void *object3, ...)
{
  /* snprintf: the original spills a3..t3 next to the caller's stack arguments and hands
     vsnprintf (0x3335c8) a pointer to that word list */
  __builtin_va_list args;
  /* a3 sits 4 past an 8-byte boundary, so a double starts at the even word the formatter aligns to */
  u32 words[13] __attribute__((aligned(8)));
  s32 index;
  __builtin_va_start(args, object3);
  for (index = 0; index < 12; index = index + 1)
  {
    /* shortcut: reads 12 words whatever the format consumes; enough for every caller seen */
    words[index + 1] = __builtin_va_arg(args, u32);
  }
  __builtin_va_end(args);
  return gen_callee_003335c8(object, value2, object3, words + 1);
}
