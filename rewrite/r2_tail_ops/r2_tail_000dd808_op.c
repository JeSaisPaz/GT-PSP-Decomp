/* GT PSP EBOOT 0x000dd808 - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_tail_000dd808_op(GenObj_t17_arg0_a71a82 *arg)
{
  GenFrame_000dd808 frame;
  s32 index;
  s32 index_b;
  s32 status;
  s32 status_b;
  GenObj_t17_000dd808_tmp5 *item;
  void *ref;
  GenObj_t17_000dd808_ptr *item_b;
  s32 index_c;
  u32 cnt;
  u64 outcome;
  s64 status_c;
  index = r2_fn_a_000e0aa8(GT_LOAD_P(void, arg->f_640_ptr));
  if ((index != 0) && ((index_c = arg->f_660, index = arg->f_65c, index_b = r2_fn_000d6a8c(arg), index_b <= ((index_c - index) >> 4))))
  {
    if (arg->f_5b5 == '\0')
    {
      r2_fn_000d8784(arg, 1);
    }
    arg->f_5b5 = 1;
    r2_fn_a_000d22fc((((void *)( arg))) + 4);
    index = r2_fn_a_000d5e58(arg);
    if (index != 0)
    {
      r2_fn_000d1ed0((((void *)( arg))) + 4, 0, *((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) arg) + 0x130)))) + 0x20)), *((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) arg) + 0x130)))) + 0x24)), 0);
    }
    outcome = r2_fn_000d5c70(arg);
    index = ((s32)( ((((u64)( outcome))) >> 0x20)));
    index_c = 0;
    for (index_b = 0; cnt = r2_fn_b_000d5f80(arg), ((u32) index_b) < cnt; index_b = index_b + 1)
    {
      item = (((void *)( GT_LOAD_P(GenObj_t17_000dd808_tmp5, arg->f_c0)))) + index_c;
      if (arg->f_640 == 0)
      {
        label_1:
        status = item->f_1c;

      }
      else
      {
        status = r2_fn_a_000d5e58(arg);
        if (status == 0)
        {
          status = item->f_1c;
        }
        else
        {
          if (item->f_c == 0)
            goto label_1;
          if (item->f_4 == 1)
          {
            status = r2_fn_a_000e45e8(item);
            if (status == 0)
            {
              status = item->f_1c;
            }
            else
            {
              status_c = r2_fn_000e0860(GT_LOAD_P(void, arg->f_640_ptr), index_b);
              status = ((s32)( ((((u64)( status_c))) >> 0x20)));
              if (status_c < 0x100000000)
              {
                if (status == 0)
                {
                  if ((((u32)( status_c))) != 0)
                    goto label_2;
                  status = item->f_1c;
                }
                else
                {
                  status = item->f_1c;
                }
              }
              else
              {
                label_2:
                if (status < index)
                {
                  ref = ((void *)( GT_LOAD_P(void, arg->f_640_ptr)));
                  label_3:
                  status_b = r2_fn_000e07b4(ref, index_b);

                  status = 0;
                  if (status_b != (-1))
                  {
                    status = status_b;
                  }
                  r2_fn_000f4a84(arg->f_14c, index_b, status);
                  ref = r2_fn_b_000e3f14(item);
                  r2_fn_000d9714(arg, index_b, ref);
                  r2_fn_000e0804(GT_LOAD_P(void, arg->f_640_ptr), index_b);
                  goto label_1;
                }

                if (status == index)
                {
                  if ((((u32)( status_c))) < (((u32)( outcome))))
                  {
                    ref = ((void *)( GT_LOAD_P(void, arg->f_640_ptr)));
                    goto label_3;
                  }
                  status = item->f_1c;
                }
                else
                {
                  status = item->f_1c;
                }
              }
            }
          }
          else
          {
            status = item->f_1c;
          }
        }
      }
      if ((status == 1) && ((status = r2_fn_000e4394(item, frame.f_30), status != 0)))
      {
        if ((item->f_4 == 0) && (frame.f_30[0] == 1))
        {
          item_b = (((void *)( GT_LOAD_P(GenObj_t17_000dd808_ptr, arg->f_77c)))) + (index_b * 0x38);
          if (item_b->f_20 == (-1))
          {
            GT_STORE_P(item_b->f_1c_ptr1 , item);
            ref = GT_LOAD_P(void, arg->f_118);
            item_b->f_30 = 0xffffffff;
            item_b->f_34 = 0xffffffff;
            GT_STORE_P(item_b->f_24_ptr1 , ref);
            GT_STORE_P(item_b->f_28_ptr1 , arg);
            item_b->f_2c = 0;
            item_b->f_0 = item->f_1c_u32;
            item_b->f_4 = arg->f_124;
            item_b->f_8 = item->f_24;
            item_b->f_c = item->f_28;
            ref = GT_LOAD_P(void, item->f_2c);
            item_b->f_10 = 0xffffffff;
            GT_STORE_P(item_b->f_14_ptr1 , ref);
            item_b->f_18 = item->f_19;
            item_b->f_20 = index_b;
            return;
          }
          return;
        }
        if ((item->f_4 == 1) && (frame.f_30[0] == 0))
        {
          r2_fn_000d2ecc(arg, index_b);
        }
      }
      index_c = index_c + 0x2f8;
    }

  }
  return;
}
