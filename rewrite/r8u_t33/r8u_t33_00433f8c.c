/* GT PSP EBOOT 0x00433f8c - copy an input reference and pass it to the selected method. */
#include "r8u_t33.h"

u32 r8u_t33_00433f8c(struct R8uT33Dispatch *object, u32 value2, struct R8uT33DispatchArg *arg, u32 value4, void *value5)
{
  u32 temp_buf[4];
  u32 first;
  u8 *target;
  void *fn;

  (void)value2;
  (void)value4;
  r8u_t33_h_00257a78(temp_buf, value5);
  first = r8u_t33_first(object, arg);
  target = r8u_t33_offset_target(first, object->f_20);
  fn = r8u_t33_second_fn(object, target, 0);
  ((void (*)(u8 *, u32 *))fn)(target, temp_buf);
  return r8u_t33_h_002579ec(temp_buf);
}
