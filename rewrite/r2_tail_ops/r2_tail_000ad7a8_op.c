/* GT PSP EBOOT 0x000ad7a8 - adapted operation */
#include "r2_tail_ops.h"

s32 r2_tail_000ad7a8_op(float arg, GenObj_t11_arg1_fb118b *arg_b, u32 arg_c, u32 arg_d)
{
  GenFrame_000ad7a8 frame;
  s32 slot_index;
  s32 slot_value;
  float speed;
  if (arg_b->f_8 != 0)
  {
    if (((u8) arg_b->f_328) == '\0')
    {
      return 0;
    }
    slot_index = r2_fn_000ad6a4(arg_c);
    slot_value = arg_b->f_2cc[slot_index];
    if (slot_value != 0)
    {
      frame.f_f4 = 0xffffffff;
      frame.f_fc = 0;
      frame.f_f8 = 0;
      frame.f_100 = arg_d;
      r2_fn_000b744c(frame.f_f0, slot_value, &frame.f_100, arg_b->f_10, slot_index);
      speed = (float) r2_fn_000b9a50(arg, GT_LOAD_P(void, arg_b->f_8_ptr), frame.f_f0, arg_b->f_10, &frame.f_100);
      return gt_fpu_trunc_w(GenMulF(speed, 3.6f));
    }
  }
  return 0;
}
