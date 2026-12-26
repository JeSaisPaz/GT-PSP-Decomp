/* GT PSP EBOOT 0x00320c1c - leaf helper */
#include "gen_bulk2_2c_p.h"

u32 gen_2c_p_00320c1c(GenObj_2c_p_arg0_a4730e *value, void *value2, u32 value3)
{
  s32 offset;
  void *handle;
  s32 offset2;
  u32 offset3;
  u32 offset4;
  u32 offset5;
  u32 state;
  offset3 = value->f_18;
  offset4 = offset3 - value->f_c;
  if (value3 < offset4)
  {
    offset4 = value3;
  }
  if (offset4 == 0)
  {
    return 0;
  }
  offset = value->f_4;
  offset2 = value->f_14;
  offset5 = offset4 + offset;
  handle = ((u8 *) GT_LOAD_P(void, value->f_10)) + (offset * offset2);
  state = offset4;
  if (offset3 <= offset5)
  {
    offset2 = offset2 * (offset3 - offset);
    state = offset5 - offset3;
    gen_callee_00375a88(handle, value2, offset2);
    value2 = value2 + offset2;
    handle = GT_LOAD_P(void, value->f_10);
    offset5 = state;
    if (state == 0)
      goto label_1;
    offset2 = value->f_14;
  }
  gen_callee_00375a88(handle, value2, offset2 * state);
  label_1:
  value->f_4_u32 = offset5;

  value->f_c_u32 = offset4 + value->f_c;
  return offset4;
}
