/* GT PSP EBOOT 0x00295ab4 - leaf helper */
#include "r5_up81.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void *r5_up81_00295ab4(GenObj_up81_arg0_b9d104 *source_object, GenObj_up81_arg1_e0f24d *source)
{
  GenFrame_00295ab4 frame;
  u32 byte_position;
  s32 slot;
  u32 outcome;
  u32 computed;
  s32 stride;
  s32 inner_position;
  u32 call_outcome;
  callee_002742d8(source_object, source);
  GT_STORE_P(source_object->f_0 , gen_tbl_004b3108);
  stride = source->f_18;
  slot = source->f_14;
  source_object->f_18 = 0;
  byte_position = (stride - slot) & 0xfffffffc;
  source_object->f_14 = 0;
  source_object->f_1c = 0;
  inner_position = callee_00257c20(byte_position, 4);
  source_object->f_14 = inner_position;
  source_object->f_18 = inner_position;
  outcome = source->f_14_u32;
  computed = source->f_18_u32;
  source_object->f_1c = inner_position + byte_position;
  call_outcome = callee_00429c4c(outcome, computed, inner_position, frame.f_30);
  source_object->f_18 = call_outcome;
  source_object->f_20 = 0;
  return gt_ptr_from_u32(call_outcome);
}
