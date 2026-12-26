/* GT PSP EBOOT 0x00434048 - dispatch with a 64-bit helper result split across a2/a3. */
#include "r8u_t33.h"

void r8u_t33_00434048(struct R8uT33Dispatch *object, u32 value2, struct R8uT33DispatchArg *arg, u32 value4, void *value5)
{
  u64 helper;
  u32 first;
  u8 *target;
  void *fn;

  (void)value2;
  (void)value4;
  helper = r8u_t33_h_0029e854(value5);
  first = r8u_t33_first(object, arg);
  target = r8u_t33_offset_target(first, object->f_20);
  fn = r8u_t33_second_fn(object, target, 0);
  ((void (*)(u8 *, u32, u32, u32))fn)(target, first, (u32)helper, (u32)(helper >> 32));
}
