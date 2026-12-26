/* GT PSP EBOOT 0x00472978 - leaf helper */
#include "r8u_t29.h"

void *fn_str_basic_string_basic_string_00472978(GT_PTR32(u8) *object, GT_PTR32(u8) *object2, u32 value3, u32 value4, u32 value5)
{
  u32 state;
  void *handle;
  u8 *cursor;
  cursor = GT_LOAD_P(u8, *object2);
  if ((*((u32 *) (void *) (cursor + (-0xc)))) < value3)
  {
    gen_callee_00356edc(gen_str_004b194c);
  }
  state = (*((u32 *) (void *) (cursor + (-0xc)))) - value3;
  if (state <= value4)
  {
    value4 = state;
  }
  handle = gen_callee2_00472750(cursor + value3, (value3 + cursor) + (s32) value4, value5);
  GT_STORE_P(*object, (u8 *) handle);
  return handle;
}
