/* GT PSP EBOOT 0x00395e48 - leaf helper */
#include "gen_bulk2_38_a.h"

void fn_str_basic_string_erase_00395e48(GenObj_38_a_arg0_9eba0d *object, u32 value2, u32 value3)
{
  u32 state;
  state = *((s32 *)(void *)((u8 *) GT_LOAD_P(void, object->f_0) - 0xc));
  if (0x3ffffffc < value2)
  {
    gen_callee3_00356ddc(gen_str_0049bfe4);
  }
  if (state < value2)
  {
    gen_callee_00395d6c(object, value2 - state, (s8) value3);
    return;
  }
  if (state <= value2)
  {
    return;
  }
  if (state < value2)
  {
    gen_callee_00356edc(gen_str_0049bffc);
  }
  gen_callee_003903a0(object, value2, state - value2, 0);
  return;
}
