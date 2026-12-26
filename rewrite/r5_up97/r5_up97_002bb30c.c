/* GT PSP EBOOT 0x002bb30c - leaf helper */
#include "r5_up97.h"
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

void r5_up97_002bb30c(GenObj_up97_arg0_fa6540 *source_object, u32 source)
{
  GenObj_up97_002bb30c_ptr *node;
  u32 *data_ptr;
  s32 byte_position;
  data_ptr = ((void *) source_object) + 0x1c;
  byte_position = 0x10;
  GT_STORE_P(source_object->f_0 , gen_tbl_004d2390);
  source_object->f_8 = GenBitsF32((u32) 0x3f800000);
  source_object->f_4 = 0;
  node = (void *) data_ptr;
  do
  {
    byte_position = byte_position + (-1);
    node->f_0 = 0;
    node->f_4 = 0;
    node->f_8 = 0;
    node->f_c = 0;
    node = ((void *) node) + 0x10;
  }
  while (byte_position != 0);
  node = ((void *) source_object) + 0x11c;
  callee_00324dcc(node);
  callee_002bb694(((void *) source_object) + 0x144);
  source_object->f_154 = 0;
  callee_a875ed_003304e0(node);
  byte_position = 0;
  do
  {
    byte_position = byte_position + 1;
    *data_ptr = source;
    data_ptr = (u32 *) (((u8 *) data_ptr) + 16);
  }
  while (byte_position != 0x10);
  callee_bdf83c_0033057c(node);
  return;
}
