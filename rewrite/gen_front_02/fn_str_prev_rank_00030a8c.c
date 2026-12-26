/* GT PSP EBOOT 0x00030a8c - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_prev_rank_00030a8c(s32 *object)
{
  GenFrame_00030a8c frame;
  void *handle;
  GenObj_front02_00030a8c_ptr *entry;
  s32 result;
  s32 result2;
  s32 result3;
  s32 result4;
  s32 result5;
  s32 result6;
  s32 result7;
  s32 result8;
  s32 state;
  GT_STORE_P(frame.f_40 , (void *) object);
  gen_callee_00265b3c(frame.f_90, gen_str_00497500);
  handle = gen_callee_00257c20(0x5c, 4);
  gen_callee_00250f3c(handle, frame.f_90, 0x18);
  GT_STORE_P(frame.f_8c , handle);
  gen_callee_0024eab0(frame.f_48, &frame.f_8c);
  gen_callee_00265d68(frame.f_90);
  result = frame.f_48[0];
  if (frame.f_48[0] == 0)
  {
    gen_callee_00257b7c(gen_str_004971d4);
  }
  gen_callee_00265b3c(frame.f_4c, gen_str_00497510);
  entry = gen_callee_00257c20(0x38, 4);
  gen_callee_00265b3c(frame.f_98, gen_str_004974a8);
  gen_callee_0024e660(entry, frame.f_98);
  gen_callee_00265d68(frame.f_98);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3840);
  GT_STORE_P(frame.f_94 , entry);
  gen_callee2_0024eab0(frame.f_50, &frame.f_94);
  gen_callee_0024f5a4(result, frame.f_4c, frame.f_50, 0xffffffff, 9);
  gen_callee_002579ec(frame.f_50);
  gen_callee_00265d68(frame.f_4c);
  result2 = frame.f_48[0];
  if (frame.f_48[0] == 0)
  {
    gen_callee_00257b7c(gen_str_004971d4);
  }
  gen_callee2_00265b3c(frame.f_54, gen_arrs8_0049751c);
  entry = gen_callee_00257c20(0x38, 4);
  gen_callee_00265b3c(frame.f_a0, gen_str_00497520);
  gen_callee_0024e660(entry, frame.f_a0);
  gen_callee_00265d68(frame.f_a0);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3e20);
  GT_STORE_P(frame.f_9c , entry);
  gen_callee2_0024eab0(frame.f_58, &frame.f_9c);
  gen_callee_0024f5a4(result2, frame.f_54, frame.f_58, 0xffffffff, 0);
  gen_callee_002579ec(frame.f_58);
  gen_callee_00265d68(frame.f_54);
  result3 = frame.f_48[0];
  if (frame.f_48[0] == 0)
  {
    gen_callee_00257b7c(gen_str_004971d4);
  }
  gen_callee_00265b3c(frame.f_5c, gen_str_00497528);
  entry = gen_callee_00257c20(0x38, 4);
  gen_callee_00265b3c(frame.f_a8, gen_str_00497530);
  gen_callee_0024e660(entry, frame.f_a8);
  gen_callee_00265d68(frame.f_a8);
  GT_STORE_P(entry->f_0 , gen_tbl_004b39b8);
  GT_STORE_P(frame.f_a4 , entry);
  gen_callee2_0024eab0(frame.f_60, &frame.f_a4);
  gen_callee_0024f5a4(result3, frame.f_5c, frame.f_60, 0xffffffff, 0xc);
  gen_callee_002579ec(frame.f_60);
  gen_callee_00265d68(frame.f_5c);
  result4 = frame.f_48[0];
  if (frame.f_48[0] == 0)
  {
    gen_callee_00257b7c(gen_str_004971d4);
  }
  gen_callee2_00265b3c(frame.f_64, gen_arrs8_00497538);
  entry = gen_callee_00257c20(0x38, 4);
  gen_callee_00265b3c(frame.f_b0, gen_str_004974e0);
  gen_callee_0024e660(entry, frame.f_b0);
  gen_callee_00265d68(frame.f_b0);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3f98);
  GT_STORE_P(frame.f_ac , entry);
  gen_callee2_0024eab0(frame.f_68, &frame.f_ac);
  gen_callee_0024f5a4(result4, frame.f_64, frame.f_68, 0xffffffff, 0x10);
  gen_callee_002579ec(frame.f_68);
  gen_callee_00265d68(frame.f_64);
  result5 = frame.f_48[0];
  if (frame.f_48[0] == 0)
  {
    gen_callee_00257b7c(gen_str_004971d4);
  }
  gen_callee2_00265b3c(frame.f_6c, gen_arrs8_0049753c);
  entry = gen_callee_00257c20(0x38, 4);
  gen_callee_00265b3c(frame.f_b8, gen_str_004974e0);
  gen_callee_0024e660(entry, frame.f_b8);
  gen_callee_00265d68(frame.f_b8);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3f98);
  GT_STORE_P(frame.f_b4 , entry);
  gen_callee2_0024eab0(frame.f_70, &frame.f_b4);
  gen_callee_0024f5a4(result5, frame.f_6c, frame.f_70, 0xffffffff, 0x12);
  gen_callee_002579ec(frame.f_70);
  gen_callee_00265d68(frame.f_6c);
  result6 = frame.f_48[0];
  if (frame.f_48[0] == 0)
  {
    gen_callee_00257b7c(gen_str_004971d4);
  }
  gen_callee_00265b3c(frame.f_74, gen_str_00497540);
  entry = gen_callee_00257c20(0x38, 4);
  gen_callee_00265b3c(frame.f_c0, gen_str_004974e0);
  gen_callee_0024e660(entry, frame.f_c0);
  gen_callee_00265d68(frame.f_c0);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3f98);
  GT_STORE_P(frame.f_bc , entry);
  gen_callee2_0024eab0(frame.f_78, &frame.f_bc);
  gen_callee_0024f5a4(result6, frame.f_74, frame.f_78, 0xffffffff, 0x14);
  gen_callee_002579ec(frame.f_78);
  gen_callee_00265d68(frame.f_74);
  result7 = frame.f_48[0];
  if (frame.f_48[0] == 0)
  {
    gen_callee_00257b7c(gen_str_004971d4);
  }
  gen_callee_00265b3c(frame.f_7c, gen_str_00497550);
  entry = gen_callee_00257c20(0x38, 4);
  gen_callee_00265b3c(frame.f_c8, gen_str_004974a8);
  gen_callee_0024e660(entry, frame.f_c8);
  gen_callee_00265d68(frame.f_c8);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3840);
  GT_STORE_P(frame.f_c4 , entry);
  gen_callee2_0024eab0(frame.f_80, &frame.f_c4);
  gen_callee_0024f5a4(result7, frame.f_7c, frame.f_80, 0xffffffff, 0x16);
  gen_callee_002579ec(frame.f_80);
  gen_callee_00265d68(frame.f_7c);
  result8 = frame.f_48[0];
  if (frame.f_48[0] == 0)
  {
    gen_callee_00257b7c(gen_str_004971d4);
  }
  gen_callee_00265b3c(frame.f_84, gen_str_00497560);
  entry = gen_callee_00257c20(0x38, 4);
  gen_callee_00265b3c(frame.f_d0, gen_str_004974a8);
  gen_callee_0024e660(entry, frame.f_d0);
  gen_callee_00265d68(frame.f_d0);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3840);
  GT_STORE_P(frame.f_cc , entry);
  gen_callee2_0024eab0(frame.f_88, &frame.f_cc);
  gen_callee_0024f5a4(result8, frame.f_84, frame.f_88, 0xffffffff, 0x17);
  gen_callee_002579ec(frame.f_88);
  gen_callee_00265d68(frame.f_84);
  state = GT_LOAD_P(GenObj_front02_GenObjNest_00030a8c_1, frame.f_40)->f_0;
  if (state == 0)
  {
    gen_callee_00257b7c(gen_str_004974f8);
  }
  gen_callee_00278e50(state, frame.f_48);
  gen_data_004deb8c = frame.f_48[0];
  gen_callee2_002579ec(frame.f_48);
  return;
}
