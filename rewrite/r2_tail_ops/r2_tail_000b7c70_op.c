/* GT PSP EBOOT 0x000b7c70 - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"

s32 r2_tail_000b7c70_op(GenObj_t10_arg0_9a837b *arg, s32 arg_b)
{
  GenFrame_000b7c70 frame;
  u32 index;
  GenObj_t10_000b7c70_tmp2 *item;
  s32 index_b;
  s32 cur_idx;
  u8 *ref;
  item = ((void *)( GT_LOAD_P(void, arg->f_24_ptr)));
  r2_fn_000c10b8(frame.f_20, arg->f_1c, item->f_10);
  index = ((u32)( item->f_11));
  cur_idx = (s32) (index - 1);
  if ((-1) < arg_b)
  {
    index_b = 0;
    do
    {
      index_b = index_b + 1;
      if (frame.f_20[0] == index)
      {
        index = 0;
      }
      cur_idx = r2_fn_s_000c1324(frame.f_20, index);
      index = (u32) (cur_idx + 1);
    }
    while ((arg_b + 1) != index_b);
  }
  (void) ref;
  return gt_u32_from_ptr(r2_fn_b_000c10c4(frame.f_20, cur_idx));
}
