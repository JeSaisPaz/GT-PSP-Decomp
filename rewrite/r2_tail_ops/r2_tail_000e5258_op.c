/* GT PSP EBOOT 0x000e5258 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000e5258_op(GenObj_t16_arg0_04a80d *ctx, u32 op, GenObj_t16_arg2_78d518 *other)
{
  u8 result;
  u32 ready_ctx;
  u32 ready_other;
  s32 compare_a;
  s32 index;
  switch (op)
  {
    case 0:
      ready_ctx = 0;
      if (ctx->f_c != 0 && ctx->f_4 == 1)
      {
        index = r2_fn_a_000e45e8(ctx);
        ready_ctx = (index != 0);
      }
      ready_other = 0;
      if (other->f_c != 0 && other->f_4 == 1)
      {
        index = r2_fn_a_000e45e8(other);
        ready_other = (index != 0);
      }
      result = ready_other < ready_ctx;
      break;

    case 1:
      result = other->f_48 < ctx->f_48;
      break;

    case 2:
      result = 1;
      if (!((other->f_30) < (ctx->f_30)))
      {
        result = 0;
      }
      break;

    case 3:
      result = ctx->f_ac < other->f_ac;
      break;

    case 4:
      ready_ctx = r2_fn_a_000cc9cc(&ctx->f_30);
      ready_other = r2_fn_a_000cc9cc(&other->f_30);
      result = ready_ctx < ready_other;
      break;

    case 5:
      index = other->f_c;
      if (ctx->f_c == 0)
      {
        return (u8) (0);
      }
      if (index == 0)
      {
        return (u8) (0);
      }
      compare_a = r2_fn_000a195c(GT_LOAD_P(s32, ctx->f_c_ptr) + 2);
      index = r2_fn_a_000a195c(index + 8);
      return (u8) (compare_a < index);

    default:
      result = 0;
      break;
  }

  return (u8) (result);
}
