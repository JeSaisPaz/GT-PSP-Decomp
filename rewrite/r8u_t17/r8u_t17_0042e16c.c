/* GT PSP EBOOT 0x0042e16c - leaf helper */
#include "r8u_t17.h"

u32 r8u_t17_0042e16c(u32 value, u32 value2, GenObj_t17_arg2_989540 *object3)
{
  GenFrame_0042e16c frame;
  GenFp_0042e16c_ptr word;
  GenObj_t17_0042e16c_ptr2 *entry;
  (void) value;
  gen_callee_0042d7cc(value2, frame.f_18);
  entry = GT_LOAD_P(GenObj_t17_0042e16c_ptr2, object3->f_0);
  if (entry == 0)
  {
    gen_callee_0042d41c(&frame.f_1c, 0, frame.f_18[0], frame.f_18[1]);
    if (((void *) object3) != (&frame.f_1c))
    {
      gen_callee2_00257ad8(object3, frame.f_1c);
    }
    return gen_callee_002579ec(&frame.f_1c);
  }
  else
  {
    word = GT_LOAD_FN(GenFp_0042e16c_ptr, GT_LOAD_P(GenVt_0042e16c_ptr2, entry->f_0)->f_f4);
    gen_callee_0042d41c(frame.f_20, 0, frame.f_18[0], frame.f_18[1]);
    (*word)(entry, frame.f_20);
    return gen_callee_002579ec(frame.f_20);
  }
}
