/* GT PSP EBOOT 0x003ad2ac - leaf helper */
#include "gen_bulk2_38_d.h"

s32 *gen_38_d_003ad2ac(u32 value, s32 *object2, s32 *object3)
{
  s32 *handle;
  s32 state;
  s32 *handle2;
  (void) value;
  handle = gen_callee_003ad180(gt_ptr_from_u32(value), object2, object3);
  handle2 = ((void *) handle) + 4;
  if (object2 == handle)
  {
    return handle;
  }
  while (handle2 != object2)
  {
    state = *handle2;
    handle2 = ((void *) handle2) + 4;
    if (state != (*object3))
    {
      *handle = state;
      handle = ((void *) handle) + 4;
    }
  }

  return handle;
}
