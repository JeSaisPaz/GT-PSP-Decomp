/* GT PSP EBOOT 0x004725e8 - leaf helper */
#include "r8u_t29.h"

u8 *r8u_t29_004725e8(u8 *object, u8 *object2)
{
  u8 word;
  GenObj_t29_004725e8_ptr *entry;
  s32 offset;
  u8 *handle;
  if (object == object2)
  {
    return (u8 *) gen_arrs32_005734a4;
  }
  offset = (s32) (object2 - object);
  entry = (GenObj_t29_004725e8_ptr *) gen_callee_00470398((u32) offset, 0);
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
