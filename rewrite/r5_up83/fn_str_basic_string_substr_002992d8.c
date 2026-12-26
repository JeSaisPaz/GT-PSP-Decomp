/* GT PSP EBOOT 0x002992d8 - leaf helper */
#include "r5_up83.h"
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

u32 fn_str_basic_string_substr_002992d8(GenObj_up83_arg0_d92433 *source, void *input, GenObj_up83_arg2_06f7fa *source_object)
{
  GenFrame_002992d8 frame;
  void *data_ptr;
  void *frame_ptr;
  u32 byte_position;
  u32 *object_ptr;
  GenObj_up83_002992d8_tmp4 *dest_ptr;
  u32 *source_ptr;
  u32 pos;
  u32 found_pos;
  s32 cmp_res;
  s32 cmp_diff;
  u8 *node;
  void *node_ptr;
  u32 ret_val;
  dest_ptr = GT_LOAD_P(GenObj_up83_002992d8_tmp4, source_object->f_0);
  if (dest_ptr == 0)
  {
    callee_00257b7c(gen_str_004ae570);
  }
  node = callee_00277dbc(dest_ptr);
  if (node == 0)
  {
    dest_ptr = GT_LOAD_P(GenObj_up83_002992d8_tmp4, source_object->f_0);
    if (dest_ptr == 0)
    {
      callee_00257b7c(gen_str_004ae570);
      data_ptr = GT_LOAD_P(void, source->f_34);
    }
    else
    {
      data_ptr = GT_LOAD_P(void, source->f_34);
    }
    callee_00277e18(dest_ptr, data_ptr);
  }
  node = callee_00298778(source, input, source_object);
  if (node != 0)
  {
    return 1;
  }
  node_ptr = callee_878a51_00258c40();
  gen_callee_5728a8_fixa75619_00384f44(&frame.f_54, node_ptr);
  callee_87e217_00384f44(&frame.f_50, input);
  node = callee_002a03cc(input);
  if (node == 0)
  {
    node_ptr = callee_df83d6_00258c40(&frame.f_50);
    callee_00385124(&frame.f_58, node_ptr, input);
    callee_4782e4_003815e0(&frame.f_50, &frame.f_58);
    if (((GT_LOAD_P(u8, frame.f_58) + (-0xc)) != gen_arru8_00570fd0) && (callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_58) + (-4), -1) < 1))
    {
      callee_0038142c(GT_LOAD_P(u8, frame.f_58) + (-0xc), &frame.f_75);
    }
  }
  found_pos = callee_u_003f9224(&frame.f_50, 0x2f, 0xffffffff);
  pos = 0;
  if (found_pos != 0xffffffffU)
  {
    pos = found_pos + 1;
    callee_79bb45_0038996c(&frame.f_5c, &frame.f_50, 0, pos);
    callee_00258c14(&frame.f_5c);
    if (((GT_LOAD_P(u8, frame.f_5c) + (-0xc)) != gen_arru8_00570fd0) && (callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_5c) + (-4), -1) < 1))
    {
      callee_0038142c(GT_LOAD_P(u8, frame.f_5c) + (-0xc), &frame.f_76);
    }
  }
  callee_79bb45_0038996c(&frame.f_4c, &frame.f_50, 0, pos);
  if ((*((u32 *) (GT_LOAD_P(u8, frame.f_50) + (-0xc)))) < pos)
  {
    label_1:
    callee_cc0e70_00356edc(gen_str_004ae680);

  }
  callee_u_0038996c(&frame.f_48, &frame.f_50, pos, 0xffffffff);
  GT_STORE_P(frame.f_44 , gen_arru8_00570fdc);
  pos = callee_u_003f9224(&frame.f_48, 0x2e, 0xffffffff);
  if (pos == 0xffffffffU)
  {
    callee_00385054(&frame.f_4c, &frame.f_48);
  }
  else
  {
    callee_79bb45_0038996c(&frame.f_60, &frame.f_48, 0, pos);
    callee_00385054(&frame.f_4c, &frame.f_60);
    if (((GT_LOAD_P(u8, frame.f_60) + (-0xc)) != gen_arru8_00570fd0) && (callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_60) + (-4), -1) < 1))
    {
      callee_0038142c(GT_LOAD_P(u8, frame.f_60) + (-0xc), &frame.f_77);
    }
    if ((*((u32 *) (GT_LOAD_P(u8, frame.f_48) + (-0xc)))) < pos)
      goto label_1;
    callee_u_0038996c(&frame.f_64, &frame.f_48, pos, 0xffffffff);
    callee_4782e4_003815e0(&frame.f_44, &frame.f_64);
    if (((GT_LOAD_P(u8, frame.f_64) + (-0xc)) != gen_arru8_00570fd0) && (callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_64) + (-4), -1) < 1))
    {
      callee_0038142c(GT_LOAD_P(u8, frame.f_64) + (-0xc), &frame.f_78);
    }
  }
  callee_0028c470(&frame.f_40, gen_arrs32_004f2ed8);
  if ((*((s32 *) (void *) (((u8 *) GT_LOAD_P(u8, frame.f_44)) + (-0xc)))) != 0)
  {
    callee_fedb89_00381eb8(&frame.f_74, gen_arru8_004ae698, &frame.f_79);
    byte_position = *((u32 *) (void *) (((u8 *) GT_LOAD_P(u8, frame.f_44)) + (-0xc)));
    frame.f_3c = byte_position;
    pos = *((u32 *) (GT_LOAD_P(u8, frame.f_74) + (-0xc)));
    object_ptr = &frame.f_38;
    if (byte_position <= pos)
    {
      object_ptr = &frame.f_3c;
    }
    frame.f_38 = pos;
    cmp_res = callee_644496_00332170(GT_LOAD_P(u8, frame.f_44), GT_LOAD_P(u8, frame.f_74), (s32) (*object_ptr));
    cmp_diff = (s32) (byte_position - pos);
    if (cmp_res != 0)
    {
      cmp_diff = cmp_res;
    }
    if (((GT_LOAD_P(u8, frame.f_74) + (-0xc)) != gen_arru8_00570fd0) && (callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_74) + (-4), -1) < 1))
    {
      callee_0038142c(GT_LOAD_P(u8, frame.f_74) + (-0xc), &frame.f_7a);
    }
    if (cmp_diff != 0)
      goto label_2;
  }
  callee_5c9747_00384f44(&frame.f_34, &frame.f_4c);
  callee_f584e4_003ead1c(&frame.f_34, gen_arru8_004ae698, 4);
  callee_41d954_002987b8(&frame.f_68, source, &frame.f_34);
  callee_00257ad8(&frame.f_40, frame.f_68);
  callee_002579ec(&frame.f_68);
  if (((GT_LOAD_P(u8, frame.f_34) + (-0xc)) != gen_arru8_00570fd0) && (callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_34) + (-4), -1) < 1))
  {
    callee_0038142c(GT_LOAD_P(u8, frame.f_34) + (-0xc), &frame.f_7b);
  }
  label_2:
  if (GT_LOAD_P(GenObj_up83_GenObjNest_002992d8_1, frame.f_40) == 0)
  {
    ret_val = 0;
  }
  else
  {
    node = GT_LOAD_P(void, GT_LOAD_P(GenObj_up83_GenObjNest_002992d8_1, frame.f_40)->f_30_ptr);
    if (node == 0)
    {
      callee_00257b7c(gen_str_004ae580);
      frame_ptr = 0;
    }
    else
    {
      frame_ptr = GT_LOAD_P(void, ((GenObj_up83_002992d8_tmp4 *) node)->f_1c);
    }
    ret_val = 0;
    if ((((s32) (((u8 *) ((void *) (GT_LOAD_P(u8, ((GenObj_up83_002992d8_tmp4 *) node)->f_20)))) - ((u8 *) (frame_ptr)))) >> 2) != 0)
    {
      callee_00272aa0(frame.f_70);
      callee_fe26f8_002981c0(frame.f_6c, source, &frame.f_40, source_object, frame.f_70, 0, 0);
      callee_002579ec(frame.f_6c);
      callee_002579ec(frame.f_70);
      ret_val = 1;
    }
  }

  callee_002579ec(&frame.f_40);
  source_ptr = (void *) (((u8 *) GT_LOAD_P(u8, frame.f_44)) + (-0xc));
  if ((source_ptr != gen_arru32_00570fd0) && (callee_fd4175_0035c804(((u8 *) GT_LOAD_P(u8, frame.f_44)) + (-4), -1) < 1))
  {
    callee_0038142c(source_ptr, &frame.f_7c);
  }
  if (((GT_LOAD_P(u8, frame.f_48) + (-0xc)) != gen_arru8_00570fd0) && (callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_48) + (-4), -1) < 1))
  {
    callee_0038142c(GT_LOAD_P(u8, frame.f_48) + (-0xc), &frame.f_7d);
  }
  if (((GT_LOAD_P(u8, frame.f_4c) + (-0xc)) != gen_arru8_00570fd0) && (callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_4c) + (-4), -1) < 1))
  {
    callee_0038142c(GT_LOAD_P(u8, frame.f_4c) + (-0xc), &frame.f_7e);
  }
  if (((GT_LOAD_P(u8, frame.f_50) + (-0xc)) != gen_arru8_00570fd0) && (callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_50) + (-4), -1) < 1))
  {
    callee_0038142c(GT_LOAD_P(u8, frame.f_50) + (-0xc), &frame.f_7f);
  }
  callee_00258c14(&frame.f_54);
  if (((((u8 *) GT_LOAD_P(void, frame.f_54)) + (-0xc)) != gen_arru8_00570fd0) && (callee_fd4175_0035c804(((u8 *) GT_LOAD_P(void, frame.f_54)) + (-4), -1) < 1))
  {
    callee_0038142c(((u8 *) GT_LOAD_P(void, frame.f_54)) + (-0xc), &frame.f_80);
  }
  return ret_val;
}
