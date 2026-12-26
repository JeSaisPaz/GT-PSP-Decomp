/* GT PSP EBOOT 0x000d7c40 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000d7c40_op(GenObj_t17_arg0_ce1273 *arg, u32 arg_b, u32 arg_c, u32 arg_d)
{
  GenFrame_000d7c40 frame;
  s8 status;
  u64 slot;
  GenObj_t17_000d7c40_tmp2 *item;
  s32 index;
  s32 index_b;
  s32 index_c;
  void *ref;
  void *ref_b;
  GenObj_t17_000d7c40_tmp8 *item_b;
  s8 *ref_c;
  s32 index_d;
  s64 status_b;
  u64 outcome;
  s32 status_c;
  (void) arg_b;
  (void) arg_c;
  /* EBOOT leaves unwritten stack bytes in this frame array; 0 matches the allowed deterministic choice. */
  for (index_d = 0; index_d < 16; index_d++) frame.f_40[index_d] = 0;
  ref_c = frame.f_40;
  status_c = r2_fn_b_000d5f80(arg);
  index = r2_fn_000d6a8c(arg);
  if (index < status_c)
  {
    index_d = 0;
    item = ((void *)( arg));
    for (index = 0; index_b = r2_fn_b_000d5f80(arg), index < index_b; index = index + 1)
    {
      ref_b = GT_LOAD_P(s32, arg->f_640);
      *ref_c = 0;
      index_b = r2_fn_000e0754(ref_b, index);
      if (index_b == 2)
      {
        r2_fn_000d73cc(arg, index);
      }
      else
        if (index_b == 3)
      {
        status_b = r2_fn_000e072c(GT_LOAD_P(s32, arg->f_640), index);
        item->f_58 = status_b;
        if (status_b != (-1))
        {
          index_b = arg->f_c0;
          ref_b = r2_fn_000e0744(GT_LOAD_P(s32, arg->f_640), index);
          r2_fn_a_000e3ebc(index_b + index_d, ref_b);
        }
      }
      else
        if (index_b == 1)
      {
        *ref_c = 1;
      }
      index_d = index_d + 0x2f8;
      ref_c = (((void *)( ref_c))) + 1;
      item = (((void *)( item))) + 8;
    }

    index = r2_fn_000d6a8c(arg);
    outcome = r2_fn_000d5c70(arg);
    index_d = 0;
    index_b = 0;
    item = ((void *)( arg));
    while (1)
    {
      index_c = r2_fn_b_000d5f80(arg);
      if (index_c <= index_d)
        break;
      if (frame.f_40[index_d] != '\0')
      {
        index_c = r2_fn_000e3f14(arg->f_c0 + index_b);
        slot = outcome;
        if (index_c == (-1))
        {
          if (index < 1)
          {
            label_1:
            slot = 0xffffffffffffffff;

            index_c = -1;
          }
          else
          {
            item_b = GT_LOAD_P(GenObj_t17_000d7c40_tmp8, arg->f_130);
            index_c = 0;
            status = item_b->f_50;
            ref = item_b;
            while (status != (-1))
            {
              index_c = index_c + 1;
              if (index == index_c)
                goto label_1;
              ref_c = (((void *)( ref))) + 0x51;
              ref = (((void *)( ref))) + 1;
              status = *ref_c;
            }

            *(((s8 *)( ((((void *)( ((((void *)( item_b))) + index_c)))) + 0x50)))) = ((s8)( index_d));
          }
        }
        r2_fn_000e1234(GT_LOAD_P(s32, arg->f_640), index_d, index_c, arg_d, ((s32)( slot)), ((s32)( ((((u64)( slot))) >> 0x20))));
        item->f_58_u64 = slot;
      }
      index_d = index_d + 1;
      item = (((void *)( item))) + 8;
      index_b = index_b + 0x2f8;
    }

  }
  return;
}
