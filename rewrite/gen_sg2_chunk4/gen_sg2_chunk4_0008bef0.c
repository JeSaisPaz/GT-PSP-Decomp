/* GT PSP EBOOT 0x0008bef0 - leaf helper */
#include "gen_sg2_chunk4.h"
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

static u32 swap_word(u32 word)
{
  return (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18);
}

u32 *gen_sg2_chunk4_0008bef0(u32 value, u32 value2)
{
  GenObj_sg2_chunk4_0008bef0_tmp *entry;
  u32 *cursor;
  s32 count;
  s32 index;
  entry = gen_callee_d5a308_0008b550(value);
  count = (s32) swap_word(entry->f_d8);
  cursor = gt_ptr_from_u32(swap_word(entry->f_dc));
  if ((s32) value2 < count)
  {
    u32 *direct = gt_ptr_from_u32(gt_u32_from_ptr(cursor) + value2 * 32);
    if (value2 == swap_word(*direct))
    {
      return direct;
    }
  }
  for (index = 0; index < count; index++)
  {
    if (value2 == swap_word(*cursor))
    {
      return cursor;
    }
    cursor += 8;
  }
  return 0;
}
