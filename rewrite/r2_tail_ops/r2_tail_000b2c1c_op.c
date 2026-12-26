/* GT PSP EBOOT 0x000b2c1c - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000b2c1c_op(u32 arg, GenObj_t16_arg2_99836e *ctx_b, GenObj_t16_arg2_99836e *ctx_c, GenObj_t16_arg3_0e669a *ctx_d)
{
  GenFrame_000b2c1c frame;
  u8 slot;
  u8 slot_b;
  u16 slot_c;
  GenObj_t16_arg3_0e669a *item;
  GenObj_t16_arg3_0e669a *item_b;
  GenObj_t16_arg3_0e669a *item_c;
  u32 slot_d;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  slot_c = ctx_c->f_2;
  slot = ctx_c->f_0;
  slot_b = ctx_c->f_1;
  frame.f_4c = slot;
  frame.f_4b = slot_b;
  frame.f_4a = slot_c;
  item = r2_fn_000b2698(arg, &frame.f_4c);
  frame.f_50 = slot;
  frame.f_4f = slot_b;
  frame.f_4e = slot_c;
  item_b = r2_fn_000b2600(arg, &frame.f_50);
  frame.f_54 = slot;
  frame.f_53 = slot_b;
  frame.f_52 = slot_c;
  item_c = r2_fn_000b26e8(arg, &frame.f_54);
  fvalue5 = GenSubF(item->f_4, GenMulF(GenAddF(item_b->f_4, item_c->f_4), 0.5f));
  fvalue6 = GenSubF(item->f_0, GenMulF(GenAddF(item_b->f_0, item_c->f_0), 0.5f));
  frame.f_58 = slot;
  frame.f_57 = slot_b;
  frame.f_56 = slot_c;
  item = r2_fn_000b2698(arg, &frame.f_58);
  frame.f_5c = ctx_b->f_0;
  frame.f_5b = ctx_b->f_1;
  frame.f_5a = ctx_b->f_2;
  item_b = r2_fn_000b2698(arg, &frame.f_5c);
  fvalue = item_b->f_4;
  fvalue4 = item->f_4;
  fvalue3 = GenSubF(item->f_0, item_b->f_0);
  frame.f_60 = slot;
  frame.f_5f = slot_b;
  frame.f_5e = slot_c;
  item = r2_fn_000b2698(arg, &frame.f_60);
  slot_d = 1;
  fvalue2 = GenSubF(GenMulF(fvalue6, GenSubF(fvalue4, fvalue)), GenMulF(fvalue5, fvalue3));
  if ((0.0f <= GenMulF(fvalue2, GenSubF(GenMulF(GenSubF(fvalue4, fvalue), GenSubF(ctx_d->f_0, item->f_0)), GenMulF(fvalue3, GenSubF(ctx_d->f_4, item->f_4))))) || (GenMulF(fvalue2, GenSubF(GenMulF(fvalue6, GenSubF(ctx_d->f_4, item->f_4)), GenMulF(fvalue5, GenSubF(ctx_d->f_0, item->f_0)))) <= 0.0f))
  {
    slot_d = 0;
  }
  return slot_d;
}
