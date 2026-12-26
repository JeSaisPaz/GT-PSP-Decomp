/* GT PSP EBOOT 0x004702d8 - leaf helper */
#include "r8u_t27.h"

u32 fn_str_basic_string_copy_004702d8(GenObj_t27_arg0_9eba0d *object, u8 *object2, u32 value3, u32 value4)
{
  u32 offset;
  u8 *handle;
  u32 state;
  offset = *((u32 *) (GT_LOAD_P(void, object->f_0) + (-0xc)));
  if (offset < value4)
  {
    gen_callee_00356edc(gen_str_004b1848);
  }
  state = offset - value4;
  if (state <= value3)
  {
    value3 = state;
  }
  if (value3 != 0)
  {
    handle = GT_LOAD_P(void, object->f_0) + value4;
    if (value3 == 1)
    {
      *object2 = *handle;
      return 1;
    }
    gen_callee_00375a88(object2, handle, value3);
  }
  return value3;
}
