/* GT PSP EBOOT 0x0047088c - leaf helper */
#include "r8u_t28.h"

u8 *fn_str_basic_string_s_construct_nul_0047088c(u8 *object, u8 *object2)
{
  u8 word;
  GenObj_t28_0047088c_ptr *entry;
  s32 offset;
  u8 *handle;
  if (object == object2)
  {
    return (u8 *) gen_arrs32_005734a4;
  }
  if ((object == 0) && (object2 != 0))
  {
    gen_callee_00356adc(gen_str_004b1874);
  }
  offset = (s32) (object2 - object);
  entry = (GenObj_t28_0047088c_ptr *) gen_callee_00470398((u32) offset, 0);
  handle = entry->f_c;
  if (offset == 1)
  {
    entry->f_c[0] = *object;
  }
  else
  {
    gen_callee_00375a88(handle, object, (u32) offset);
  }
  word = gen_u8_004d7e28;
  entry->f_0 = offset;
  entry->f_8 = 0;
  handle[offset] = word;
  return handle;
}
