/* GT PSP EBOOT 0x0028cf2c - leaf helper */
#include "r5_up38.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up38_0028cf2c(GenObj_up38_arg0_634598 *source_object, u32 source)
{
  GenFrame_0028cf2c frame;
  void *data_ptr;
  GenObj_up38_0028cf2c_tmp2 *node;
  callee_00272acc(source_object);
  GT_STORE_P(source_object->f_0 , gen_tbl_004b2c98);
  source_object->f_14 = 0;
  source_object->f_20 = 0;
  source_object->f_1c = 0;
  source_object->f_2c = 0;
  source_object->f_28 = 0;
  source_object->f_18 = 0;
  source_object->f_24 = 0;
  data_ptr = callee_583cf8_00257c20(0x3c, 4);
  callee_002b10fc(data_ptr);
  GT_STORE_P(frame.f_30[0] , data_ptr);
  callee_00257ab8(&source_object->f_30, frame.f_30);
  node = GT_LOAD_P(GenObj_up38_0028cf2c_tmp2, source_object->f_30);
  if (node == 0)
  {
    callee_00257b7c(gen_str_004ade08);
  }
  node->f_34 = source;
  return;
}
