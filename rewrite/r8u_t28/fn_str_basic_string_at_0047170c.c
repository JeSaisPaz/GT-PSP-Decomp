/* GT PSP EBOOT 0x0047170c - leaf helper */
#include "r8u_t28.h"

u8 *fn_str_basic_string_at_0047170c(GT_PTR32(u8) *object, u32 value2)
{
  u8 *cursor;
  cursor = GT_LOAD_P(u8, *object);
  if ((*((u32 *) (void *) (cursor + (-0xc)))) <= value2)
  {
    gen_callee2_00356edc(gen_str_004b181c);
  }
  if ((-1) < (*((s32 *) (void *) (cursor + (-4)))))
  {
    gen_callee2_00471524(object);
    cursor = GT_LOAD_P(u8, *object);
  }
  return cursor + value2;
}
