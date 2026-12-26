/* GT PSP EBOOT 0x000d3dfc - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000d3dfc_op(GenObj_t16_arg0_1332f9 *arg, void *arg_b, u32 arg_c_word, s16 *ctx_d)
{
  u8 arg_c = (u8) arg_c_word;
  GenFrame_000d3dfc frame;
  u32 slot;
  s16 status;
  u8 slot_b;
  u32 slot_c;
  s32 status_b;
  u32 slot_d;
  s32 index;
  s16 *ref;
  u16 *ref_b;
  u32 index_b;
  slot_d = 0;
  if (arg->f_640 != 0)
  {
    r2_fn_000d271c(frame.f_30, (((void *)( arg))) + 4);
    if (arg_c == '\0')
    {
      r2_fn_a_000d0988(frame.f_30, arg_b);
    }
    else
    {
      r2_fn_b_000d0988(frame.f_30, (((void *)( arg))) + 0xc);
    }
    if (ctx_d != 0)
    {
      index = 0;
      ref_b = frame.f_28;
      while (1)
      {
        status_b = r2_fn_b_000d5f80(arg);
        slot_b = status_b <= index;
        index = index + 1;
        if (slot_b)
          break;
        *ref_b = 0xffff;
        ref_b = (((void *)( ref_b))) + 2;
      }

      index_b = 0;
      ref = ctx_d;
      while (1)
      {
        index = r2_fn_b_000d5f80(arg);
        slot_b = index <= (((s32)( index_b)));
        slot = index_b & 0xff;
        slot_c = index_b >> 8;
        index_b = index_b + 1;
        if (slot_b)
          break;
        status = *ref;
        ref = (((void *)( ref))) + 2;
        if (status == (-1))
          break;
        frame.f_28[status] = (((u16)( (slot << 8)))) | ((((u16)( slot_c))) & 0xff);
      }

      r2_fn_a_000d0d48(frame.f_30, frame.f_28);
    }
    r2_fn_a_000d1028(frame.f_30, (((void *)( GT_LOAD_P(void, arg->f_130_ptr)))) + 0x5c);
    r2_fn_000e12cc(arg->f_640_u32, arg->f_130);
    r2_fn_000e25e0(GT_LOAD_P(void, arg->f_640_ptr), arg_c, ctx_d);
    r2_fn_000d1cf0(frame.f_30);
    slot_d = 1;
  }
  return slot_d;
}
