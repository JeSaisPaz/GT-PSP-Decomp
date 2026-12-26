/* GT PSP EBOOT 0x00267748 - leaf helper */
#include "r5_up23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r5_up23_00267748(GenObj_up23_arg0_7cb3c3 *source_object, void *source)
{
  callee_0026d9f0(source_object);
  GT_STORE_P(source_object->f_0 , gen_tbl_004ce338);
  callee_00384f44(((void *) source_object) + 0x1c, source);
  source_object->f_14 = 0;
  source_object->f_20 = 0;
  return;
}
