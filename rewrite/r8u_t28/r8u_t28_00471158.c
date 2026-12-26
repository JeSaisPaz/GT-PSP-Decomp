/* GT PSP EBOOT 0x00471158 - leaf helper */
#include "r8u_t28.h"

void *r8u_t28_00471158(GenObj_t28_arg0_9eba0d *object, u32 value2, s32 value3_word)
{
  s8 value3 = (s8) value3_word;
  return gen_callee2_00470fac(object, 0, *((u32 *) (void *) (GT_LOAD_P(void, object->f_0) + (-0xc))), value2, (s32) value3);
}
