/* GT PSP EBOOT 0x000c35c4 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000c35c4_op(GenObj_t15_arg0_253d30 *arg, GenObj_t15_arg1_7cdaae *arg_b)
{
  GenObj_t15_000c35c4_ptr *item;
  GenObj_t15_000c35c4_ptr2 *item_b;
  s32 status;
  u32 status_b;
  s32 index;
  u32 index_b;
  if (GT_LOAD_P(GenObj_t15_000c35c4_ptr2, arg->f_4) == 0)
  {
    status_b = arg->f_14;
    GT_STORE_P(arg->f_4_ptr2 , ((void *)( arg_b)));
    item = (GenObj_t15_000c35c4_ptr *) (void *) (((u8 *) arg_b) + arg->f_18_u32);
    GT_STORE_P(arg->f_18_ptr3 , ((void *)( item)));
    if (status_b != 0)
    {
      index_b = 0;
      do
      {
        if (item->f_0 != 0)
        {
          item_b = (GenObj_t15_000c35c4_ptr2 *) (void *) (((u8 *) GT_LOAD_P(void, arg->f_4_ptr2)) + item->f_0);
          GT_STORE_P(item->f_0_ptr , (void *) item_b);
          status = item_b->f_0;
          if (status == 0)
          {
            item->f_0 = 0;
            status_b = arg->f_14;
          }
          else
          {
            if (0 < status)
            {
              index = 0;
              do
              {
                index = index + 1;
                item_b->f_44 = GenNegF((float) item_b->f_44);
                item_b->f_48 = GenNegF((float) item_b->f_48);
                item_b->f_64 = GenAddF((float) item_b->f_64, 3.1415927f);
                item_b = (((void *)( item_b))) + 0x40;
              }
              while (status != index);
            }
            status_b = arg->f_14;
          }
        }
        index_b = index_b + 1;
        item = (((void *)( item))) + 4;
      }
      while (index_b < status_b);
    }
  }
  return;
}
