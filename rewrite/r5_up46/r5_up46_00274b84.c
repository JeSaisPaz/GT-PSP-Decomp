/* GT PSP EBOOT 0x00274b84 - leaf helper */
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

u32 r5_up46_00274b84(u8 *source_object, GenObj_up46_arg1_e7fb32 *target_object)
{
  GenFrame_00274b84 frame;
  GenObj_up46_00274b84_tmp *node;
  node = GT_LOAD_P(GenObj_up46_00274b84_tmp, target_object->f_0);
  if (node == 0)
  {
    callee_00257b7c(gen_str_004ace38);
  }
  callee_00281b1c(frame.f_20, node->f_8);
  if (((void *) source_object) != frame.f_20)
  {
    callee_421647_00257ad8(source_object, frame.f_20[0]);
  }
  return callee_002579ec(frame.f_20);
}
