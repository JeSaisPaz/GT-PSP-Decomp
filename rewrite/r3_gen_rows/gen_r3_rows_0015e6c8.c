/* GT PSP EBOOT 0x0015e6c8 - leaf helper */
#include "r3_gen_rows.h"

u64 gen_r3_rows_0015e6c8(u32 value)
{
  s32 *handle;
  s32 offset;
  u32 result;
  s32 word;
  handle = gen_callee_0015e4ec(value);
  if ((*handle) != 0)
  {
    offset = gen_callee2_003291a8((*handle) + 8);
    word = offset + (-0x80);
    if (0x80 < offset)
      goto label_1;
  }
  word = 0;
  label_1:
  handle = gen_callee_0015e4f4(value);

  result = 0;
  if ((*handle) != 0)
  {
    result = gen_callee2_003dfb38((*handle) + 8, 0x80);
  }
  return (((u64) result) << 32) | ((u32) word);
}
