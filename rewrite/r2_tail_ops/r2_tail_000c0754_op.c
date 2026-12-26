/* GT PSP EBOOT 0x000c0754 - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_tail_000c0754_op(GenObj_t11_arg0_cbe165 *arg, GenObj_t11_arg1_1f5de6 *arg_b)
{
  GenObj_t11_000c0754_tmp *item;
  s32 status;
  float fvalue;
  s32 index;
  s32 index_b;
  u8 *ref;
  s32 rank;
  r2_fn_000bf8ac(arg->f_2c, arg_b->f_2c, arg->f_24);
  ref = r2_fn_a_000b7b98(arg);
  r2_fn_000bfd5c(arg->f_2c, arg_b->f_2c, arg_b->f_10, ref, arg->f_24);
  if ((ref != 0) && ((status = r2_fn_000b7b98(arg_b), status == 0)))
  {
    r2_fn_000c01ac(arg->f_2c, arg_b->f_2c, arg_b->f_10, ref, arg->f_24);
  }
  rank = r2_fn_000d61c8(arg->f_c, arg->f_10);
  index = r2_fn_000d61c8(arg_b->f_c, arg_b->f_10);
  if (((s32) (__INTPTR_TYPE__) (index + 1)) < ((s32) (__INTPTR_TYPE__) ((u32) (rank + 1))))
  {
    r2_fn_000bf858(arg, arg_b);
  }
  index_b = r2_fn_000d61c8(arg_b->f_c, arg_b->f_10);
  if ((index_b + 1) == ((u32) (rank + 2)))
  {
    item = ((void *)( GT_LOAD_P(void, arg->f_24_ptr)));
    item->f_a1 = ((s8)( arg_b->f_10));
    fvalue = r2_fn_000bf808(arg, arg_b);
    item->f_9c = fvalue;
  }
  return;
}
