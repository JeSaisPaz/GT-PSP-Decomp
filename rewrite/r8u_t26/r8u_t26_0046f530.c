/* GT PSP EBOOT 0x0046f530 - leaf helper */
#include "r8u_t26.h"

u32 r8u_t26_0046f530(GenObj_t26_arg0_9eba0d *object, u32 value2, u32 value3)
{
  if ((*((u32 *) (GT_LOAD_P(void, object->f_0) + (-0xc)))) < value2)
  {
    gen_callee_00356edc(value3);
  }
  return value2;
}
