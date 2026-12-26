/* GT PSP EBOOT 0x002709c4 - leaf helper */
#include "r5_up43.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up43_002709c4(GenObj_up43_arg0_a31912 *object, u32 value2, void *value3)
{
  (void) value2;
  gen_callee_bad726_0027c214(object, gt_ptr_from_u32(value2));
  GT_STORE_P(object->f_0 , gen_tbl_004cfa58);
  return gen_callee_67b67c_0028c480(((void *) object) + 0x14, value3);
}
