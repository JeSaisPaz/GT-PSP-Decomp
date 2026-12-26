/* GT PSP EBOOT 0x002b459c - leaf helper */
#include "r5_up91.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void r5_up91_002b459c(GenObj_up91_arg0_a4309c *object, u32 value2)
{
  GenFrame_002b459c frame;
  u8 *cursor;
  gen_callee_250a61_0038fcd8(object, value2, frame.f_20);
  cursor = (void *) GT_LOAD_P(void, object->f_0_ptr);
  object->f_8 = 0;
  if ((-1) < (*((s32 *) (cursor + (-4)))))
  {
    gen_callee_76614e_003abf30(object);
    cursor = (void *) GT_LOAD_P(void, object->f_0_ptr);
  }
  GT_STORE_P(object->f_4 , cursor);
  gen_callee_e80398_002b436c(object);
  return;
}
