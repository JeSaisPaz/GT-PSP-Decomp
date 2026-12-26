/* GT PSP EBOOT 0x0034df7c - whether `pattern` occurs in the character stream: the last strlen(pattern)
 * characters are kept in a ring, unrolled into `window` and compared after each one. */
#include "gen_bulk2_33_c.h"

u32 gen_33_c_0034df7c(u32 stream, void *pattern)
{
  s32 length = gen_callee_00331f60(pattern);
  u32 size = (length + 0x1fU) & 0xfffffff0;
  s8 *ring = __builtin_alloca(size);
  s8 *window = __builtin_alloca(size);
  s32 count;

  ring[length] = 0;
  window[length] = 0;
  for (count = 0;; ++count)
  {
    GenObj_33_c_0034df7c_tmp4 *entry = gen_callee_0034df38(stream);
    s32 at;
    s32 older;

    if (entry == 0)
      return 0;
    at = GenSrem(count, length);
    older = length - at - 1;
    ring[at] = entry->f_c != '\0' ? ((s8) entry->f_4) : 0;
    gen_callee_00378830(window, ring + at + 1, older);
    gen_callee_00378830(window + older, ring, at + 1);
    if (gen_callee2_003786bc(pattern, (void *) window, length) == 0)
      return 1;
  }
}
