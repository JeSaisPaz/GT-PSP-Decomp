/* GT PSP EBOOT 0x000ef304 - adapted operation */
#include "r2_tail_ops.h"

float r2_tail_000ef304_op(GenObj_t13_arg0_86e5b0 *arg, GenObj_t13_arg1_7e298e *ctx_b, s32 arg_c)
{
  u32 slot;
  GenObj_t13_000ef304_fval3 *item;
  GenObj_t13_000ef304_fval2 *item_b;
  GenObj_t13_000ef304_fval3 *item_c;
  GenObj_t13_000ef304_fval4 *item_d;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
  item_d = ((void *)( GT_LOAD_P(void, arg->f_1ac_ptr)));
  item_b = (((void *)( GT_LOAD_P(void, arg->f_1a8_ptr)))) + (arg_c * 0xc);
  fvalue7 = item_b->f_0;
  slot = (arg_c + 1U) & 3;
  item_c = (((void *)( GT_LOAD_P(void, arg->f_1a8_ptr)))) + (slot * 0xc);
  fvalue8 = GenSubF(item_c->f_4, item_b->f_4);
  fvalue5 = GenSubF(item_c->f_0, fvalue7);
  item = (((void *)( GT_LOAD_P(void, arg->f_1a4_ptr)))) + (slot * 8);
  item_c = (((void *)( GT_LOAD_P(void, arg->f_1a4_ptr)))) + (arg_c * 8);
  fvalue = item_c->f_0;
  fvalue2 = GenDivF(GenNegF(GenAddF(GenAddF(GenAddF(GenMulF(fvalue7, item_d->f_0), GenMulF(item_b->f_4, item_d->f_4)), GenMulF(item_b->f_8, item_d->f_8)), item_d->f_c)), GenAddF(GenMulF(fvalue5, item_d->f_0), GenMulF(fvalue8, item_d->f_4)));
  fvalue3 = item->f_0;
  fvalue4 = item_c->f_4;
  fvalue6 = item->f_4;
  ctx_b->f_0 = GenAddF(fvalue7, GenMulF(fvalue5, fvalue2));
  ctx_b->f_4 = GenAddF(item_b->f_4, GenMulF(fvalue8, fvalue2));
  ctx_b->f_8 = item_b->f_8;
  ctx_b->f_c = GenAddF(item_c->f_0, GenMulF(GenSubF(fvalue3, fvalue), fvalue2));
  ctx_b->f_10 = GenAddF(item_c->f_4, GenMulF(GenSubF(fvalue6, fvalue4), fvalue2));
  return fvalue2;
}
