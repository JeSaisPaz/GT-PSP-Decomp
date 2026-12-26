/* GT PSP EBOOT 0x0046ffe0 - leaf helper */
#include "r8u_t27.h"

s32 fn_str_basic_string_compare_0046ffe0(GenObj_t27_arg0_9eba0d *object, u32 value2, u32 value3, GenObj_t27_arg0_9eba0d *object4)
{
  GenFrame_0046ffe0 frame;
  u32 *handle;
  s32 state;
  u32 offset;
  u32 offset2;
  u32 state2;
  offset = *((u32 *) (GT_LOAD_P(void, object->f_0) + (-0xc)));
  if (offset < value2)
  {
    frame.f_20[0] = value3;
    gen_callee_00356edc(gen_str_004b1830);
  }
  state2 = offset - value2;
  offset2 = *((u32 *) (GT_LOAD_P(void, object4->f_0) + (-0xc)));
  if (state2 <= value3)
  {
    value3 = state2;
  }
  handle = frame.f_20;
  if (offset2 < value3)
  {
    handle = frame.f_30;
  }
  frame.f_20[0] = value3;
  frame.f_30[0] = offset2;
  state = gen_callee_00332170(GT_LOAD_P(void, object->f_0) + value2, GT_LOAD_P(void, object4->f_0), *handle);
  if (state == 0)
  {
    state = value3 - offset2;
  }
  return state;
}
