/* GT PSP EBOOT 0x000a4420 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000a4420_op(GenObj_t02_arg0_5e69f4 *arg)
{
  GenFrame_000a4420 frame;
  if (arg->f_8 != 0)
  {
    frame.f_1c = arg->f_14;
    frame.f_18 = arg->f_18;
    frame.f_14 = arg->f_1c;
    arg->f_14_u32 = 0;
    arg->f_18 = 0;
    arg->f_1c = 0;
    r2_fn_003a8238(frame.f_1c, frame.f_18, frame.f_20);
    if (frame.f_1c != 0)
    {
      r2_fn_00331254(frame.f_1c);
    }
    if ((-1) < arg->f_c)
    {
      r2_fn_002ffa04(GT_LOAD_P(void, arg->f_8_ptr), ((s32)( arg->f_c)));
      arg->f_c_u16 = 0xffff;
    }
    arg->f_8_u32 = 0;
  }
  return;
}
