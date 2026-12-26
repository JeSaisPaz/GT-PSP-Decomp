/* GT PSP EBOOT 0x000a5df8 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000a5df8_op(GenObj_t02_arg0_c3c950 *arg, s32 arg_b, u32 arg_c, u32 arg_d)
{
  GenFrame_000a5df8 frame;
  GenObj_t02_000a5df8_tmp *item;
  item = GT_LOAD_P(void, GT_LOAD_P(GenObj_t02_000a5df8_tmp, arg->f_8)->f_32c_ptr1) + (arg_b * 0x20);
  frame.f_20 = arg_c;
  frame.f_1c[0] = arg_d;
  r2_fn_003a9978(&frame.f_20, item);
  r2_fn_003a9950(frame.f_1c, (((void *)( item))) + 0x10);
  return (u8) (item->f_1c);
}
