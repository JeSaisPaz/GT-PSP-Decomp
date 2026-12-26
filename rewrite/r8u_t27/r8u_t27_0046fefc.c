/* GT PSP EBOOT 0x0046fefc - leaf helper */
#include "r8u_t27.h"

u32 *r8u_t27_0046fefc(GenObj_t27_arg0_9eba0d *object, u32 *object2, u32 value3, u32 *object4)
{
  u32 len;
  len = *((u32 *) (void *) ((u8 *) GT_LOAD_P(void, object->f_0) + (-0xc)));
  if ((0x3ffffffcU - (len - r8u_ptr_word(object2))) < value3)
  {
    gen_callee_00356ddc(gt_u32_from_ptr(object4));
    *object4 = *object2;
    return object4;
  }
  return 0;
}
