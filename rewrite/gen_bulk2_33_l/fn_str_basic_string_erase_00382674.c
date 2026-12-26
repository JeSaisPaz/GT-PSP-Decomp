/* GT PSP EBOOT 0x00382674 - leaf helper */
#include "gen_bulk2_33_l.h"

void fn_str_basic_string_erase_00382674(GenObj_33_l_arg0_9eba0d *object, u32 value2, s8 value3)
{
  u32 state;
  state = *((u32 *) (((void *) GT_LOAD_P(void, object->f_0)) + (-0xc)));
  if (0x3ffffffc < value2)
  {
    gen_callee2_00356ddc(gen_str_00493c18);
  }
  if (state < value2)
  {
    gen_callee_00382598(object, value2 - state, value3);
    return;
  }
  if (state <= value2)
  {
    return;
  }
  if (state < value2)
  {
    gen_callee_00356edc(gen_str_00493c30);
  }
  gen_callee_0038234c(object, value2, state - value2, 0);
  return;
}
