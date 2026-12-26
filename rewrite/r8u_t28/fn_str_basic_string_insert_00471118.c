/* GT PSP EBOOT 0x00471118 - leaf helper */
#include "r8u_t28.h"

void *fn_str_basic_string_insert_00471118(GenObj_t28_arg0_9eba0d *object, u32 value2, u32 value3, u32 value4)
{
  if ((*((u32 *) (void *) (GT_LOAD_P(void, object->f_0) + (-0xc)))) < value2)
  {
    gen_callee2_00356edc(gen_str_004b18f0);
  }
  return gen_callee_00470fac(object, value2, 0, value3, (s8) value4);
}
