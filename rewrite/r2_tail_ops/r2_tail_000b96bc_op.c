/* GT PSP EBOOT 0x000b96bc - adapted operation */
#include "r2_tail_ops.h"

float r2_tail_000b96bc_op(GenObj_t16_arg0_e39733 *arg, GenObj_t16_arg1_537845 *arg_b, GenObj_t16_arg2_4ccce6 *ctx_c, GenObj_t16_arg3_d3c893 *arg_d, u32 arg_e)
{
  GenFrame_000b96bc frame;
  s8 slot;
  u8 slot_b;
  float *cursor;
  s32 index;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  fvalue3 = arg_b->f_2c;
  if ((GT_LOAD_P(GenObj_t16_GenObjNest_000b96bc_1, ctx_c->f_4) == 0) || ((slot_b = 1, GT_LOAD_P(GenObj_t16_GenObjNest_000b96bc_1, ctx_c->f_4)->f_578 == '\0')))
  {
    slot_b = 0;
  }
  if ((GT_LOAD_P(GenObj_t16_GenObjNest_000b96bc_2, ctx_c->f_0)->f_13e2 != '\0') || slot_b)
  {
    fvalue3 = GenMulF(GenAddF(fvalue3, 0.5f), 0.5f);
    slot = arg->f_12;
  }
  else
  {
    slot = arg->f_12;
  }
  index = ((s32)( slot));
  cursor = r2_fn_0013e68c(GT_LOAD_P(GenObj_t16_GenObjNest_000b96bc_2, ctx_c->f_0), 0, index);
  fvalue = *cursor;
  fvalue4 = cursor[index + 2];
  cursor = r2_fn_0013e68c(GT_LOAD_P(GenObj_t16_GenObjNest_000b96bc_2, ctx_c->f_0), 2, index);
  fvalue3 = GenAddF(GenMulF(GenMulF(fvalue3, GenMulF(fvalue4, fvalue)), GT_LOAD_P(GenObj_t16_GenObjNest_000b96bc_2, ctx_c->f_0)->f_1350), GenMulF(GenMulF(GenSubF(1.0f, fvalue3), GenMulF(cursor[index + 2], *cursor)), GT_LOAD_P(GenObj_t16_GenObjNest_000b96bc_2, ctx_c->f_0)->f_1350));
  if (slot_b)
  {
    fvalue3 = GenMulF(fvalue3, 0.9f);
  }
  fvalue6 = arg->f_18;
  if (0.0f <= fvalue6)
  {
    if (arg->f_20 < 0.0f)
    {
      r2_fn_a_003458ac(frame.f_3c, &frame.f_40, *((float *) (((void *) arg) + 0x20)));
      fvalue3 = GenMulF(GenAddF(GenMulF(fvalue3, frame.f_40), GenMulF(frame.f_3c[0], -9.8f)), fvalue6);
    }
    else
    {
      fvalue3 = GenMulF(fvalue3, fvalue6);
    }
  }
  else
  {
    if (0.0f < arg->f_20)
    {
      r2_fn_a_003458ac(&frame.f_40, frame.f_3c, *((float *) (((void *) arg) + 0x20)));
      fvalue3 = GenAddF(GenMulF(fvalue3, frame.f_3c[0]), GenMulF(frame.f_40, 9.8f));
    }
    fvalue3 = GenMulF(fvalue3, GenNegF(fvalue6));
  }
  fvalue7 = arg_d->f_1ac;
  if (0.0f < fvalue7)
  {
    fvalue5 = GenSubF(1.0f, fvalue7);
    fvalue2 = r2_fn_00345d7c(fvalue3);
    fvalue4 = (float) r2_fn_000b74b8(fvalue2, index, arg_d, arg_e);
    fvalue5 = GenAddF(fvalue5, GenMulF(fvalue7, fvalue4));
    if (fvalue5 < 0.1f)
    {
      fvalue5 = 0.1f;
    }
    fvalue3 = GenMulF(fvalue3, fvalue5);
  }
  return fvalue3;
}
