/* GT PSP EBOOT 0x00471268 - leaf helper */
#include "r8u_t28.h"

GenObj_t28_arg0_9eba0d *fn_str_basic_string_erase_00471268(GenObj_t28_arg0_9eba0d *object, u32 value2, u32 value3)
{
  u32 state;
  if ((*((u32 *) (void *) (GT_LOAD_P(void, object->f_0) + (-0xc)))) < value2)
  {
    gen_callee2_00356edc(gen_str_004b1908);
  }
  state = (*((u32 *) (void *) (GT_LOAD_P(void, object->f_0) + (-0xc)))) - value2;
  if (state <= value3)
  {
    value3 = state;
  }
  gen_callee2_00470b68(object, value2, value3, 0);
  return object;
}
