/* GT PSP EBOOT 0x0028cc48 - leaf helper */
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

u32 r5_up38_0028cc48(GenObj_up38_arg0_157679 *source_object, GenObj_up38_arg1_c6a702 *source)
{
  GenFrame_0028cc48 frame;
  u32 byte_position;
  s32 slot;
  u32 outcome;
  u32 computed;
  s32 stride;
  s32 inner_position;
  s32 outer_position;
  s32 field_position;
  s32 row_position;
  u32 shift_position;
  u32 call_outcome;
  u32 lookup_outcome;
  u32 final_outcome;
  u32 saved_outcome;
  callee_002742d8(source_object, source);
  GT_STORE_P(source_object->f_0 , gen_tbl_004b2c98);
  source_object->f_14 = 0;
  stride = source->f_1c;
  slot = source->f_18;
  source_object->f_1c = 0;
  byte_position = (stride - slot) & 0xfffffffc;
  source_object->f_18 = 0;
  source_object->f_20 = 0;
  outer_position = callee_5637a3_00257c20(byte_position, 4);
  source_object->f_18 = outer_position;
  source_object->f_1c = outer_position;
  computed = source->f_1c_u32;
  outcome = source->f_18_u32;
  source_object->f_20 = outer_position + byte_position;
  lookup_outcome = callee_00426ed8(outcome, computed, outer_position, frame.f_2f);
  source_object->f_1c = lookup_outcome;
  inner_position = source->f_28;
  field_position = source->f_24;
  source_object->f_28 = 0;
  shift_position = (inner_position - field_position) & 0xfffffffc;
  source_object->f_24 = 0;
  source_object->f_2c = 0;
  row_position = callee_5637a3_00257c20(shift_position, 4);
  source_object->f_24 = row_position;
  source_object->f_28 = row_position;
  call_outcome = source->f_28_u32;
  final_outcome = source->f_24_u32;
  source_object->f_2c = row_position + shift_position;
  saved_outcome = callee_00426ed8(final_outcome, call_outcome, row_position, &frame.f_30);
  source_object->f_28 = saved_outcome;
  return callee_002b1004(((void *) source_object) + 0x30, ((void *) source) + 0x30);
}
