/* GT PSP EBOOT 0x000e3fec - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000e3fec_op(GenObj_t13_arg0_e378e8 *arg, u32 *ctx_b, GenObj_t13_arg2_c70445 *ctx_c)
{
  s32 index;
  u32 *ref;
  GenObj_t13_000e3fec_tmp2 *item;
  u32 *ref_b;
  u32 slot;
  s32 index_b;
  s32 off;
  item = GT_LOAD_P(GenObj_t13_000e3fec_tmp2, arg->f_2e4);
  if ((item == 0) || ((index_b = 0, ref = ((void *)( ctx_c)), ((u8) item->f_3) == '\0')))
  {
    off = 0;
    do
    {
      ref = (u32 *) (void *) (((u8 *) ctx_b) + off);
      ref_b = (u32 *) (void *) (((u8 *) ctx_c) + off);
      off = off + 4;
      *ref = 0;
      *ref_b = 0;
    }
    while (off != 0xc);
    slot = 0;
  }
  else
  {
    while (1)
    {
      index = index_b * 4;
      index_b = index_b + 1;
      *ctx_b = *(((u32 *)( ((((void *)( ((((void *)( item))) + index)))) + 0x20))));
      ctx_b = (((void *)( ctx_b))) + 4;
      *ref = 0;
      ref = (((void *)( ref))) + 4;
      if (index_b == 3)
        break;
      item = GT_LOAD_P(GenObj_t13_000e3fec_tmp2, arg->f_2e4);
    }

    slot = 1;
    ctx_c->f_4 = GenBitsF32(((u32)( GT_LOAD_P(GenObj_t13_000e3fec_tmp2, arg->f_2e4)->f_2c)));
  }
  return slot;
}
