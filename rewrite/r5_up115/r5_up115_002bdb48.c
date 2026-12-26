/* GT PSP EBOOT 0x002bdb48 - leaf helper */
#include "r5_up115.h"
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

void r5_up115_002bdb48(GenObj_up115_arg0_5c324b *source, u32 input)
{
  GenFrame_002bdb48 frame;
  u32 byte_position;
  void *scan_ptr;
  u32 *data_ptr;
  GenObj_up115_002bdb48_tmp3 *next_node;
  GenObj_up115_002bdb48_node *node;
  u32 *frame_ptr;
  u32 status;
  u32 loop_index;
  u32 entry_off;
  u32 node_index;
  byte_position = (source->f_3c & 0xfffeffffu) | ((input & 1u) << 0x10);
  source->f_3c = byte_position;
  if ((s32) (byte_position << 0xf) < 0)
  {
    next_node = (GenObj_up115_002bdb48_tmp3 *) ((u8 *) GT_LOAD_P(void, source->f_30_ptr) + GT_LOAD_P(u32, source->f_34)[0]);
    callee_e99c0a_002bd934(source, &frame.f_3c, next_node);
    GT_STORE_P(source->f_38_ptr4 , (u8 *) source + 4);
    callee_002be204((u8 *) source + 4, source->f_30);
    callee_f6134e_002be20c(GT_LOAD_P(u8, source->f_38_ptr1), GT_LOAD_P(GenObj_up115_002bdb48_node, frame.f_3c));
    callee_9e9b29_002be214(GT_LOAD_P(u8, source->f_38_ptr1), GT_LOAD_P(GenObj_up115_002bdb48_node, frame.f_38));
    callee_dc0bb1_002be2f4(GT_LOAD_P(u8, source->f_38_ptr1), next_node);
    source->f_3c_u16 = 1;
  }
  else
  {
    next_node = (GenObj_up115_002bdb48_tmp3 *) GT_LOAD_P(void, source->f_30_ptr);
    GT_STORE_P(frame.f_3c , 0);
    GT_STORE_P(frame.f_38 , 0);
    GT_STORE_P(frame.f_34 , 0);
    if (next_node->f_10_u16 != 0)
    {
      loop_index = 0;
      do
      {
        next_node = (GenObj_up115_002bdb48_tmp3 *) ((u8 *) GT_LOAD_P(void, source->f_30_ptr) + GT_LOAD_P(u32, source->f_34)[loop_index]);
        callee_8a46b7_002bd934(source, &frame.f_30, next_node);
        node = GT_LOAD_P(GenObj_up115_002bdb48_node, frame.f_3c);
        if (GT_LOAD_P(GenObj_up115_002bdb48_node, frame.f_3c) != GT_LOAD_P(GenObj_up115_002bdb48_node, frame.f_38))
        {
          do
          {
            scan_ptr = gen_callee_2f87ef_fix6ac9d1_003778c4(GT_LOAD_P(u8, node->f_0_ptr), GT_LOAD_P(u8, frame.f_30_ptr));
            if ((scan_ptr == 0) && ((scan_ptr = gen_callee_2f87ef_fix6ac9d1_003778c4(GT_LOAD_P(u8, node->f_4_ptr), GT_LOAD_P(u8, frame.f_2c_ptr)), scan_ptr == 0)))
              goto label_1;
            node = node + 1;
          }
          while (node != GT_LOAD_P(GenObj_up115_002bdb48_node, frame.f_38));
        }
        GT_STORE_P(frame.f_28 , next_node);
        if (GT_LOAD_P(GenObj_up115_002bdb48_node, frame.f_38) == GT_LOAD_P(GenObj_up115_002bdb48_node, frame.f_34))
        {
          callee_00438898(&frame.f_3c, GT_LOAD_P(GenObj_up115_002bdb48_node, frame.f_38), &frame.f_30);
        }
        else
        {
          if (GT_LOAD_P(GenObj_up115_002bdb48_node, frame.f_38) != 0)
          {
            GT_LOAD_P(GenObj_up115_002bdb48_node, frame.f_38)->f_4 = frame.f_2c;
            GT_LOAD_P(GenObj_up115_002bdb48_node, frame.f_38)->f_0 = frame.f_30;
            GT_STORE_P(GT_LOAD_P(GenObj_up115_002bdb48_node, frame.f_38)->f_8_ptr , (void *) next_node);
          }
          GT_STORE_P(frame.f_38 , GT_LOAD_P(GenObj_up115_002bdb48_node, frame.f_38) + 1);
        }
        label_1:
        next_node = (GenObj_up115_002bdb48_tmp3 *) GT_LOAD_P(void, source->f_30_ptr);
        loop_index = loop_index + 1;
        if ((s32) next_node->f_10_u16 <= (s32) loop_index)
          break;
      }
      while (1);
    }
    byte_position = (u32) ((((s32) ((u8 *) GT_LOAD_P(GenObj_up115_002bdb48_node, frame.f_38) - (u8 *) GT_LOAD_P(GenObj_up115_002bdb48_node, frame.f_3c))) >> 2) * 0xaaab);
    status = byte_position & 0xffffu;
    source->f_3c_u16 = (u16) byte_position;
    if (status != 0)
    {
      data_ptr = (u32 *) callee_0036061c(status * 0x2c + 4);
      *data_ptr = status;
      if (status != 0)
      {
        byte_position = 0;
        frame_ptr = data_ptr + 1;
        do
        {
          byte_position = byte_position + 1;
          callee_4632bb_002be63c(frame_ptr);
          frame_ptr = frame_ptr + 11;
        }
        while (status != byte_position);
      }
      GT_STORE_P(source->f_38 , data_ptr + 1);
      if (source->f_3c_u16 != 0)
      {
        byte_position = 0;
        entry_off = 0;
        node_index = 0;
        do
        {
          byte_position = byte_position + 1;
          gen_callee_b37cd7_fix7f4de9_002be204((u8 *) GT_LOAD_P(u8, source->f_38_ptr1) + entry_off, source->f_30);
          node = GT_LOAD_P(GenObj_up115_002bdb48_node, frame.f_3c) + node_index;
          gen_callee_3f623b_fix0654fc_002be20c((u8 *) GT_LOAD_P(u8, source->f_38_ptr1) + entry_off, node->f_0);
          gen_callee_a71b24_fix902ff1_002be214((u8 *) GT_LOAD_P(u8, source->f_38_ptr1) + entry_off, node->f_4);
          gen_callee_2649ac_fix1ca47d_002be2f4((u8 *) GT_LOAD_P(u8, source->f_38_ptr1) + entry_off, node->f_8);
          node_index = node_index + 1;
          entry_off = entry_off + 0x2c;
        }
        while (byte_position < (u32) source->f_3c_u16);
      }
    }
    callee_00438840(GT_LOAD_P(GenObj_up115_002bdb48_node, frame.f_3c), GT_LOAD_P(GenObj_up115_002bdb48_node, frame.f_38), frame.f_40);
    if (GT_LOAD_P(GenObj_up115_002bdb48_node, frame.f_3c) != 0)
    {
      callee_00331254(GT_LOAD_P(GenObj_up115_002bdb48_node, frame.f_3c));
    }
  }
  return;
}
