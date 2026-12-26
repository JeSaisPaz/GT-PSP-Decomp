/* GT PSP EBOOT 0x00426814 - two-stage selector dispatch forwarding four arguments. */
#include "r8u_t33.h"

void r8u_t33_00426814(struct R8uT33Dispatch *object, u32 value2, struct R8uT33DispatchArg *arg, u32 value4, u32 value5)
{
  u32 first = r8u_t33_first(object, arg);
  u8 *target = r8u_t33_offset_target(first, object->f_20);
  void *fn = r8u_t33_second_fn(object, target, 0);

  ((void (*)(u8 *, u32, u32, u32))fn)(target, value2, value4, value5);
}
