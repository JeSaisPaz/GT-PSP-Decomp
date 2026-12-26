/* GT PSP EBOOT 0x00274d20 - leaf helper */
#include "r5_up46.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up46_00274d20(u8 *source_object, GenObj_up46_arg1_9eba0d *target_object)
{
  GenFrame_00274d20 frame;
  void *data_ptr;
  data_ptr = GT_LOAD_P(void, target_object->f_0);
  if (data_ptr == 0)
  {
    callee_00257b7c(gen_str_004ace38);
  }
  callee_00273444(frame.f_20, data_ptr);
  if (((void *) source_object) != frame.f_20)
  {
    callee_421647_00257ad8(source_object, frame.f_20[0]);
  }
  return callee_002579ec(frame.f_20);
}
