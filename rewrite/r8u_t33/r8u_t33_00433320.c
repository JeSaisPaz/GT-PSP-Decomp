/* GT PSP EBOOT 0x00433320 - dispatch a two-argument method producing a string. */
#include "r8u_t33.h"

void r8u_t33_00433320(struct R8uT33Dispatch *object, void *out, struct R8uT33DispatchArg *arg)
{
  u32 temp_buf[4];
  u32 result_buf[4];
  u32 clean_buf[4];
  u32 first;
  u32 ref;
  u8 *target;
  void *fn;

  first = r8u_t33_first(object, arg);
  target = r8u_t33_offset_target(first, object->f_20);
  fn = r8u_t33_second_fn(object, target, 0);
  ((void (*)(u32 *, u8 *))fn)(temp_buf, target);
  r8u_t33_h_003e5eec(result_buf, temp_buf);
  if (out != (void *)result_buf)
    r8u_t33_h_00257ad8(out, result_buf[0]);
  r8u_t33_h_002579ec(result_buf);
  ref = temp_buf[0];
  if (R8U_P(ref - 0xcu) != R8U_P(R8U_A(r8u_t33_arru32_00570fd0)))
  {
    if (r8u_t33_h_0035c804(R8U_P(ref - 4u), -1) < 1)
      r8u_t33_h_0038142c(R8U_P(ref - 0xcu), clean_buf);
  }
}
