/* GT PSP EBOOT 0x0032411c - LZ77 step: emit a match or a literal, return the bytes consumed or -1 */
#include "p2r9g_b12_00.h"

s32 p2r9g_p2r9g_b12_00_0032411c(Lz_0032411c *self, u8 *input, s32 avail)
{
  s32 length = 0;
  s32 match = -1;
  s32 i;
  if (avail >= 3)
  {
    u32 first = input[0];
    s32 entry = GT_LOAD_P(s16, self->head_14)[first];
    s32 budget = self->budget_30;
    if (entry >= 0)
    {
      s32 position = self->position_1c;
      if (avail > 258)
        avail = 258;
      do
      {
        s32 limit = position - entry;
        s32 n = 1;
        if (limit < 0)
          limit += 0x8000;
        limit += 1;
        if (avail < limit)
          limit = avail;
        if (limit != 1)
        {
          const u8 *window = GT_LOAD_P(u8, self->window_10);
          u32 at = (u32) (entry + 1) & 0x7fff;
          while (n < limit && window[at] == input[n])
          {
            n++;
            at = (at + 1) & 0x7fff;
          }
        }
        /* the whole window part matched: the rest may repeat the input itself */
        if (n == limit && avail != limit && input[limit] == first)
        {
          s32 rest = avail - limit;
          s32 more = 1;
          while (more < rest && input[limit + more] == input[more])
            more++;
          n += more;
        }
        if (length < n)
        {
          length = n;
          match = entry;
          if (n >= 258)
            break;
        }
        budget -= n;
        if (budget < 0)
          break;
        entry = GT_LOAD_P(Link_0032411c, self->chain_18)[entry].next;
      }
      while (entry >= 0);
    }
  }
  if (length >= 3)
  {
    u32 code = gen_arru8_0048f800[length - 3];
    u32 extra = gen_arru8_0048f7c0[code];
    u32 distance;
    s32 low = 0;
    s32 high = 30;
    s32 mid;
    if (!FUN_16b1_003233a0(self, code + 257))
      return -1;
    FUN_16b1_0032340c(self, code + 257);
    if (extra != 0 && !FUN_16b1_003233a0(self, ((1U << extra) - 1) & (u32) (length - 3)))
      return -1;
    distance = ((u32) (self->position_1c - match) & 0x7fff) + 1;
    for (;;)
    {
      mid = (s8) ((low + high) >> 1);
      if (distance < gen_arru16_0048f900[mid])
        high = mid;
      else if (distance < gen_arru16_0048f900[mid + 1])
        break;
      else
        low = (s8) (mid + 1);
    }
    extra = gen_arru8_0048f7e0[(u8) mid];
    if (!FUN_16b1_003233a0(self, (u8) mid))
      return -1;
    FUN_16b1_00323428(self, (u8) mid);
    if (extra != 0 && !FUN_16b1_003233a0(self, ((1U << extra) - 1) & (distance - 1)))
      return -1;
  }
  else
  {
    if (!FUN_16b1_003233a0(self, input[0]))
      return -1;
    FUN_16b1_0032340c(self, input[0]);
    length = 1;
  }
  i = 0;
  do
  {
    FUN_003232d4(self, input[i]);
    i++;
  }
  while (i != length);
  return length;
}
