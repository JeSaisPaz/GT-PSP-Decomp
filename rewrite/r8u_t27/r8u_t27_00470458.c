/* GT PSP EBOOT 0x00470458 - leaf helper */
#include "r8u_t27.h"

u8 *r8u_t27_00470458(GenObj_t27_arg0_1014b4 *object, u32 value2, s32 value3)
{
  u8 word;
  GenObj_t27_00470458_ptr *entry;
  s32 state;
  s32 offset;
  u8 *handle;
  entry = (GenObj_t27_00470458_ptr *) gen_callee_00470398((u32) (object->f_0 + value3), (u32) object->f_4, value2);
  word = gen_u8_004d7e28;
  state = object->f_0;
  handle = entry->f_c;
  offset = 0;
  if (state != 0)
  {
    if (state == 1)
    {
      entry->f_c[0] = (u8) object->f_c;
      offset = object->f_0;
      entry->f_8 = 0;
      entry->f_0 = offset;
      handle[offset] = word;
      return handle;
    }
    gen_callee_00375a88(handle, &object->f_c, (u32) state);
    offset = object->f_0;
  }
  entry->f_0 = offset;
  entry->f_8 = 0;
  handle[offset] = word;
  return handle;
}
