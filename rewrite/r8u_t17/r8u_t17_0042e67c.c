/* GT PSP EBOOT 0x0042e67c - leaf helper */
#include "r8u_t17.h"

u32 r8u_t17_0042e67c(u32 value, u32 value2, GenObj_t17_arg2_1fe232 *object3)
{
  GenFrame_0042e67c frame;
  GenFp_0042e67c_ptr word;
  GenObj_t17_0042e67c_ptr2 *entry;
  (void) value;
  gen_callee_0042db5c(value2, frame.f_30);
  entry = GT_LOAD_P(GenObj_t17_0042e67c_ptr2, object3->f_0);
  if (entry == 0)
  {
    gen_callee_0042d550(frame.f_28, (s32) frame.f_30[0]);
    if (((void *) object3) != frame.f_28)
    {
      gen_callee2_00257ad8(object3, frame.f_28[0]);
    }
    return gen_callee_002579ec(frame.f_28);
  }
  else
  {
    word = GT_LOAD_FN(GenFp_0042e67c_ptr, GT_LOAD_P(GenVt_0042e67c_ptr2, entry->f_0)->f_f4);
    gen_callee_0042d550(frame.f_2c, (s32) frame.f_30[0]);
    (*word)(entry, frame.f_2c);
    return gen_callee_002579ec(frame.f_2c);
  }
}
