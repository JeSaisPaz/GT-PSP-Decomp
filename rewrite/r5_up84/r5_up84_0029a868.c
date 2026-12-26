/* GT PSP EBOOT 0x0029a868 - leaf helper */
#include "r5_up84.h"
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

void r5_up84_0029a868(GenObj_up84_arg0_a31912 *source_object)
{
  GT_STORE_P(source_object->f_0 , gen_tbl_004d0918);
  callee_00360654(gt_u32_from_ptr(source_object));
  return;
}
