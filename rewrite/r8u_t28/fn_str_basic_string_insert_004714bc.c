/* GT PSP EBOOT 0x004714bc - leaf helper */
#include "r8u_t28.h"

void *fn_str_basic_string_insert_004714bc(void *value, u32 value2, GT_PTR32(u8) *object3, u32 value4, u32 value5)
{
  u32 state;
  u8 *cursor;
  cursor = GT_LOAD_P(u8, *object3);
  if ((*((u32 *) (void *) (cursor + (-0xc)))) < value4)
  {
    gen_callee3_00356edc(gen_str_004b18f0, value2, cursor, value5);
  }
  state = (*((u32 *) (void *) (cursor + (-0xc)))) - value4;
  if (state <= value5)
  {
    value5 = state;
  }
  return gen_callee_004712bc(value, value2, cursor + value4, value5);
}
