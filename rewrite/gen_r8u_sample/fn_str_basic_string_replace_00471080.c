/* GT PSP EBOOT 0x00471080 - leaf helper */
#include "gen_r8u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void *fn_str_basic_string_replace_00471080(GenObj_r8u_sample_arg0_9eba0d *object, u32 value2, u32 value3, u32 value4, u32 value5)
{
  u32 state;
  if ((*((u32 *) (((void *) GT_LOAD_P(void, object->f_0)) + (-0xc)))) < value2)
  {
    gen_callee_00356edc(gen_str_004b18d8);
  }
  state = (*((u32 *) (((void *) GT_LOAD_P(void, object->f_0)) + (-0xc)))) - value2;
  if (state <= value3)
  {
    value3 = state;
  }
  return gen_callee_00470fac(object, value2, value3, value4, (s8) value5);
}
