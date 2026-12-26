/* GT PSP EBOOT 0x002651bc - leaf helper */
#include "r5_up21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

u32 r5_up21_002651bc(GenObj_up21_arg0_a31912 *source_object)
{
  GT_STORE_P(source_object->f_0 , gen_tbl_004c9ee0);
  return callee_0026ca48(source_object);
}
