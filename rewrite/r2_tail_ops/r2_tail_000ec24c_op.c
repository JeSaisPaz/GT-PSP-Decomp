/* GT PSP EBOOT 0x000ec24c - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000ec24c_op(GenObj_tailfin_arg0_8ac362 *arg, GenObj_tailfin_arg1_31e67e *ctx_b)
{
  s32 index;
  GenObj_tailfin_000ec24c_ptr *item;
  GenObj_tailfin_000ec24c_ptr2 *item_b;
  s32 index_b;
  s32 index_c;
  s32 status;
  status = arg->f_4;
  if ((((((status != 0) && (arg->f_8 != 0)) && (arg->f_c != 0)) && ((arg->f_10 != 0) && (arg->f_14 != 0))) && (((arg->f_18 != 0) && ((arg->f_1c != 0) && (arg->f_24 != '\0'))) && (arg->f_e8 != 0))) && ((index = r2_fn_000d5ccc(status), index == 0)))
  {
    status = r2_fn_000d6a84(gt_ptr_from_u32(status));
    if (status != 0)
    {
      index = ctx_b->f_0;
      status = ((s32)( GT_LOAD_P(GenObj_tailfin_000ec24c_ptr, arg->f_cc)->f_4));
      if (((((-1) < index) && (index < status)) && ((ctx_b->f_4 < 0) || (status <= ctx_b->f_4))) && ((status = ((s32)( (*(((s8 *)( ((((void *)(((u8 *)(GT_LOAD_P(void, arg->f_d4_ptr))) + (index))))))))))), status != 0)))
      {
        status = r2_fn_000ed2c0(gt_ptr_from_u32(GT_LOAD_P(GenObj_tailfin_000ec24c_ptr, arg->f_cc)->f_0_u32 + (index * 0x54)), index, status, &arg->f_4, ctx_b);
        if (status != 0)
        {
          index_c = 0;
          item = GT_LOAD_P(GenObj_tailfin_000ec24c_ptr, arg->f_cc);
          while (1)
          {
            index_b = index_c * 8;
            index_c = index_c + 1;
            item_b = (((void *)(((u8 *)(((void *)(((u8 *)(((void *)(((u8 *)(GT_LOAD_P(GenObj_tailfin_000ec24c_ptr2, item->f_0))) + ((index * 0x54)))))) + (4))))) + (index_b))));
            r2_fn_000ebd54(arg, item_b->f_4, item_b->f_0, index);
            if (status == index_c)
              break;
            item = GT_LOAD_P(GenObj_tailfin_000ec24c_ptr, arg->f_cc);
          }

        }
      }
    }
  }
  return;
}
