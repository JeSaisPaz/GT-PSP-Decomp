/* GT PSP EBOOT 0x00271ed8 - leaf helper */
#include "r5_up44.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up44_00271ed8(GenObj_up44_arg0_7777d8 *source_object)
{
  void *data_ptr;
  s32 byte_position;
  void *frame_ptr;
  data_ptr = (void *) GT_LOAD_P(void, source_object->f_4_ptr);
  frame_ptr = GT_LOAD_P(void, source_object->f_0);
  if ((((s32) ((data_ptr) - (frame_ptr))) >> 2) == 1)
  {
    if (data_ptr == GT_LOAD_P(void, source_object->f_8))
    {
      callee_00421730(source_object, data_ptr, frame_ptr);
      return;
    }
    byte_position = 0;
    if (data_ptr != 0)
    {
      callee_0026572c(data_ptr, frame_ptr);
      byte_position = source_object->f_4;
    }
    source_object->f_4 = byte_position + 4;
  }
  return;
}
