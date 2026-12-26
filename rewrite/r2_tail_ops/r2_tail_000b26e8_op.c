/* GT PSP EBOOT 0x000b26e8 - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *r2_tail_000b26e8_op(u8 *arg, GenObj_t09_arg1_1cc627 *ctx_b)
{
  u32 index;
  s32 index_b;
  u8 *res;
  index_b = (((u32)( ctx_b->f_0))) * 0x48;
  if (ctx_b->f_0 == 0xff)
  {
    res = arg + 0x90;
    if (ctx_b->f_0 != 0x1ff)
    {
      res = arg + 0x88;
    }
  }
  else
  {
    index = ((u32)( ctx_b->f_1));
    if (index == 0)
    {
      index = *((u32 *) (void *) ((arg + 0xa4) + index_b + 0x40));
    }
    res = (arg + 0xa4) + index_b + ((s32) ((index - 1) * 8));
  }
  return res;
}
