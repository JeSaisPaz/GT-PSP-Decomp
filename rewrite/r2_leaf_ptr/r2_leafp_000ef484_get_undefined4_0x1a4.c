/* GT PSP EBOOT 0x000ef484 - adapted operation */
#include "r2_leaf_ptr.h"

s32 r2_leafp_000ef484_get_undefined4_0x1a4(GenObj_mech_lp_arg0_06ecca *arg, u32 arg_b, s32 arg_c, GenObj_mech_lp_arg3_49bf41 *ctx_d, GenObj_mech_lp_arg4_b293d0 *ctx_e, GenObj_mech_lp_arg6_1180e7 *ctx_f, GenObj_mech_lp_arg6_1180e7 *ctx_g, u8 *arg_h)
{
  GenObj_mech_lp_000ef484_ptr2 *item;
  GenObj_mech_lp_000ef484_ptr2 *item_b;
  GenObj_mech_lp_000ef484_ptr3 *item_c;
  s32 index;
  ctx_d->f_0 = GenBitsF32(((u32)( ctx_g->f_0)));
  item_b = ((void *)( (&ctx_d->f_18)));
  ctx_d->f_4 = GenBitsF32(((u32)( ctx_g->f_4)));
  item_c = (((void *)( ctx_e))) + 0x10;
  index = 2;
  ctx_d->f_8 = GenBitsF32(((u32)( ctx_g->f_8)));
  ctx_e->f_0 = ctx_g->f_c;
  ctx_e->f_4 = ctx_g->f_10;
  ctx_d->f_c = GenBitsF32(((u32)( ctx_f->f_0)));
  ctx_d->f_10 = GenBitsF32(((u32)( ctx_f->f_4)));
  ctx_d->f_14 = GenBitsF32(((u32)( ctx_f->f_8)));
  ctx_e->f_8 = ctx_f->f_c;
  ctx_e->f_c = ctx_f->f_10;
  while (arg_b = (arg_b + 1) & 3, arg_b != ((arg_c + 1U) & 3))
  {
    item = (GenObj_mech_lp_000ef484_ptr2 *)(void *)(arg_h + (arg_b * 0xc));
    item_b->f_0 = item->f_0;
    index = index + 1;
    item_b->f_4 = item->f_4;
    item_b->f_8 = item->f_8;
    item_b = (((void *)( item_b))) + 0xc;
    item_c->f_0 = *((u32 *)(void *)(((u8 *) GT_LOAD_P(void, arg->f_1a4_ptr)) + (arg_b * 8)));
    item_c->f_4 = *((u32 *)(void *)(((u8 *) GT_LOAD_P(void, arg->f_1a4_ptr)) + (arg_b * 8) + 4));
    item_c = (((void *)( item_c))) + 8;
  }

  return index;
}
