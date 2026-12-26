/* GT PSP EBOOT 0x00429cf8 - two-stage selector dispatch with no arguments or result. */
#include "r8u_t33.h"

void r8u_t33_00429cf8(struct R8uT33Dispatch *object, u32 value2, struct R8uT33DispatchArg *arg)
{
  u32 first = r8u_t33_first(object, arg);
  u8 *target = r8u_t33_offset_target(first, object->f_20);
  void *fn = r8u_t33_second_fn(object, target, 0);

  (void)value2;
  ((void (*)(u8 *))fn)(target);
}
