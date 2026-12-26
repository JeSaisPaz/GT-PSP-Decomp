/* GT PSP EBOOT 0x002aa5f0 - leaf helper */
#include "r5_up60.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r5_up60_002aa5f0(GenObj_up60_arg0_616c33 *value, void *object2)
{
  void *handle;
  void *handle2;
  handle2 = gen_callee_4b9a80_00427010(((void *) value) + 0x24, object2);
  if ((((void *) value) + 0x28) != handle2)
  {
    handle = gen_callee_5c6f0a_0035b444(handle2, ((void *) value) + 0x28);
    gen_callee_5725f3_002579ec((void *) (((u8 *) handle) + 0x14));
    gen_callee_18c4d0_00265d68((void *) (((u8 *) handle) + 0x10));
    gen_callee_5f5d22_00257c54(handle, 0x18, 4);
    value->f_38 = value->f_38 + (-1);
  }
  return;
}
