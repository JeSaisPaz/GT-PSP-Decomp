/* GT PSP EBOOT 0x00355d6c - unlink and merge a node's neighboring index entries and update the tail index */
#include "gen_bulk2_33_retry.h"

void gen_33_retry_00355d6c(GenObj_33_retry_arg0_261725 *object, u32 node_index)
{
  u8 *base = (u8 *)object;
  u8 primary_index;
  u8 secondary_index;
  s16 size_delta;
  u16 node_size;
  s8 tail_index;
  u16 max_node_size;
  s32 node_offset;
  u32 primary_id;
  u32 secondary_id;
  u32 replacement_id;
  u32 saved_word;
  GenObj_33_retry_00355d6c_tmp *node;
  GenObj_33_retry_00355d6c_ptr *primary_node;
  GenObj_33_retry_00355d6c_ptr2 *secondary_node;
  GenObj_33_retry_00355d6c_ptr2 *updated_node;
  u8 *target_bytes;

  node_offset = (s32)(node_index * 0x10);
  node = (void *)(base + node_offset);
  primary_index = node->f_4;
  primary_id = (u32)primary_index;
  secondary_index = node->f_5;
  secondary_id = (u32)secondary_index;
  replacement_id = primary_id;
  if ((primary_id != 0xff) &&
      ((primary_node = (void *)(base + (primary_id * 0x10)), ((u8) primary_node->f_0) == '\x01')))
  {
    size_delta = node->f_6;
    primary_node->f_5 = (s8)secondary_index;
    primary_node->f_6 = (s16)(primary_node->f_6 + size_delta);
    if (secondary_id != 0xff)
    {
      target_bytes = base + (secondary_id * 0x10);
      target_bytes[4] = primary_index;
    }
    node_offset = (s32)(primary_id << 4);
    node->f_3 = object->f_206_u8;
    object->f_206 = (s8)node_index;
    replacement_id = (u32)((u8)primary_node->f_4);
    node_index = primary_id;
  }
  if ((secondary_id != 0xff) &&
      ((primary_node = (void *)(base + (secondary_id * 0x10)), ((u8) primary_node->f_0) == '\x01')))
  {
    secondary_node = (void *)(base + node_offset);
    size_delta = secondary_node->f_6;
    saved_word = secondary_node->f_8;
    primary_node->f_4 = (s8)replacement_id;
    primary_node->f_6 = (s16)(primary_node->f_6 + size_delta);
    primary_node->f_8 = saved_word;
    if (replacement_id != 0xff)
    {
      target_bytes = base + (replacement_id * 0x10);
      target_bytes[5] = secondary_index;
    }
    if (((u8) secondary_node->f_0) == '\x01')
    {
      gen_callee_4e3327_00355bc0(object, base + 0x200, node_index);
      tail_index = object->f_206;
    }
    else
    {
      tail_index = object->f_206;
    }
    secondary_node->f_3 = tail_index;
    object->f_206 = (s8)node_index;
    node_index = secondary_id;
    node_offset = (s32)(secondary_id * 0x10);
  }
  updated_node = (void *)(base + node_offset);
  if (((u8) updated_node->f_0) != '\x01')
  {
    gen_callee_a7623e_00355b7c(object, base + 0x200, 1, node_index);
  }
  node_size = (u16)updated_node->f_6;
  max_node_size = object->f_208;
  if (max_node_size < node_size)
  {
    max_node_size = node_size;
  }
  object->f_208 = max_node_size;
  return;
}
