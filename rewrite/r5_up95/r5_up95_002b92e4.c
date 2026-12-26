/* GT PSP EBOOT 0x002b92e4 - leaf helper */
#include "r5_up95.h"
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

u32 r5_up95_002b92e4(GenObj_up95_arg0_5ce0c7 *source_object)
{
  GenObj_up95_002b92e4_ptr *node;
  s32 byte_position;
  GT_STORE_P(source_object->f_0 , gen_tbl_004d2308);
  source_object->f_10 = 0xffffffff;
  source_object->f_18 = 1;
  source_object->f_4 = 0;
  source_object->f_8 = 0;
  source_object->f_c = 0;
  source_object->f_14 = 0;
  source_object->f_15 = 0;
  source_object->f_1c = 0;
  callee_0043847c(((void *) source_object) + 0x20);
  byte_position = 4;
  node = ((void *) source_object) + 0x64;
  do
  {
    byte_position = byte_position + (-1);
    node->f_0 = 0;
    node->f_4 = 0;
    node = ((void *) node) + 8;
  }
  while (byte_position != 0);
  callee_003304e0(((void *) source_object) + 0x3c);
  callee_00320d20(((void *) source_object) + 0x20, ((void *) source_object) + 0x64, 8, 4);
  return callee_0033057c((GenObj_up95_arg0_5ce0c7 *) (((u8 *) source_object) + 60));
}
