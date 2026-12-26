/* GT PSP EBOOT 0x0027a88c - leaf helper */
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

void r5_up50_0027a88c(GenObj_up50_arg0_da35d8 *source_object, void *source)
{
  s32 flags;
  callee_00272acc(source_object);
  GT_STORE_P(source_object->f_0 , gen_tbl_004b2da8);
  flags = gen_data_004fb05c + 1;
  source_object->f_14 = gen_data_004fb05c;
  gen_data_004fb05c = flags;
  callee_0026572c(((void *) source_object) + 0x18, source);
  source_object->f_1c = 0;
  GT_STORE_P(source_object->f_30 , &source_object->f_24);
  source_object->f_34 = 0;
  source_object->f_24 = 0;
  source_object->f_28 = 0;
  GT_STORE_P(source_object->f_2c , &source_object->f_24);
  return;
}
