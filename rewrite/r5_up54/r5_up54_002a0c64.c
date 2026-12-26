/* GT PSP EBOOT 0x002a0c64 - leaf helper */
#include "r5_up54.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up54_002a0c64(GenObj_up54_arg1_e34929 *source_object, GenObj_up54_arg1_e34929 *target_object)
{
  GenFrame_002a0c64 frame;
  u8 flags;
  s8 byte_position;
  s8 slot;
  s32 cmp_res;
  u8 *scan_ptr;
  s32 cmp_diff;
  u32 stride;
  u32 *frame_ptr;
  s8 *object_ptr;
  s8 *dest_ptr;
  GenObj_up54_002a0c64_ptr4 *node;
  u32 inner_position;
  u32 *source_ptr;
  u32 seg_len;
  u32 base_ptr;
  slot = target_object->f_0;
  flags = 0x19 < (((s32) slot) - 0x61U);
  if (((0x19 < (((s32) slot) - 0x41U)) && flags) || (target_object->f_1 != ':'))
  {
    GT_STORE_P(frame.f_40 , target_object);
    GT_STORE_P(frame.f_3c , source_object);
  }
  else
  {
    byte_position = ' ';
    if (flags)
    {
      byte_position = '\0';
    }
    source_object->f_0 = slot - byte_position;
    GT_STORE_P(frame.f_40 , ((void *) target_object) + 2);
    GT_STORE_P(frame.f_3c , ((void *) source_object) + 2);
    source_object->f_1 = target_object->f_1;
  }
  GT_STORE_P(frame.f_58 , 0);
  GT_STORE_P(frame.f_54 , 0);
  GT_STORE_P(frame.f_50 , 0);
  GT_STORE_P(frame.f_4c , 0);
  GT_STORE_P(frame.f_48 , 0);
  GT_STORE_P(frame.f_44 , 0);
  dest_ptr = (void *) GT_LOAD_P(GenObj_up54_arg1_e34929, frame.f_40);
  do
  {
    slot = *dest_ptr;
    object_ptr = dest_ptr;
    while (1)
    {
      if (slot == '\0')
      {
        base_ptr = 0;
        goto label_1;
      }
      if (slot != '/')
        break;
      do
      {
        dest_ptr = object_ptr + 1;
        object_ptr = object_ptr + 1;
      }
      while ((*dest_ptr) == '/');
      slot = *object_ptr;
    }

    seg_len = 0;
    dest_ptr = object_ptr;
    if (slot != '\0')
    {
      do
      {
        dest_ptr = dest_ptr + 1;
        seg_len = (u32) (dest_ptr - object_ptr);
        if ((*dest_ptr) == '/')
          goto label_2;
      }
      while ((*dest_ptr) != '\0');
      seg_len = (u32) (dest_ptr - object_ptr);
    }
    label_2:
    callee_u_003fcad4(&frame.f_68, object_ptr, seg_len, &frame.f_75);

    if (GT_LOAD_P(void, frame.f_54) == GT_LOAD_P(void, frame.f_50))
    {
      gen_callee_ca43be_fix418360_0042cad0(&frame.f_58, GT_LOAD_P(void, frame.f_54), &frame.f_68);
    }
    else
    {
      if (GT_LOAD_P(void, frame.f_54) != 0)
      {
        callee_5c9747_00384f44(GT_LOAD_P(void, frame.f_54), &frame.f_68);
      }
      GT_STORE_P(frame.f_54 , ((u8 *) GT_LOAD_P(void, frame.f_54)) + 4);
    }
    source_ptr = (void *) (GT_LOAD_P(u8, frame.f_68) + (-0xc));
    if ((source_ptr != gen_arru32_00570fd0) && (callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_68) + (-4), -1) < 1))
    {
      callee_0038142c(source_ptr, &frame.f_76);
    }
  }
  while (1);
  label_1:
  if (((u32) ((((u8 *) GT_LOAD_P(void, frame.f_54)) - ((u8 *) GT_LOAD_P(void, frame.f_58))) >> 2)) <= base_ptr)
  {
    GT_STORE_P(frame.f_64 , gen_arru8_00570fdc);
    if ((GT_LOAD_P(GenObj_up54_arg1_e34929, frame.f_40) != 0) && (GT_LOAD_P(GenObj_up54_arg1_e34929, frame.f_40)->f_0 == '/'))
    {
      callee_003ead1c(&frame.f_64, gen_arru8_004aed80, 1);
    }
    base_ptr = ((u32) (((s32) (((u8 *) GT_LOAD_P(void, frame.f_48)) - ((u8 *) GT_LOAD_P(void, frame.f_4c)))) >> 2));
    if (base_ptr != 0)
    {
      inner_position = 0;
      do
      {
        callee_p_00385054(&frame.f_64, ((u8 *) GT_LOAD_P(void, frame.f_4c)) + (inner_position * 4));
        flags = inner_position < ((u32) (base_ptr - 1));
        inner_position = inner_position + 1;
        if (flags)
        {
          callee_003ead1c(&frame.f_64, gen_arru8_004aed80, 1);
        }
      }
      while (inner_position < base_ptr);
    }
    callee_874113_00377b6c(GT_LOAD_P(GenObj_up54_arg1_e34929, frame.f_3c), GT_LOAD_P(u8, frame.f_64));
    source_ptr = (void *) (((u8 *) GT_LOAD_P(u8, frame.f_64)) + (-0xc));
    if ((source_ptr != gen_arru32_00570fd0) && (callee_fd4175_0035c804(((u8 *) GT_LOAD_P(u8, frame.f_64)) + (-4), -1) < 1))
    {
      callee_0038142c(source_ptr, &frame.f_7e);
    }
    callee_p_0042bbf8(GT_LOAD_P(void, frame.f_4c), GT_LOAD_P(void, frame.f_48), &frame.f_7f);
    if (GT_LOAD_P(void, frame.f_4c) != 0)
    {
      callee_p_00257c54(GT_LOAD_P(void, frame.f_4c), (((u32) (((s32) (((u8 *) GT_LOAD_P(void, frame.f_44)) - ((u8 *) GT_LOAD_P(void, frame.f_4c)))) >> 2))) << 2, 4);
    }
    gen_callee_621347_fix9a6b9c_0042bbf8(GT_LOAD_P(void, frame.f_58), GT_LOAD_P(void, frame.f_54), &frame.f_80);
    if (GT_LOAD_P(void, frame.f_58) != 0)
    {
      gen_callee_8d52c2_fixd2538e_00257c54(GT_LOAD_P(void, frame.f_58), ((((u8 *) GT_LOAD_P(void, frame.f_50)) - ((u8 *) GT_LOAD_P(void, frame.f_58))) >> 2) << 2, 4);
    }
    return;
  }
  node = (GenObj_up54_002a0c64_ptr4 *) (void *) (((u8 *) GT_LOAD_P(void, frame.f_58)) + (base_ptr * 4));
  callee_fedb89_00381eb8(&frame.f_6c, gen_arru8_004aedfc, &frame.f_77);
  scan_ptr = GT_LOAD_P(u8, frame.f_6c);
  stride = *((u32 *) (void *) (((u8 *) GT_LOAD_P(u8, node->f_0)) + (-0xc)));
  frame.f_60 = stride;
  source_ptr = (void *) (GT_LOAD_P(u8, frame.f_6c) + (-0xc));
  inner_position = *((u32 *) (GT_LOAD_P(u8, frame.f_6c) + (-0xc)));
  frame_ptr = &frame.f_5c;
  if (stride <= inner_position)
  {
    frame_ptr = &frame.f_60;
  }
  frame.f_5c = inner_position;
  cmp_res = callee_s_00332170(GT_LOAD_P(u8, node->f_0), GT_LOAD_P(u8, frame.f_6c), *frame_ptr);
  cmp_diff = (s32) (stride - inner_position);
  if (cmp_res != 0)
  {
    cmp_diff = cmp_res;
  }
  if ((source_ptr != gen_arru32_00570fd0) && (callee_fd4175_0035c804(scan_ptr + (-4), -1) < 1))
  {
    callee_0038142c(source_ptr, &frame.f_78);
  }
  scan_ptr = GT_LOAD_P(void, frame.f_48);
  if ((cmp_diff == 0) && ((((u32) (((s32) (((u8 *) GT_LOAD_P(void, frame.f_48)) - ((u8 *) GT_LOAD_P(void, frame.f_4c)))) >> 2))) != 0))
  {
    u8 *prev_str;
    callee_fedb89_00381eb8(&frame.f_70, gen_arru8_004aedfc, &frame.f_79);
    stride = *((u32 *) (GT_LOAD_P(u8, frame.f_70) + (-0xc)));
    source_ptr = (void *) (GT_LOAD_P(u8, frame.f_70) + (-0xc));
    frame.f_5c = stride;
    prev_str = GT_LOAD_P(u8, *((GT_PTR32(u8) *) (void *) (scan_ptr + (-4))));
    inner_position = *((u32 *) (void *) (prev_str + (-0xc)));
    frame_ptr = &frame.f_60;
    if (stride <= inner_position)
    {
      frame_ptr = &frame.f_5c;
    }
    frame.f_60 = inner_position;
    cmp_res = callee_s_00332170(GT_LOAD_P(u8, frame.f_70), prev_str, *frame_ptr);
    cmp_diff = (s32) (stride - inner_position);
    if (cmp_res != 0)
    {
      cmp_diff = cmp_res;
    }
    if ((source_ptr != gen_arru32_00570fd0) && (callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_70) + (-4), -1) < 1))
    {
      callee_0038142c(source_ptr, &frame.f_7a);
    }
    if (cmp_diff == 0)
      goto label_3;
    node = (GenObj_up54_002a0c64_ptr4 *) (void *) (((u8 *) GT_LOAD_P(void, frame.f_48)) + (-4));
    source_ptr = (void *) (((u8 *) GT_LOAD_P(u8, node->f_0)) + (-0xc));
    if (source_ptr == gen_arru32_00570fd0)
    {
      GT_STORE_P(frame.f_48 , ((u8 *) GT_LOAD_P(void, frame.f_48)) + (-4));
    }
    else
    {
      GT_STORE_P(frame.f_48 , ((u8 *) GT_LOAD_P(void, frame.f_48)) + (-4));
      if (callee_fd4175_0035c804(((u8 *) GT_LOAD_P(u8, node->f_0)) + (-4), -1) < 1)
      {
        callee_0038142c(source_ptr, &frame.f_7b);
      }
    }
  }
  else
  {
    label_3:
    node = (GenObj_up54_002a0c64_ptr4 *) (void *) (((u8 *) GT_LOAD_P(void, frame.f_58)) + (base_ptr * 4));

    callee_fedb89_00381eb8(&frame.f_74, gen_arru8_004aed9c, &frame.f_7c);
    scan_ptr = GT_LOAD_P(u8, frame.f_74);
    frame_ptr = &frame.f_60;
    stride = *((u32 *) (void *) (((u8 *) GT_LOAD_P(u8, node->f_0)) + (-0xc)));
    frame.f_60 = stride;
    inner_position = *((u32 *) (GT_LOAD_P(u8, frame.f_74) + (-0xc)));
    frame.f_5c = inner_position;
    if (inner_position < stride)
    {
      frame_ptr = &frame.f_5c;
    }
    source_ptr = (void *) (GT_LOAD_P(u8, frame.f_74) + (-0xc));
    cmp_res = callee_s_00332170(GT_LOAD_P(u8, node->f_0), GT_LOAD_P(u8, frame.f_74), *frame_ptr);
    cmp_diff = (s32) (stride - inner_position);
    if (cmp_res != 0)
    {
      cmp_diff = cmp_res;
    }
    if ((source_ptr != gen_arru32_00570fd0) && (callee_fd4175_0035c804(scan_ptr + (-4), -1) < 1))
    {
      callee_0038142c(source_ptr, &frame.f_7d);
    }
    if (cmp_diff == 0)
    {
      if ((((u32) (((s32) (((u8 *) GT_LOAD_P(void, frame.f_48)) - ((u8 *) GT_LOAD_P(void, frame.f_4c)))) >> 2))) != 0)
      {
        base_ptr = base_ptr + 1;
        goto label_1;
      }
      if (GT_LOAD_P(void, frame.f_48) != GT_LOAD_P(void, frame.f_44))
      {
        label_4:
        if (GT_LOAD_P(void, frame.f_48) != 0)
        {
          callee_5c9747_00384f44(GT_LOAD_P(void, frame.f_48), ((u8 *) GT_LOAD_P(void, frame.f_58)) + (base_ptr * 4));
        }

        GT_STORE_P(frame.f_48 , ((u8 *) GT_LOAD_P(void, frame.f_48)) + 4);
        goto label_5;
      }
    }
    else
      if (GT_LOAD_P(void, frame.f_48) != GT_LOAD_P(void, frame.f_44))
      goto label_4;
    callee_0c1ab6_0042cad0(&frame.f_4c, GT_LOAD_P(void, frame.f_48), ((u8 *) GT_LOAD_P(void, frame.f_58)) + (base_ptr * 4));
  }
  label_5:
  base_ptr = base_ptr + 1;

  goto label_1;
}
