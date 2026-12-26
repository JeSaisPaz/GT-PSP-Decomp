/* GT PSP EBOOT 0x00271c80 - leaf helper */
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

void *r5_up44_00271c80(GenObj_up44_arg0_20387f *source_object, GenObj_up44_arg1_31e67e *target_object)
{
  GenFrame_00271c80 frame;
  u32 byte_position;
  s32 slot;
  s32 outcome;
  s32 stride;
  s32 computed;
  s32 inner_position;
  s32 call_outcome;
  stride = target_object->f_4;
  slot = target_object->f_0;
  source_object->f_4 = 0;
  byte_position = (stride - slot) & 0xfffffffc;
  source_object->f_0 = 0;
  source_object->f_8 = 0;
  inner_position = callee_5637a3_00257c20(byte_position, 4);
  source_object->f_0 = inner_position;
  source_object->f_4 = inner_position;
  outcome = target_object->f_4;
  computed = target_object->f_0;
  source_object->f_8 = inner_position + byte_position;
  call_outcome = callee_004210a0(computed, outcome, inner_position, frame.f_20);
  source_object->f_4 = call_outcome;
  return gt_ptr_from_u32(call_outcome);
}
