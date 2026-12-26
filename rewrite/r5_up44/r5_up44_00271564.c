/* GT PSP EBOOT 0x00271564 - leaf helper */
#include "r5_up44.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up44_00271564(GenObj_up44_arg0_a31912 *source_object)
{
  GT_STORE_P(source_object->f_0 , gen_tbl_004cfae8);
  callee_002579ec(((void *) source_object) + 0x18);
  callee_00265d68(((void *) source_object) + 0x14);
  callee_002942d4(source_object);
  return callee_5f5d22_00257c54(source_object, 0x1c, 4);
}
