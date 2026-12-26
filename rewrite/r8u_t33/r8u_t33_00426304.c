/* GT PSP EBOOT 0x00426304 - seed a string buffer, dispatch two calls, format the result. */
#include "r8u_t33.h"

u32 r8u_t33_00426304(struct R8uT33Dispatch *object, u8 *out, struct R8uT33DispatchArg *arg, u32 value4, void *value5)
{
  u32 source_buf[4];
  u32 result_buf[4];
  u32 first;
  u32 result;
  u8 *target;
  void *fn;

  (void)value4;
  r8u_t33_h_00283380(source_buf, value5);
  first = r8u_t33_first(object, arg);
  target = r8u_t33_offset_target(first, object->f_20);
  fn = r8u_t33_second_fn(object, target, 0);
  result = ((u32 (*)(u8 *, u32 *))fn)(target, source_buf);
  r8u_t33_h_00388564(result_buf, result);
  if (out != (u8 *)result_buf)
    r8u_t33_h_00257ad8(out, result_buf[0]);
  r8u_t33_h_002579ec(result_buf);
  return r8u_t33_h_002579ec(source_buf);
}
