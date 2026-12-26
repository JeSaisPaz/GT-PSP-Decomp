/* GT PSP EBOOT 0x002bfddc - leaf helper */
#include "r5_up118.h"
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

u32 fn_str_hbinaryreader_002bfddc(GenObj_r5_2b_2c_tail_arg0_2dcd50 *source, void *input)
{
  GenFrame_002bfddc frame;
  s32 *data_ptr;
  s32 byte_position;
  u32 flags;
  u8 bits;
  u32 masked_bits;
  s32 shifted_bits;
  u32 combined_bits;
  s32 field_bits;
  GenObj_r5_2b_2c_tail_002bfddc_ptr2 *node;
  GenObj_r5_2b_2c_tail_002bfddc_ptr3 *next_node;
  GenObj_r5_2b_2c_tail_002bfddc_ptr4 *list_node;
  GenObj_r5_2b_2c_tail_002bfddc_ptr5 *map_node;
  GenObj_r5_2b_2c_tail_002bfddc_ptr6 *current_node;
  GenObj_r5_2b_2c_tail_002bfddc_ptr7 *first_node;
  callee_003304e0(((void *) source) + 0x18c);
  callee_00378830(((void *) source) + 0x1b6, input, 0x80);
  source->f_235 = 0;
  callee_00378830(((void *) source) + 0x236, input, 0x80);
  byte_position = callee_0fe562_00331f60(input);
  if (((byte_position - 1U) < 0x7e) && ((*((s8 *) ((u8 *) (((u8 *) (((void *) source) + ((s32) (byte_position - 1U)))) + 0x236)))) != '/'))
  {
    callee_003779ac(((void *) source) + 0x236, gen_arru8_004b0704);
  }
  source->f_1b5 = 1;
  source->f_2b5 = 0;
  byte_position = callee_00329e00();
  if (byte_position == 0)
  {
    callee_0030ac60(frame.f_60, ((void *) source) + 0x1b6);
    node = (void *) frame.f_120;
    first_node = (void *) frame.f_60;
    do
    {
      current_node = (void *) first_node;
      flags = current_node->f_4;
      masked_bits = current_node->f_8;
      combined_bits = current_node->f_c;
      node->f_0 = current_node->f_0;
      first_node = (GenObj_r5_2b_2c_tail_002bfddc_ptr7 *) (((u8 *) current_node) + 16);
      next_node = (GenObj_r5_2b_2c_tail_002bfddc_ptr3 *) (((u8 *) node) + 16);
      node->f_4 = flags;
      node->f_8 = masked_bits;
      node->f_c = combined_bits;
      node = (void *) next_node;
    }
    while (((void *) first_node) != ((u32 *) (((u8 *) frame.f_60) + 48)));
    flags = current_node->f_18;
  }
  else
  {
    callee_00308e58(frame.f_a0);
    frame.f_a0[0] = 5;
    node = (void *) frame.f_120;
    first_node = (void *) frame.f_a0;
    do
    {
      current_node = (void *) first_node;
      flags = current_node->f_4;
      masked_bits = current_node->f_8;
      combined_bits = current_node->f_c;
      node->f_0 = current_node->f_0;
      first_node = (GenObj_r5_2b_2c_tail_002bfddc_ptr7 *) (((u8 *) current_node) + 16);
      next_node = (GenObj_r5_2b_2c_tail_002bfddc_ptr3 *) (((u8 *) node) + 16);
      node->f_4 = flags;
      node->f_8 = masked_bits;
      node->f_c = combined_bits;
      node = (void *) next_node;
    }
    while (((void *) first_node) != ((u32 *) (((u8 *) frame.f_a0) + 48)));
    flags = current_node->f_18;
  }
  masked_bits = first_node->f_0;
  combined_bits = first_node->f_4;
  next_node->f_8 = flags;
  next_node->f_0 = masked_bits;
  next_node->f_4 = combined_bits;
  node = (void *) frame.f_120;
  data_ptr = frame.f_e0;
  do
  {
    map_node = (void *) data_ptr;
    list_node = (void *) node;
    byte_position = list_node->f_4;
    shifted_bits = list_node->f_8;
    field_bits = list_node->f_c;
    map_node->f_0 = list_node->f_0;
    node = (GenObj_r5_2b_2c_tail_002bfddc_ptr2 *) (((u8 *) list_node) + 16);
    map_node->f_4 = byte_position;
    map_node->f_8 = shifted_bits;
    map_node->f_c = field_bits;
    data_ptr = (void *) ((GenObj_r5_2b_2c_tail_002bfddc_ptr5 *) (((u8 *) map_node) + 16));
  }
  while (((void *) node) != ((s32 *) (((u8 *) frame.f_120) + 48)));
  byte_position = node->f_0;
  shifted_bits = list_node->f_14;
  map_node->f_18 = list_node->f_18;
  map_node->f_10 = byte_position;
  map_node->f_14 = shifted_bits;
  if ((frame.f_e0[0] != 0) || ((bits = 1, frame.f_e0[1] != 3)))
  {
    bits = 0;
  }
  source->f_1b4 = bits;
  bits = source->f_1b4;
  callee_0033057c((GenObj_r5_2b_2c_tail_arg0_2dcd50 *) (((u8 *) source) + 0x18c));
  return (u8) (bits);
}
