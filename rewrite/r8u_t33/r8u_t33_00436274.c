/* GT PSP EBOOT 0x00436274 - dispatch a float-producing method and format it into a string. */
#include "r8u_t33.h"

u32 r8u_t33_00436274(struct R8uT33Dispatch *object, u8 *out, struct R8uT33DispatchArg *arg)
{
  u32 result_buf[4];
  u32 first;
  float result;
  u8 *target;
  void *fn;

  first = r8u_t33_first(object, arg);
  target = r8u_t33_offset_target(first, object->f_20);
  fn = r8u_t33_second_fn(object, target, 0);
  result = ((float (*)(u8 *))fn)(target);
  r8u_t33_h_003885ac(result_buf, result);
  if (out != (u8 *)result_buf)
    r8u_t33_h_00257ad8(out, result_buf[0]);
  return r8u_t33_h_002579ec(result_buf);
}
