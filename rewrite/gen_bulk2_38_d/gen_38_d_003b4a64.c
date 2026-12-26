/* GT PSP EBOOT 0x003b4a64 - leaf helper */
#include "gen_bulk2_38_d.h"

s16 *gen_38_d_003b4a64(u32 value, s16 *object2, s32 *object3)
{
  s16 word;
  s16 *handle;
  s16 *handle2;
  (void) value;
  handle = gen_callee_003b490c(gt_ptr_from_u32(value), object2, object3);
  handle2 = ((void *) handle) + 2;
  if (object2 == handle)
  {
    return handle;
  }
  while (handle2 != object2)
  {
    word = *handle2;
    handle2 = ((void *) handle2) + 2;
    if (((s32) word) != (*object3))
    {
      *handle = word;
      handle = ((void *) handle) + 2;
    }
  }

  return handle;
}
