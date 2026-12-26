/* GT PSP EBOOT 0x000a6504 - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"

void r2_tail_000a6504_op(GenObj_t02_arg0_5ac96b *arg, s32 arg_b)
{
  s8 *ref;
  s8 slot;
  GenObj_t02_000a6504_tmp *item;
  GenObj_t02_000a6504_tmp2 *item_b;
  GenObj_t02_000a6504_tmp3 *item_c;
  s32 index;
  arg->f_c = arg_b;
  if (arg_b == 0)
  {
    item_b = ((void *)( (&arg->f_a0)));
    item_c = 0;
    arg = (((void *)( arg))) + 0x114;
    do
    {
      item_c = (((void *)( item_c))) + 1;
      item_b->f_8 = 0;
      item_b->f_c = 0;
      item_b->f_14_u32 = 0;
      item_b->f_18 = 0;
      item_b->f_1c = 0;
      item_b = ((void *)( (&item_b->f_1c)));
      arg->f_4 = 0;
      arg->f_8 = 0;
      arg = ((void *)( (&arg->f_c)));
    }
    while (item_c != (((void *)( 4))));
  }
  else
  {
    arg->f_15_u8 = 1;
    arg->f_16 = 2;
    arg->f_17 = 3;
    arg->f_14_u8 = 0;
    index = 0;
    item = (((void *)( arg))) + 0x114;
    item_c = (((void *)( arg))) + 0xa0;
    item_b = ((void *)( arg));
    do
    {
      slot = item_b->f_14;
      GT_STORE_P(item_c->f_c_ptr1 , arg);
      index = index + 1;
      item_c->f_8 = ((s32)( slot));
      item_c->f_14 = ((s32)( slot));
      GT_STORE_P(item_c->f_18_ptr1 , arg);
      item_c->f_1c = 0;
      item_c = (((void *)( item_c))) + 0x1c;
      ref = (((void *)( item_b))) + 0x14;
      item_b = (((void *)( item_b))) + 1;
      item->f_4 = ((s32)( (*ref)));
      GT_STORE_P(item->f_8_ptr1 , arg);
      item = (((void *)( item))) + 0xc;
    }
    while (index != 4);
    item_c = 0;
    item_b = (((void *)( arg))) + 0x30;
    do
    {
      item_c = (((void *)( item_c))) + 1;
      item_b->f_c = 0;
      item_b->f_10 = 0;
      item_b->f_14_u32 = 0;
      item_b->f_18_u8 = 0;
      item_b->f_20 = 0;
      item_b->f_1c = 0;
      item_b = (((void *)( item_b))) + 0x18;
    }
    while (item_c != (((void *)( 4))));
    arg->f_a0 = 0x123456;
    arg->f_9c = 0;
  }
  return;
}
