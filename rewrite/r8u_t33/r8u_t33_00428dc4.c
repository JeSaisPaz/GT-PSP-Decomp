/* GT PSP EBOOT 0x00428dc4 - dispatch helper result as a single argument to the selected method. */
#include "r8u_t33.h"

void r8u_t33_00428dc4(struct R8uT33Dispatch *object, u32 value2, struct R8uT33DispatchArg *arg, u32 value4, void *value5)
{
  u32 helper;
  u32 first;
  u8 *target;
  void *fn;

  (void)value2;
  (void)value4;
  helper = r8u_t33_h_0029e920(value5);
  first = r8u_t33_first(object, arg);
  target = r8u_t33_offset_target(first, object->f_20);
  fn = r8u_t33_second_fn(object, target, 0);
  ((void (*)(u8 *, u32))fn)(target, helper);
}
