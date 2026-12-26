/* GT PSP EBOOT 0x004360a8 - dispatch a three-argument method producing a string. */
#include "r8u_t33.h"

u32 r8u_t33_004360a8(struct R8uT33Dispatch *object, void *out, struct R8uT33DispatchArg *arg, u32 value4, void *value5)
{
  u32 temp_buf[4];
  u32 result_buf[4];
  u32 helper;
  u32 first;
  u8 *target;
  void *fn;

  (void)value4;
  helper = r8u_t33_h_0029e920(value5);
  first = r8u_t33_first(object, arg);
  target = r8u_t33_offset_target(first, object->f_20);
  fn = r8u_t33_second_fn(object, target, 0);
  ((void (*)(u32 *, u8 *, u32))fn)(temp_buf, target, helper);
  r8u_t33_h_00429c0c(result_buf, temp_buf);
  if (out != (void *)result_buf)
    r8u_t33_h_00257ad8(out, result_buf[0]);
  r8u_t33_h_002579ec(result_buf);
  return r8u_t33_h_002579ec(temp_buf);
}
