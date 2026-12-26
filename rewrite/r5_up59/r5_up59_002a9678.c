/* GT PSP EBOOT 0x002a9678 - leaf helper */
#include "r5_up59.h"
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

void r5_up59_002a9678(GenObj_up59_arg0_106bb1 *source)
{
  void *data_ptr;
  s32 byte_position;
  byte_position = 0x19;
  data_ptr = source;
  do
  {
    byte_position = byte_position + (-1);
    callee_002656e4(data_ptr);
    data_ptr = (void *) (((u8 *) data_ptr) + 4);
  }
  while (byte_position != (-1));
  GT_STORE_P(source->f_78 , &source->f_6c);
  source->f_7c = 0;
  source->f_6c = 0;
  source->f_70 = 0;
  GT_STORE_P(source->f_74 , &source->f_6c);
  source->f_80 = 0;
  callee_00324dcc(((void *) source) + 0x84);
  callee_002a8e40(source, 1);
  return;
}
