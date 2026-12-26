/* GT PSP EBOOT 0x0046f59c - leaf helper */
#include "r8u_t27.h"

u8 *fn_str_basic_string_at_0046f59c(GenObj_t27_arg0_9eba0d *object, u32 value2)
{
  if ((*((u32 *) (void *) ((u8 *) GT_LOAD_P(void, object->f_0) + (-0xc)))) <= value2)
  {
    gen_callee_00356edc(gen_str_004b181c);
  }
  return (u8 *) GT_LOAD_P(void, object->f_0) + value2;
}
