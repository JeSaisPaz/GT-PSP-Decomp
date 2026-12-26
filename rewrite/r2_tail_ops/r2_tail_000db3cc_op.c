/* GT PSP EBOOT 0x000db3cc - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000db3cc_op(GenObj_t16_arg0_54b71e *arg)
{
  u8 status;
  u8 slot;
  GenObj_t16_000db3cc_tmp *item;
  s32 status_b;
  GenObj_t16_000db3cc_tmp3 *item_b;
  s32 index;
  s32 index_b;
  s32 index_c;
  s32 status_c;
  status_c = r2_fn_a_000d5e58(arg);
  slot = 0;
  if (status_c != 0)
  {
    status_c = r2_fn_000d6160(arg);
    slot = 0;
    if (0 < status_c)
    {
      item = GT_LOAD_P(GenObj_t16_000db3cc_tmp, arg->f_130);
      slot = 0;
      if (item->f_a <= item->f_4)
      {
        if (arg->f_640 != 0)
        {
          status_c = r2_fn_000e0aa8(arg->f_640);
          if (status_c == 0)
          {
            return (u8) (0);
          }
          status_c = r2_fn_000e10f4(GT_LOAD_P(void, arg->f_640_ptr));
          if (status_c == 0)
          {
            if (((u8) GT_LOAD_P(GenObj_t16_000db3cc_tmp, arg->f_130)->f_1) == '\x03')
            {
              return (u8) (0);
            }
            status = arg->f_5bd;
          }
          else
          {
            status = arg->f_5bd;
          }
          if (status == '\0')
          {
            status_c = r2_fn_000e0a58(GT_LOAD_P(void, arg->f_640_ptr));
            if (status_c == 0)
            {
              return (u8) (0);
            }
            item = GT_LOAD_P(GenObj_t16_000db3cc_tmp, arg->f_130);
          }
          else
          {
            status_c = r2_fn_000e0a80(GT_LOAD_P(void, arg->f_640_ptr));
            if (status_c == 0)
            {
              return (u8) (0);
            }
            item = GT_LOAD_P(GenObj_t16_000db3cc_tmp, arg->f_130);
          }
        }
        status_b = r2_fn_b_000d5f80(arg);
        index_c = 0;
        index = 0;
        index_b = 0;
        while (slot = index < status_b, index = index + 1, slot)
        {
          item_b = (((void *)( GT_LOAD_P(void, arg->f_c0_ptr)))) + index_b;
          index_b = index_b + 0x2f8;
          if (item_b->f_4 == 1)
          {
            index_c = index_c + (((u32)( (item_b->f_10 != '\0'))));
          }
        }

        slot = (((s32)( (((u32)( item->f_a)))))) <= index_c;
      }
    }
  }
  return (u8) (slot);
}
