/* GT PSP EBOOT 0x0046fa98 - leaf helper */
#include "r8u_t27.h"

u32 r8u_t27_0046fa98(GenObj_t27_arg0_9eba0d *object, void *value2, u32 value3, s32 value4)
{
  s8 *handle;
  void *handle2;
  if ((value4 != 0) && ((handle = GT_LOAD_P(void, object->f_0) + value3, value3 < (*((u32 *) (GT_LOAD_P(void, object->f_0) + (-0xc)))))))
  {
    do
    {
      handle2 = gen_callee_00375998(value2, (s32) (*handle), value4);
      if (handle2 != 0)
      {
        return value3;
      }
      value3 = value3 + 1;
      handle = GT_LOAD_P(void, object->f_0) + value3;
    }
    while (value3 < (*((u32 *) (GT_LOAD_P(void, object->f_0) + (-0xc)))));
  }
  return 0xffffffff;
}
