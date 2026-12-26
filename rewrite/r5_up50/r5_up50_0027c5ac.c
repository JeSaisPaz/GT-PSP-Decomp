/* GT PSP EBOOT 0x0027c5ac - leaf helper */
#include "r5_up50.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up50_0027c5ac(GenObj_up50_arg0_a31912 *source_object, void *source, void *input)
{
  callee_00272acc(source_object);
  GT_STORE_P(source_object->f_0 , gen_tbl_004cba70);
  callee_00272abc(((void *) source_object) + 0x14, source);
  callee_00272abc(((void *) source_object) + 0x18, input);
  return;
}
