/* GT PSP EBOOT 0x00243388 - leaf helper */
#include "r4u_adhoc.h"

void fn_str_textconv_00243388(s32 *object)
{
  s32 state;
  state = *object;
  if (state == 0)
  {
    r4u_callee_00257b7c(r4u_str_004aab94);
  }
  r4u_callee2_00382fb0(state, r4u_str_004aab9c, (u32) (__UINTPTR_TYPE__) r4u_data_00243638);
  return;
}
