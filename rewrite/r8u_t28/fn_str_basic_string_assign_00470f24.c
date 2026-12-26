/* GT PSP EBOOT 0x00470f24 - leaf helper */
#include "r8u_t28.h"

void *fn_str_basic_string_assign_00470f24(u32 value, GT_PTR32(u8) *object2, u32 value3, u32 value4)
{
  u32 state;
  u8 *cursor;
  cursor = GT_LOAD_P(u8, *object2);
  if ((*((u32 *) (void *) (cursor + (-0xc)))) < value3)
  {
    gen_callee_00356edc(gen_str_004b18a0, cursor, value4);
  }
  state = (*((u32 *) (void *) (cursor + (-0xc)))) - value3;
  if (state <= value4)
  {
    value4 = state;
  }
  return gen_callee_00470dd8(value, cursor + value3, value4);
}
