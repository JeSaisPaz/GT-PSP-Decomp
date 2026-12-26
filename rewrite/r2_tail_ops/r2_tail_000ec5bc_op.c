/* GT PSP EBOOT 0x000ec5bc - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000ec5bc_op(GenObj_t15_arg0_a2445f *arg)
{
  s16 slot;
  s32 index;
  s16 *ref;
  GenObj_t15_000ec5bc_ptr2 *item;
  GenObj_t15_000ec5bc_ptr3 *item_b;
  s32 index_b;
  s32 status;
  s16 *ref_b;
  s32 index_c;
  status = arg->f_4;
  if ((((((status != 0) && (arg->f_8 != 0)) && (arg->f_c != 0)) && ((arg->f_10 != 0) && (arg->f_14 != 0))) && ((arg->f_18 != 0) && ((arg->f_1c != 0) && (arg->f_24 != '\0')))) && ((arg->f_e8 != 0) && ((index = r2_fn_000d5ccc(status), (index == 0) && ((status = r2_fn_000d6a84(gt_ptr_from_u32(status)), status != 0))))))
  {
    ref_b = ((void *)( GT_LOAD_P(void, arg->f_dc_ptr)));
    ref = ((void *)( GT_LOAD_P(void, arg->f_e4_ptr)));
    if (ref_b != ref)
    {
      slot = *ref_b;
      while (1)
      {
        r2_fn_000ed87c(GT_LOAD_P(GenObj_t15_000ec5bc_ptr2, arg->f_cc)->f_0_u32 + (slot * 0x54), &arg->f_4, slot);
        ref = ((void *)( GT_LOAD_P(void, arg->f_e4_ptr)));
        ref_b = (((void *)( ref_b))) + 2;
        if (ref_b == ref)
          break;
        slot = *ref_b;
      }

    }
    ref_b = ((void *)( GT_LOAD_P(void, arg->f_dc_ptr)));
    if (ref_b != ref)
    {
      slot = *ref_b;
      while (1)
      {
        index = ((s32)( slot));
        status = r2_fn_000ed3a4(GT_LOAD_P(GenObj_t15_000ec5bc_ptr2, arg->f_cc)->f_0_u32 + (index * 0x54), &arg->f_4, index, ((s32)( (*(((s8 *)( ((((void *)( GT_LOAD_P(void, arg->f_d4_ptr)))) + index))))))));
        if (status != 0)
        {
          index_c = 0;
          item = GT_LOAD_P(GenObj_t15_000ec5bc_ptr2, arg->f_cc);
          while (1)
          {
            index_b = index_c * 8;
            index_c = index_c + 1;
            item_b = (((void *)( ((((void *)( ((((void *)( GT_LOAD_P(GenObj_t15_000ec5bc_ptr3, item->f_0)))) + (index * 0x54))))) + 4)))) + index_b;
            r2_fn_000ebd54(arg, item_b->f_4, item_b->f_0, index);
            if (status == index_c)
              break;
            item = GT_LOAD_P(GenObj_t15_000ec5bc_ptr2, arg->f_cc);
          }

        }
        ref_b = (((void *)( ref_b))) + 2;
        if ((((void *)( ref_b))) == GT_LOAD_P(void, arg->f_e4_ptr))
          break;
        slot = *ref_b;
      }

    }
  }
  return;
}
