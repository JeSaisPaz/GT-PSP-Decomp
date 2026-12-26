/* GT PSP EBOOT 0x002902e4 - leaf helper */
#include "r5_up75.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up75_002902e4(GenObj_up75_arg0_a31912 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004cfb28);
  gen_callee_98e60f_0028f704(object);
  gen_callee_3403e7_002579ec(((void *) object) + 0x20);
  gen_callee_3403e7_002579ec(((void *) object) + 0x1c);
  gen_callee_f09ad0_0026e308(object);
  return gen_callee_5f5d22_00257c54(object, 0x28, 4);
}
