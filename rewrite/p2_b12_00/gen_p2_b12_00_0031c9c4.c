/* GT PSP EBOOT 0x0031c9c4 - leaf helper */
#include "p2_b12_00.h"
u32 gen_p2_b12_00_0031c9c4(Arg0Object_f8fe6f *object, void *value2, u32 *object3)
{
  s32 state;
  s32 offset;
  s32 status;
  status = object->u32_4;
  if (status != 0)
  {
    object = GT_LOAD_P(void, object->voidptr_0);
    offset = 0;
    do
    {
      offset = offset + 1;
      state = FUN_d1d3_00331fd8(GT_LOAD_P(void, object->voidptr_4), value2);
      if (state == 0)
      {
        if (object3 == 0)
        {
          return 1;
        }
        *object3 = object->u32_0;
        return 1;
      }
      object = ((void *) object) + 8;
    }
    while (offset != status);
  }
  return 0;
}
