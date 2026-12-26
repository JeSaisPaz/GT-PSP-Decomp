/* GT PSP EBOOT 0x002b70b8 - leaf helper */
#include "r5_up94.h"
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

void r5_up94_002b70b8(GenObj_up94_arg0_7ac64d *source_object)
{
  callee_002b8d64(source_object);
  GT_STORE_P(source_object->f_0 , gen_tbl_004d20c8);
  GT_STORE_P(source_object->f_10_ptr1 , source_object);
  GT_STORE_P(source_object->f_c , GT_LOAD_P(void, gen_ptr_00573184));
  GT_STORE_P(gen_ptr_00573184 , &source_object->f_c);
  return;
}
