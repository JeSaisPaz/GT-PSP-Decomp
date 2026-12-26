/* GT PSP EBOOT 0x000d0988 - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC diagnostic ignored "-Wcast-align"

void r2_tail_000d0988_op(GenObj_t15_arg0_39920e *ctx, GenObj_t15_arg1_39920e *ctx_b)
{
  GenObj_t15_000d0988_tmp2 *item;
  GenObj_t15_000d0988_tmp2 *item_b;
  s32 index;
  s32 index_b;
  s32 index_c;
  index_b = 0;
  GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx->f_0)->f_4 = GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx_b->f_0)->f_4;
  GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx->f_0)->f_6 = GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx_b->f_0)->f_6;
  GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx->f_0)->f_24_u8 = GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx_b->f_0)->f_24_u8;
  GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx->f_0)->f_25_u8 = GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx_b->f_0)->f_25_u8;
  *(((u16 *)( ((((void *)( GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx->f_0)))) + 8)))) = *(((u16 *)( ((((void *)( GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx_b->f_0)))) + 8))));
  *(((u16 *)( ((((void *)( GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx->f_0)))) + 10)))) = *(((u16 *)( ((((void *)( GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx_b->f_0)))) + 10))));
  *(((u16 *)( ((((void *)( GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx->f_0)))) + 0xc)))) = *(((u16 *)( ((((void *)( GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx_b->f_0)))) + 0xc))));
  *(((u16 *)( ((((void *)( GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx->f_0)))) + 0xe)))) = *(((u16 *)( ((((void *)( GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx_b->f_0)))) + 0xe))));
  *(((u32 *)( ((((void *)( GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx->f_0)))) + 0x10)))) = *(((u32 *)( ((((void *)( GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx_b->f_0)))) + 0x10))));
  *(((u32 *)( ((((void *)( GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx->f_0)))) + 0x14)))) = *(((u32 *)( ((((void *)( GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx_b->f_0)))) + 0x14))));
  *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx->f_0) + 0x48)))))) = *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx_b->f_0) + 0x48))))));
  *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx->f_0) + 0x4a)))))) = *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx_b->f_0) + 0x4a))))));
  *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx->f_0) + 0x4b)))))) = *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx_b->f_0) + 0x4b))))));
  *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx->f_0) + 0x4e)))))) = *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx_b->f_0) + 0x4e))))));
  *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx->f_0) + 0x50)))))) = *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx_b->f_0) + 0x50))))));
  *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx->f_0) + 0x55)))))) = *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx_b->f_0) + 0x55))))));
  *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx->f_0) + 0x4d)))))) = *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx_b->f_0) + 0x4d))))));
  do
  {
    *(((u16 *)( (((index_b * 2) + (void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx->f_0)) + 0x40)))) = *(((u16 *)( (((index_b * 2) + (void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx_b->f_0)) + 0x40))));
    item = index_b + (void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx_b->f_0);
    item_b = index_b + (void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx->f_0);
    index_b = index_b + 1;
    item_b->f_58 = item->f_58;
  }
  while (index_b != 4);
  index_b = 0;
  *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx->f_0) + 0x60)))))) = *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx_b->f_0) + 0x60))))));
  do
  {
    index = index_b * 2;
    item = index_b + (void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx_b->f_0);
    item_b = index_b + (void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx->f_0);
    index_b = index_b + 1;
    item_b->f_61 = item->f_61;
    *(((u16 *)( ((index + (void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx->f_0)) + 0x66)))) = *(((u16 *)( ((index + (void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx_b->f_0)) + 0x66))));
  }
  while (index_b != 4);
  index_b = 0;
  *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx->f_0) + 0x6e)))))) = *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx_b->f_0) + 0x6e))))));
  *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx->f_0) + 0x6f)))))) = *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx_b->f_0) + 0x6f))))));
  *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx->f_0) + 0x70)))))) = *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx_b->f_0) + 0x70))))));
  *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx->f_0) + 0x72)))))) = *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx_b->f_0) + 0x72))))));
  *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx->f_0) + 0x73)))))) = *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx_b->f_0) + 0x73))))));
  *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx->f_0) + 0x74)))))) = *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx_b->f_0) + 0x74))))));
  *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx->f_0) + 0x71)))))) = *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx_b->f_0) + 0x71))))));
  *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx->f_0) + 0x76)))))) = *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx_b->f_0) + 0x76))))));
  *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx->f_0) + 0x77)))))) = *(((u8 *)( (((GenObj_t15_000d0988_tmp2 *) ((void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx_b->f_0) + 0x77))))));
  do
  {
    index_c = index_b * 2;
    index_b = index_b + 1;
    *(((u16 *)( ((index_c + (void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx->f_0)) + 0x7a)))) = *(((u16 *)( ((index_c + (void *) GT_LOAD_P(GenObj_t15_000d0988_tmp2, ctx_b->f_0)) + 0x7a))));
  }
  while (index_b != 4);
  return;
}
