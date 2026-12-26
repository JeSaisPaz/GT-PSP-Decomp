/* GT PSP EBOOT 0x00450c20 - leaf helper */
#include "r8u_t24.h"

void *r8u_t24_00450c20(void *value, GenObj_t24_arg1_a044cc *value2, void *value3)
{
  GenFrame_00450c20 frame;
  GenObj_t24_00450c20_ptr *entry;
  gen_callee_00358450(value, ((void *) value2) + 0x6c);
  gen_callee_0036194c(frame.f_2c, value2, value3);
  gen_callee_0035934c(frame.f_2c);
  gen_callee2_004508c4(value2, value3);
  entry = GT_LOAD_P(GenObj_t24_00450c20_ptr, value2->f_78);
  if (entry != 0)
  {
    gen_callee2_00358450(frame.f_30, ((void *) entry) + 0x1c);
    GT_LOAD_FN(GenVfn_00450c20_1, GT_LOAD_P(GenVt_00450c20_ptr, entry->f_0)->f_8)(entry, value3);
    gen_callee_003591e0(((void *) entry) + 0x1c, value3);
    gen_callee_0035934c(frame.f_30);
  }
  return value;
}
