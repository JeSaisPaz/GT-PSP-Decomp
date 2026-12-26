/* GT PSP EBOOT 0x00420530 - leaf helper */
#include "gen_bulk2_3d_w.h"

u32 gen_3d_w_00420530(GenObj_3d_w_arg0_9eba0d *object, void *value2, u32 value3, u32 value4)
{
  s8 *handle;
  void *handle2;
  if (value3 < (*((u32 *) (((void *) GT_LOAD_P(void, object->f_0)) + (-0xc)))))
  {
    handle = ((void *) GT_LOAD_P(void, object->f_0)) + value3;
    do
    {
      handle2 = gen_callee_00375998(value2, (s32) (*handle), value4);
      if (handle2 == 0)
      {
        return value3;
      }
      value3 = value3 + 1;
      handle = ((void *) GT_LOAD_P(void, object->f_0)) + value3;
    }
    while (value3 < (*((u32 *) (((void *) GT_LOAD_P(void, object->f_0)) + (-0xc)))));
  }
  return 0xffffffff;
}
