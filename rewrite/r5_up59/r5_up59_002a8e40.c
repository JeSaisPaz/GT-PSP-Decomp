/* GT PSP EBOOT 0x002a8e40 - leaf helper */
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

void r5_up59_002a8e40(GenObj_up59_arg0_dcdc30 *source, u32 input_word)
{
  u8 input = (u8) input_word;
  GenFrame_002a8e40 frame;
  GenObj_up59_002a8e40_ptr *node;
  s32 cmp_res;
  GenObj_up59_002a8e40_ptr2 *next_node;
  s32 cmp_diff;
  GenObj_up59_002a8e40_tmp3 *list_node;
  u8 *object_ptr;
  void *dest_ptr;
  u32 *source_ptr;
  u32 *buffer_ptr;
  u32 byte_position;
  GenObj_up59_002a8e40_tmp6 *map_node;
  u32 slot;
  s32 slot_idx;
  GenObj_up59_002a8e40_ptr6 *current_node;
  if (input == '\0')
  {
    current_node = (void *) gen_arrs32_004db80c;
    object_ptr = GT_LOAD_P(void, gen_ptr_004db810);
    while (object_ptr != 0)
    {
      slot_idx = current_node->f_0_s32;
      callee_328257_00265798(frame.f_a0, 0);
      callee_894777_0026623c(((u8 *) source) + (slot_idx * 4), frame.f_a0);
      callee_00f46b_00265d68(frame.f_a0);
      node = (void *) (&current_node->f_10);
      current_node = ((void *) current_node) + 0xc;
      object_ptr = GT_LOAD_P(void, node->f_0);
    }

    callee_00265d3c(GT_LOAD_P(GenObj_up59_002a8e40_ptr2, source->f_80));
    return;
  }
  GT_STORE_P(frame.f_40 , ((void *) source) + 0x6c);
  if (GT_LOAD_P(void, gen_ptr_004db810) != 0)
  {
    current_node = (void *) gen_arrs32_004db80c;
    map_node = ((void *) source) + 0x68;
    object_ptr = GT_LOAD_P(void, gen_ptr_004db810);
    do
    {
      callee_fedb89_00381eb8(&frame.f_88, object_ptr, &frame.f_a1);
      next_node = callee_00265520(0xc);
      slot_idx = current_node->f_0_s32;
      next_node->f_0 = 0;
      callee_5c9747_00384f44(((void *) next_node) + 4, &frame.f_88);
      next_node->f_8_u32 = (u32) slot_idx;
      buffer_ptr = (void *) (((GenObj_up59_002a8e40_tmp3 *) ((void *) GT_LOAD_P(GenObj_up59_002a8e40_tmp3, frame.f_88) + (-0xc))));
      if (buffer_ptr == gen_arru32_00570fd0)
      {
        slot_idx = current_node->f_0_s32;
      }
      else
      {
        if (callee_fd4175_0035c804(((GenObj_up59_002a8e40_tmp3 *) ((void *) GT_LOAD_P(GenObj_up59_002a8e40_tmp3, frame.f_88) + (-4))), -1) < 1)
        {
          callee_0038142c(buffer_ptr, &frame.f_a6);
        }
        slot_idx = current_node->f_0_s32;
      }
      callee_c62ee1_00265798(frame.f_8c, next_node);
      callee_894777_0026623c(((u8 *) source) + (slot_idx * 4), frame.f_8c);
      callee_00f46b_00265d68(frame.f_8c);
      callee_264689_00381eb8(&frame.f_90, current_node->f_4, &frame.f_a2);
      callee_5c9747_00384f44(&frame.f_74, &frame.f_90);
      frame.f_70 = callee_e51320_00325e88(0, GT_LOAD_P(GenObj_up59_002a8e40_tmp3, frame.f_90), *((u32 *) (((GenObj_up59_002a8e40_tmp3 *) ((void *) GT_LOAD_P(GenObj_up59_002a8e40_tmp3, frame.f_90) + (-0xc))))));
      buffer_ptr = (void *) (((GenObj_up59_002a8e40_tmp3 *) ((void *) GT_LOAD_P(GenObj_up59_002a8e40_tmp3, frame.f_90) + (-0xc))));
      if ((buffer_ptr != gen_arru32_00570fd0) && (callee_fd4175_0035c804(((GenObj_up59_002a8e40_tmp3 *) ((void *) GT_LOAD_P(GenObj_up59_002a8e40_tmp3, frame.f_90) + (-4))), -1) < 1))
      {
        callee_0038142c(buffer_ptr, &frame.f_a7);
      }
      list_node = callee_00430770(map_node, &frame.f_74);
      if ((list_node == GT_LOAD_P(void, frame.f_40)) || (frame.f_70 < list_node->f_14))
      {
        label_1:
        callee_438e7c_00384f44(&frame.f_54, &frame.f_74);

        frame.f_50 = frame.f_70;
        frame.f_4c = 0;
        list_node = callee_00430c58(map_node, list_node, &frame.f_54);
        buffer_ptr = (void *) (((GenObj_up59_002a8e40_tmp3 *) ((void *) GT_LOAD_P(GenObj_up59_002a8e40_tmp3, frame.f_54) + (-0xc))));
        if (buffer_ptr != gen_arru32_00570fd0)
        {
          if (callee_fd4175_0035c804(((GenObj_up59_002a8e40_tmp3 *) ((void *) GT_LOAD_P(GenObj_up59_002a8e40_tmp3, frame.f_54) + (-4))), -1) < 1)
          {
            callee_0038142c(buffer_ptr, &frame.f_a8);
          }
        }
        GT_STORE_P(list_node->f_18_ptr1 , next_node);
      }
      else
        if (list_node->f_14 < frame.f_70)
      {
        GT_STORE_P(list_node->f_18_ptr1 , next_node);
      }
      else
      {
        byte_position = *((u32 *) (((GenObj_up59_002a8e40_tmp3 *) ((void *) GT_LOAD_P(GenObj_up59_002a8e40_tmp3, frame.f_74) + (-0xc)))));
        frame.f_84 = byte_position;
        slot = *((u32 *) (void *) (((u8 *) GT_LOAD_P(u8, list_node->f_10)) + (-0xc)));
        source_ptr = &frame.f_80;
        if (byte_position <= slot)
        {
          source_ptr = &frame.f_84;
        }
        frame.f_80 = slot;
        cmp_res = callee_s_00332170(GT_LOAD_P(GenObj_up59_002a8e40_tmp3, frame.f_74), GT_LOAD_P(u8, list_node->f_10), *source_ptr);
        cmp_diff = (s32) (byte_position - slot);
        if (cmp_res != 0)
        {
          cmp_diff = cmp_res;
        }
        if (cmp_diff < 0)
          goto label_1;
        GT_STORE_P(list_node->f_18_ptr1 , next_node);
      }
      buffer_ptr = (void *) (((GenObj_up59_002a8e40_tmp3 *) ((void *) GT_LOAD_P(GenObj_up59_002a8e40_tmp3, frame.f_74) + (-0xc))));
      if (buffer_ptr != gen_arru32_00570fd0)
      {
        if (callee_fd4175_0035c804(((GenObj_up59_002a8e40_tmp3 *) ((void *) GT_LOAD_P(GenObj_up59_002a8e40_tmp3, frame.f_74) + (-4))), -1) < 1)
        {
          callee_0038142c(buffer_ptr, &frame.f_a9);
        }
      }
      list_node = GT_LOAD_P(GenObj_up59_002a8e40_tmp3, current_node->f_8);
      callee_fedb89_00381eb8(&frame.f_94, list_node, &frame.f_a3);
      callee_5c9747_00384f44(&frame.f_74, &frame.f_94);
      frame.f_70 = callee_e51320_00325e88(0, GT_LOAD_P(GenObj_up59_002a8e40_tmp3, frame.f_94), *((u32 *) (((GenObj_up59_002a8e40_tmp3 *) ((void *) GT_LOAD_P(GenObj_up59_002a8e40_tmp3, frame.f_94) + (-0xc))))));
      buffer_ptr = (void *) (((GenObj_up59_002a8e40_tmp3 *) ((void *) GT_LOAD_P(GenObj_up59_002a8e40_tmp3, frame.f_94) + (-0xc))));
      if ((buffer_ptr != gen_arru32_00570fd0) && (callee_fd4175_0035c804(((GenObj_up59_002a8e40_tmp3 *) ((void *) GT_LOAD_P(GenObj_up59_002a8e40_tmp3, frame.f_94) + (-4))), -1) < 1))
      {
        callee_0038142c(buffer_ptr, &frame.f_aa);
      }
      list_node = callee_00430770(map_node, &frame.f_74);
      if ((list_node == GT_LOAD_P(void, frame.f_40)) || (frame.f_70 < list_node->f_14))
      {
        label_2:
        callee_438e7c_00384f44(&frame.f_60, &frame.f_74);

        frame.f_5c = frame.f_70;
        frame.f_58 = 0;
        list_node = callee_00430c58(map_node, list_node, &frame.f_60);
        buffer_ptr = (void *) (((GenObj_up59_002a8e40_tmp3 *) ((void *) GT_LOAD_P(GenObj_up59_002a8e40_tmp3, frame.f_60) + (-0xc))));
        if (buffer_ptr != gen_arru32_00570fd0)
        {
          if (callee_fd4175_0035c804(((GenObj_up59_002a8e40_tmp3 *) ((void *) GT_LOAD_P(GenObj_up59_002a8e40_tmp3, frame.f_60) + (-4))), -1) < 1)
          {
            callee_0038142c(buffer_ptr, &frame.f_ab);
          }
        }
        GT_STORE_P(list_node->f_18_ptr1 , next_node);
      }
      else
        if (list_node->f_14 < frame.f_70)
      {
        GT_STORE_P(list_node->f_18_ptr1 , next_node);
      }
      else
      {
        byte_position = *((u32 *) (((GenObj_up59_002a8e40_tmp3 *) ((void *) GT_LOAD_P(GenObj_up59_002a8e40_tmp3, frame.f_74) + (-0xc)))));
        frame.f_80 = byte_position;
        slot = *((u32 *) (void *) (((u8 *) GT_LOAD_P(u8, list_node->f_10)) + (-0xc)));
        source_ptr = &frame.f_84;
        if (byte_position <= slot)
        {
          source_ptr = &frame.f_80;
        }
        frame.f_84 = slot;
        cmp_res = callee_s_00332170(GT_LOAD_P(GenObj_up59_002a8e40_tmp3, frame.f_74), GT_LOAD_P(u8, list_node->f_10), *source_ptr);
        cmp_diff = (s32) (byte_position - slot);
        if (cmp_res != 0)
        {
          cmp_diff = cmp_res;
        }
        if (cmp_diff < 0)
          goto label_2;
        GT_STORE_P(list_node->f_18_ptr1 , next_node);
      }
      next_node = (void *) (((GenObj_up59_002a8e40_tmp3 *) ((void *) GT_LOAD_P(GenObj_up59_002a8e40_tmp3, frame.f_74) + (-0xc))));
      if (((void *) next_node) != gen_arru32_00570fd0)
      {
        if (callee_fd4175_0035c804(((GenObj_up59_002a8e40_tmp3 *) ((void *) GT_LOAD_P(GenObj_up59_002a8e40_tmp3, frame.f_74) + (-4))), -1) < 1)
        {
          callee_0038142c(next_node, &frame.f_ac);
        }
      }
      object_ptr = (void *) GT_LOAD_P(GenObj_up59_002a8e40_ptr, current_node->f_10);
      current_node = (GenObj_up59_002a8e40_ptr6 *) (void *) (((u8 *) current_node) + 12);
    }
    while (object_ptr != 0);
  }
  callee_fedb89_00381eb8(&frame.f_98, gen_arru8_004af374, &frame.f_a4);
  next_node = callee_00265520(0xc);
  next_node->f_0 = 0;
  callee_5c9747_00384f44((GenObj_up59_002a8e40_ptr2 *) (void *) (((u8 *) next_node) + 4), &frame.f_98);
  next_node->f_8_u32 = 0x1a;
  GT_STORE_P(source->f_80_ptr1 , next_node);
  if (((void *) (((GenObj_up59_002a8e40_tmp6 *) ((void *) GT_LOAD_P(GenObj_up59_002a8e40_tmp6, frame.f_98) + (-0xc))))) != gen_arru8_00570fd0)
  {
    if (callee_fd4175_0035c804(((GenObj_up59_002a8e40_tmp6 *) ((void *) GT_LOAD_P(GenObj_up59_002a8e40_tmp6, frame.f_98) + (-4))), -1) < 1)
    {
      callee_0038142c(((GenObj_up59_002a8e40_tmp6 *) ((void *) GT_LOAD_P(GenObj_up59_002a8e40_tmp6, frame.f_98) + (-0xc))), &frame.f_ad);
    }
  }
  dest_ptr = GT_LOAD_P(GenObj_up59_002a8e40_ptr2, source->f_80);
  callee_00265638(dest_ptr);
  callee_fedb89_00381eb8(&frame.f_9c, gen_arru8_004af374, &frame.f_a5);
  callee_5c9747_00384f44(&frame.f_7c, &frame.f_9c);
  frame.f_78 = callee_e51320_00325e88(0, GT_LOAD_P(GenObj_up59_002a8e40_tmp6, frame.f_9c), *((u32 *) (((GenObj_up59_002a8e40_tmp6 *) ((void *) GT_LOAD_P(GenObj_up59_002a8e40_tmp6, frame.f_9c) + (-0xc))))));
  if ((((void *) (((GenObj_up59_002a8e40_tmp6 *) ((void *) GT_LOAD_P(GenObj_up59_002a8e40_tmp6, frame.f_9c) + (-0xc))))) != gen_arru8_00570fd0) && (callee_fd4175_0035c804(((GenObj_up59_002a8e40_tmp6 *) ((void *) GT_LOAD_P(GenObj_up59_002a8e40_tmp6, frame.f_9c) + (-4))), -1) < 1))
  {
    callee_0038142c(((GenObj_up59_002a8e40_tmp6 *) ((void *) GT_LOAD_P(GenObj_up59_002a8e40_tmp6, frame.f_9c) + (-0xc))), &frame.f_ae);
  }
  map_node = callee_00430770((GenObj_up59_arg0_dcdc30 *) (void *) (((u8 *) source) + 0x68), &frame.f_7c);
  if ((map_node != GT_LOAD_P(void, frame.f_40)) && (map_node->f_14 <= frame.f_78))
  {
    if (map_node->f_14 < frame.f_78)
    {
      dest_ptr = GT_LOAD_P(GenObj_up59_002a8e40_ptr2, source->f_80);
      goto label_3;
    }
    byte_position = *((u32 *) (((GenObj_up59_002a8e40_tmp6 *) ((void *) GT_LOAD_P(GenObj_up59_002a8e40_tmp6, frame.f_7c) + (-0xc)))));
    frame.f_84 = byte_position;
    slot = *((u32 *) (void *) (((u8 *) GT_LOAD_P(u8, map_node->f_10)) + (-0xc)));
    source_ptr = &frame.f_80;
    if (byte_position <= slot)
    {
      source_ptr = &frame.f_84;
    }
    frame.f_80 = slot;
    cmp_res = callee_s_00332170(GT_LOAD_P(GenObj_up59_002a8e40_tmp6, frame.f_7c), GT_LOAD_P(u8, map_node->f_10), *source_ptr);
    cmp_diff = (s32) (byte_position - slot);
    if (cmp_res != 0)
    {
      cmp_diff = cmp_res;
    }
    if ((-1) < cmp_diff)
    {
      dest_ptr = GT_LOAD_P(GenObj_up59_002a8e40_ptr2, source->f_80);
      goto label_3;
    }
  }
  callee_5c9747_00384f44(&frame.f_6c, &frame.f_7c);
  frame.f_68 = frame.f_78;
  frame.f_64 = 0;
  map_node = callee_00430c58((GenObj_up59_arg0_dcdc30 *) (void *) (((u8 *) source) + 0x68), map_node, &frame.f_6c);
  if (((void *) (((GenObj_up59_002a8e40_tmp3 *) ((void *) GT_LOAD_P(GenObj_up59_002a8e40_tmp3, frame.f_6c) + (-0xc))))) != gen_arru8_00570fd0)
  {
    if (callee_fd4175_0035c804(((GenObj_up59_002a8e40_tmp3 *) ((void *) GT_LOAD_P(GenObj_up59_002a8e40_tmp3, frame.f_6c) + (-4))), -1) < 1)
    {
      callee_0038142c(((GenObj_up59_002a8e40_tmp3 *) ((void *) GT_LOAD_P(GenObj_up59_002a8e40_tmp3, frame.f_6c) + (-0xc))), &frame.f_af);
    }
  }
  dest_ptr = GT_LOAD_P(GenObj_up59_002a8e40_ptr2, source->f_80);
  label_3:
  GT_STORE_P(map_node->f_18_ptr1 , dest_ptr);

  if ((((void *) (((GenObj_up59_002a8e40_tmp6 *) ((void *) GT_LOAD_P(GenObj_up59_002a8e40_tmp6, frame.f_7c) + (-0xc))))) != gen_arru8_00570fd0) && (callee_fd4175_0035c804(((GenObj_up59_002a8e40_tmp6 *) ((void *) GT_LOAD_P(GenObj_up59_002a8e40_tmp6, frame.f_7c) + (-4))), -1) < 1))
  {
    callee_0038142c(((GenObj_up59_002a8e40_tmp6 *) ((void *) GT_LOAD_P(GenObj_up59_002a8e40_tmp6, frame.f_7c) + (-0xc))), &frame.f_b0);
  }
  return;
}
