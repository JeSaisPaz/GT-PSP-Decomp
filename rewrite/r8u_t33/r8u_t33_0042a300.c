/* GT PSP EBOOT 0x0042a300 - dispatch a two-argument method producing a string. */
#include "r8u_t33.h"

u32 r8u_t33_0042a300(struct R8uT33Dispatch *object, void *out, struct R8uT33DispatchArg *arg)
{
  u32 temp_buf[4];
  u32 result_buf[4];
  u32 first;
  u8 *target;
  void *fn;

  first = r8u_t33_first(object, arg);
  target = r8u_t33_offset_target(first, object->f_20);
  fn = r8u_t33_second_fn(object, target, 0);
  ((void (*)(u32 *, u8 *))fn)(temp_buf, target);
  r8u_t33_h_004289c0(result_buf, temp_buf);
  if (out != (void *)result_buf)
    r8u_t33_h_00257ad8(out, result_buf[0]);
  r8u_t33_h_002579ec(result_buf);
  return r8u_t33_h_002579ec(temp_buf);
}
