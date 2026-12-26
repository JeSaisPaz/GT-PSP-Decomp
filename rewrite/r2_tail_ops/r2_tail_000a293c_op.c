/* GT PSP EBOOT 0x000a293c - adapted operation */
#include "r2_tail_ops.h"

void *r2_tail_000a293c_op(GenObj_tail_arg0_ae9c7a *arg, u32 *ctx_b)
{
  s8 slot;
  s32 index;
  u32 slot_b;
  u32 slot_c;
  u32 slot_d;
  u32 slot_e;
  GenObj_tail_000a293c_ptr2 *item;
  GenObj_tail_000a293c_ptr2 *item_b;
  u32 *ref;
  index = r2_fn_000a1740();
  r2_fn_00332018(ctx_b, 0, index);
  item_b = ((void *)( (&arg->f_4)));
  item = ((void *)( ctx_b));
  if (((gt_ptr_misalign(item_b, 4) | gt_ptr_misalign(ctx_b, 4))) == 0)
  {
    do
    {
      slot_b = item_b->f_4;
      slot_c = item_b->f_8;
      slot_d = item_b->f_c;
      item->f_0 = item_b->f_0;
      item_b = (((void *)( item_b))) + 0x10;
      item->f_4 = slot_b;
      item->f_8 = slot_c;
      item->f_c = slot_d;
      item = (((void *)( item))) + 0x10;
    }
    while (item_b != ((((void *)( arg))) + 0x34));
    slot = arg->f_8;
  }
  else
  {
    do
    {
      slot_b = item_b->f_0;
      slot_c = item_b->f_4;
      slot_d = item_b->f_8;
      slot_e = item_b->f_c;
      item_b = (((void *)( item_b))) + 0x10;
      item->f_0 = slot_b;
      item->f_4 = slot_c;
      item->f_8 = slot_d;
      item->f_c = slot_e;
      item = (((void *)( item))) + 16;
    }
    while (item_b != ((((void *)( arg))) + 0x34));
    slot = arg->f_8;
  }
  item = (((void *)( ctx_b))) + 48;
  arg = (((void *)( ((((void *)( arg))) + (slot * 0x180))))) + 0x30;
  item_b = (((void *)( arg))) + 8;
  ref = (((void *)( arg))) + 0x188;
  if (((gt_ptr_misalign(item_b, 4) | gt_ptr_misalign(item, 4))) == 0)
  {
    do
    {
      slot_b = item_b->f_4;
      slot_c = item_b->f_8;
      slot_d = item_b->f_c;
      item->f_0 = item_b->f_0;
      item_b = (((void *)( item_b))) + 16;
      item->f_4 = slot_b;
      item->f_8 = slot_c;
      item->f_c = slot_d;
      item = (((void *)( item))) + 16;
    }
    while ((((void *)( item_b))) != ref);
  }
  else
  {
    do
    {
      slot_b = item_b->f_0;
      slot_c = item_b->f_4;
      slot_d = item_b->f_8;
      slot_e = item_b->f_c;
      item_b = (((void *)( item_b))) + 16;
      item->f_0 = slot_b;
      item->f_4 = slot_c;
      item->f_8 = slot_d;
      item->f_c = slot_e;
      item = (((void *)( item))) + 16;
    }
    while ((((void *)( item_b))) != ref);
  }
  return ((u8 *) ctx_b) + index;
}
