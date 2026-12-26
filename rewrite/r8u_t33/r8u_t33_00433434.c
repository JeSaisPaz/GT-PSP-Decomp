/* GT PSP EBOOT 0x00433434 - dispatch a method through the 0x24/0x28 selector pair. */
#include "r8u_t33.h"

void r8u_t33_00433434(struct R8uT33Dispatch *object, struct R8uT33DispatchArg *arg, void *value3)
{
  u32 temp_buf[4];
  u32 clean_buf[4];
  u32 first;
  u32 selector;
  u32 residual;
  u32 ref;
  u8 *target;
  void *fn;

  first = r8u_t33_first(object, arg);
  selector = object->f_28;
  target = r8u_t33_offset_target(first, selector);
  fn = r8u_t33_resolve_slot(object->f_24, selector, target, &residual);
  (void)residual;
  r8u_t33_h_003e5070(temp_buf, value3);
  ((void (*)(u8 *, u32 *))fn)(target, temp_buf);
  ref = temp_buf[0];
  if (R8U_P(ref - 0xcu) != R8U_P(R8U_A(r8u_t33_arru32_00570fd0)))
  {
    if (r8u_t33_h_0035c804(R8U_P(ref - 4u), -1) < 1)
      r8u_t33_h_0038142c(R8U_P(ref - 0xcu), clean_buf);
  }
}
