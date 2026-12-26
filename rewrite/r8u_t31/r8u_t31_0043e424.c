/* GT PSP EBOOT 0x0043e424 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u64 r8u_t31_0043e424(u32 *object, s32 value2, GenObj_t31_arg2_9eba0d *object3)
{
  s32 state;
  u32 *handle;
  GenObj_t31_arg2_9eba0d *entry;
  void *handle2;
  s32 offset;
  s32 offset2;
  void *handle3;
  offset2 = (value2 - ((s32) R8U_A(object))) >> 3;
  handle = object;
  if (0 < offset2)
  {
    handle3 = GT_LOAD_P(void, object3->f_0);
    offset = (value2 - ((s32) R8U_A(object))) >> 4;
    do
    {
      entry = R8U_P(R8U_A((void *) object) + ((offset * 2) * 4));
      handle2 = GT_LOAD_P(void, entry->f_0);
      state = gen_callee3_00331fd8(handle2, handle3);
      if (state < 0)
      {
        object = R8U_P(R8U_A((void *) entry) + 8);
        offset2 = (offset2 - offset) + (-1);
      }
      else
      {
        state = gen_callee3_00331fd8(handle3, handle2);
        if ((-1) < state)
        {
          handle = gen_callee_0043e398(object, entry, object3, handle2);
          entry = gen_callee_0043e30c(R8U_P(R8U_A((void *) entry) + 8), R8U_P(R8U_A((void *) object) + ((offset2 * 2) * 4)), object3, handle);
          goto label_1;
        }
        offset2 = offset;
      }
      offset = offset2 >> 1;
      handle = object;
    }
    while (0 < offset2);
  }
  entry = (void *) handle;
  label_1:
  return (((u64) R8U_A(entry)) << 32) | ((u32) R8U_A(handle));

}
