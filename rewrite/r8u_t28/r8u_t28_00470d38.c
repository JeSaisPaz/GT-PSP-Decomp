/* GT PSP EBOOT 0x00470d38 - leaf helper */
#include "r8u_t28.h"

GenObj_t28_arg0_9eba0d *r8u_t28_00470d38(GenObj_t28_arg0_9eba0d *object, s32 value2, u32 value3, u8 *object4, s32 value5)
{
  (void) value3;
  gen_callee_00470b68(object, value2, value3, value5);
  if (value5 != 0)
  {
    if (value5 == 1)
    {
      *((u8 *) (GT_LOAD_P(void, object->f_0) + value2)) = *object4;
      return object;
    }
    gen_callee_00375a88(GT_LOAD_P(void, object->f_0) + value2, object4, value5);
  }
  return object;
}
