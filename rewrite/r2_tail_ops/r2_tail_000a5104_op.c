/* GT PSP EBOOT 0x000a5104 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000a5104_op(GenObj_t02_arg0_008b19 *arg, GenObj_t02_arg1_d0ad12 *ctx_b, s32 arg_c)
{
  GenObj_t02_000a5104_tmp *item;
  GenObj_t02_000a5104_ptr *item_b;
  item = r2_fn_000a66d8((((void *)( GT_LOAD_P(void, arg->f_8_ptr)))) + 0x270);
  item_b = (((void *)( GT_LOAD_P(GenObj_t02_000a5104_ptr, item->f_3c)))) + (arg_c * 0x18);
  ctx_b->f_0 = GenBitsF32(((u32)( item_b->f_0)));
  ctx_b->f_4 = GenBitsF32(((u32)( item_b->f_4)));
  ctx_b->f_8 = GenBitsF32(((u32)( item_b->f_8)));
  ctx_b->f_c = GenBitsF32(((u32)( item_b->f_c)));
  ctx_b->f_10 = GenBitsF32(((u32)( item_b->f_10)));
  ctx_b->f_14 = GenBitsF32(((u32)( item_b->f_14)));
  return;
}
