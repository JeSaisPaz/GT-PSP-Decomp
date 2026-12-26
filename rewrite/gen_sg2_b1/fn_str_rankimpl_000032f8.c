/* GT PSP EBOOT 0x000032f8 - leaf helper */
#include "gen_sg2_b1.h"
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

u32 fn_str_rankimpl_000032f8(s32 *object)
{
  GenFrame_000032f8 frame;
  GenObj_sg2_b1_000032f8_ptr *entry;
  void *handle;
  s32 state;
  s32 result;
  s32 result2;
  s32 result3;
  s32 result4;
  s32 result5;
  s32 result6;
  s32 result7;
  s32 result8;
  s32 result9;
  s32 result10;
  s32 result11;
  s32 result12;
  s32 result13;
  s32 result14;
  s32 result15;
  s32 result16;
  s32 result17;
  s32 result18;
  s32 result19;
  s32 result20;
  s32 result21;
  s32 result22;
  s32 result23;
  s32 result24;
  s32 result25;
  s32 state2;
  s32 state3;
  s32 state4;
  void *handle2;
  void *handle3;
  void *handle4;
  void *handle5;
  void *handle6;
  void *handle7;
  GT_STORE_P(frame.f_40 , (void *) object);
  gen_callee_1e0ba7_00382f3c(&frame.f_58, gen_arru8_00493e60, 0x10488);
  state = GT_LOAD_P(GenObj_sg2_b1_GenObjNest_000032f8_1, frame.f_40)->f_0;
  if (state == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493e68);
  }
  gen_callee_d8a189_00278e50(state, &frame.f_58);
  gen_callee_1e0ba7_00382f3c(&frame.f_54, gen_str_00493e70, 0xf0);
  gen_callee_1e0ba7_00382f3c(&frame.f_44, gen_str_00493e7c, 0x18);
  result = frame.f_44;
  if (frame.f_44 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493dcc);
  }
  gen_callee_dbfa2e_00265b3c(frame.f_5c, gen_arrs8_00493e88);
  entry = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_7fecae_00265b3c(frame.f_114, gen_str_00493e8c);
  gen_callee_62f78b_0024e660(entry, frame.f_114);
  gen_callee_00f46b_00265d68(frame.f_114);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3e20);
  GT_STORE_P(frame.f_110 , entry);
  gen_callee_ee699f_0024eab0(frame.f_60, &frame.f_110);
  gen_callee_baca3d_0024f5a4(result, frame.f_5c, frame.f_60, 0xffffffff, 0);
  gen_callee_3403e7_002579ec(frame.f_60);
  gen_callee_00f46b_00265d68(frame.f_5c);
  result2 = frame.f_44;
  if (frame.f_44 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493dcc);
  }
  gen_callee_dbfa2e_00265b3c(frame.f_64, gen_arrs8_00493e94);
  entry = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_7fecae_00265b3c(frame.f_11c, gen_str_00493e9c);
  gen_callee_62f78b_0024e660(entry, frame.f_11c);
  gen_callee_00f46b_00265d68(frame.f_11c);
  GT_STORE_P(entry->f_0 , gen_tbl_004b39b8);
  GT_STORE_P(frame.f_118 , entry);
  gen_callee_ee699f_0024eab0(frame.f_68, &frame.f_118);
  gen_callee_baca3d_0024f5a4(result2, frame.f_64, frame.f_68, 0xffffffff, 8);
  gen_callee_3403e7_002579ec(frame.f_68);
  gen_callee_00f46b_00265d68(frame.f_64);
  result3 = frame.f_44;
  if (frame.f_44 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493dcc);
  }
  gen_callee_7fecae_00265b3c(frame.f_6c, gen_str_00493ea4);
  entry = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_7fecae_00265b3c(frame.f_124, gen_str_00493eac);
  gen_callee_62f78b_0024e660(entry, frame.f_124);
  gen_callee_00f46b_00265d68(frame.f_124);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3840);
  GT_STORE_P(frame.f_120 , entry);
  gen_callee_ee699f_0024eab0(frame.f_70, &frame.f_120);
  gen_callee_baca3d_0024f5a4(result3, frame.f_6c, frame.f_70, 0xffffffff, 0xc);
  gen_callee_3403e7_002579ec(frame.f_70);
  gen_callee_00f46b_00265d68(frame.f_6c);
  result4 = frame.f_44;
  if (frame.f_44 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493dcc);
  }
  gen_callee_7fecae_00265b3c(frame.f_74, gen_str_00493eb4);
  entry = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_7fecae_00265b3c(frame.f_12c, gen_str_00493eac);
  gen_callee_62f78b_0024e660(entry, frame.f_12c);
  gen_callee_00f46b_00265d68(frame.f_12c);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3840);
  GT_STORE_P(frame.f_128 , entry);
  gen_callee_ee699f_0024eab0(frame.f_78, &frame.f_128);
  gen_callee_baca3d_0024f5a4(result4, frame.f_74, frame.f_78, 0xffffffff, 0xd);
  gen_callee_3403e7_002579ec(frame.f_78);
  gen_callee_00f46b_00265d68(frame.f_74);
  result5 = frame.f_44;
  if (frame.f_44 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493dcc);
  }
  gen_callee_7fecae_00265b3c(frame.f_7c, gen_str_00493ebc);
  entry = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_7fecae_00265b3c(frame.f_134, gen_str_00493eac);
  gen_callee_62f78b_0024e660(entry, frame.f_134);
  gen_callee_00f46b_00265d68(frame.f_134);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3840);
  GT_STORE_P(frame.f_130 , entry);
  gen_callee_ee699f_0024eab0(frame.f_80, &frame.f_130);
  gen_callee_baca3d_0024f5a4(result5, frame.f_7c, frame.f_80, 0xffffffff, 0xe);
  gen_callee_3403e7_002579ec(frame.f_80);
  gen_callee_00f46b_00265d68(frame.f_7c);
  result6 = frame.f_44;
  if (frame.f_44 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493dcc);
  }
  gen_callee_7fecae_00265b3c(frame.f_84, gen_str_00493ec8);
  entry = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_7fecae_00265b3c(frame.f_13c, gen_str_00493eac);
  gen_callee_62f78b_0024e660(entry, frame.f_13c);
  gen_callee_00f46b_00265d68(frame.f_13c);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3840);
  GT_STORE_P(frame.f_138 , entry);
  gen_callee_ee699f_0024eab0(frame.f_88, &frame.f_138);
  gen_callee_baca3d_0024f5a4(result6, frame.f_84, frame.f_88, 0xffffffff, 0xf);
  gen_callee_3403e7_002579ec(frame.f_88);
  gen_callee_00f46b_00265d68(frame.f_84);
  result7 = frame.f_44;
  if (frame.f_44 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493dcc);
  }
  gen_callee_dbfa2e_00265b3c(frame.f_8c, gen_arrs8_00493ed0);
  entry = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_7fecae_00265b3c(frame.f_144, gen_str_00493ed8);
  gen_callee_62f78b_0024e660(entry, frame.f_144);
  gen_callee_00f46b_00265d68(frame.f_144);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3ca8);
  GT_STORE_P(frame.f_140 , entry);
  gen_callee_ee699f_0024eab0(frame.f_90, &frame.f_140);
  gen_callee_baca3d_0024f5a4(result7, frame.f_8c, frame.f_90, 0xffffffff, 0x10);
  gen_callee_3403e7_002579ec(frame.f_90);
  gen_callee_00f46b_00265d68(frame.f_8c);
  result8 = frame.f_54;
  if (frame.f_54 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493dcc);
  }
  handle = gen_callee_583cf8_00257c20(0x44, 4);
  gen_callee_a0b87d_0025770c(handle, &frame.f_44, 10);
  GT_STORE_P(frame.f_148 , handle);
  gen_callee_ee699f_0024eab0(frame.f_94, &frame.f_148);
  gen_callee_dfd513_00382be8(result8, gen_str_00493ee0, frame.f_94, 0xffffffff, 0);
  gen_callee_3403e7_002579ec(frame.f_94);
  if (frame.f_54 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493dcc);
  }
  gen_callee_fe3773_00383108(frame.f_54, gen_str_00493ee8, gt_u32_from_ptr((const void *)gen_func_00002c44));
  gen_callee_5725f3_002579ec(&frame.f_44);
  gen_callee_1e0ba7_00382f3c(&frame.f_50, gen_str_00493ef0, 0x1e0);
  gen_callee_1e0ba7_00382f3c(&frame.f_44, gen_str_00493e7c, 0x18);
  result9 = frame.f_50;
  if (frame.f_50 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493dcc);
  }
  gen_callee_d8a189_00278e50(result9, &frame.f_44);
  result10 = frame.f_44;
  if (frame.f_44 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493dcc);
  }
  gen_callee_dbfa2e_00265b3c(frame.f_98, gen_arrs8_00493e88);
  entry = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_7fecae_00265b3c(frame.f_150, gen_str_00493e8c);
  gen_callee_62f78b_0024e660(entry, frame.f_150);
  gen_callee_00f46b_00265d68(frame.f_150);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3e20);
  GT_STORE_P(frame.f_14c , entry);
  gen_callee_ee699f_0024eab0(frame.f_9c, &frame.f_14c);
  gen_callee_baca3d_0024f5a4(result10, frame.f_98, frame.f_9c, 0xffffffff, 0);
  gen_callee_3403e7_002579ec(frame.f_9c);
  gen_callee_00f46b_00265d68(frame.f_98);
  result11 = frame.f_44;
  if (frame.f_44 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493dcc);
  }
  gen_callee_7fecae_00265b3c(frame.f_a0, gen_str_00493efc);
  entry = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_7fecae_00265b3c(frame.f_158, gen_str_00493e9c);
  gen_callee_62f78b_0024e660(entry, frame.f_158);
  gen_callee_00f46b_00265d68(frame.f_158);
  GT_STORE_P(entry->f_0 , gen_tbl_004b39b8);
  GT_STORE_P(frame.f_154 , entry);
  gen_callee_ee699f_0024eab0(frame.f_a4, &frame.f_154);
  gen_callee_baca3d_0024f5a4(result11, frame.f_a0, frame.f_a4, 0xffffffff, 8);
  gen_callee_3403e7_002579ec(frame.f_a4);
  gen_callee_00f46b_00265d68(frame.f_a0);
  result12 = frame.f_44;
  if (frame.f_44 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493dcc);
  }
  gen_callee_7fecae_00265b3c(frame.f_a8, gen_str_00493ea4);
  entry = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_7fecae_00265b3c(frame.f_160, gen_str_00493eac);
  gen_callee_62f78b_0024e660(entry, frame.f_160);
  gen_callee_00f46b_00265d68(frame.f_160);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3840);
  GT_STORE_P(frame.f_15c , entry);
  gen_callee_ee699f_0024eab0(frame.f_ac, &frame.f_15c);
  gen_callee_baca3d_0024f5a4(result12, frame.f_a8, frame.f_ac, 0xffffffff, 0xc);
  gen_callee_3403e7_002579ec(frame.f_ac);
  gen_callee_00f46b_00265d68(frame.f_a8);
  result13 = frame.f_44;
  if (frame.f_44 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493dcc);
  }
  gen_callee_7fecae_00265b3c(frame.f_b0, gen_str_00493eb4);
  entry = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_7fecae_00265b3c(frame.f_168, gen_str_00493eac);
  gen_callee_62f78b_0024e660(entry, frame.f_168);
  gen_callee_00f46b_00265d68(frame.f_168);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3840);
  GT_STORE_P(frame.f_164 , entry);
  gen_callee_ee699f_0024eab0(frame.f_b4, &frame.f_164);
  gen_callee_baca3d_0024f5a4(result13, frame.f_b0, frame.f_b4, 0xffffffff, 0xd);
  gen_callee_3403e7_002579ec(frame.f_b4);
  gen_callee_00f46b_00265d68(frame.f_b0);
  result14 = frame.f_44;
  if (frame.f_44 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493dcc);
  }
  gen_callee_7fecae_00265b3c(frame.f_b8, gen_str_00493ebc);
  entry = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_7fecae_00265b3c(frame.f_170, gen_str_00493eac);
  gen_callee_62f78b_0024e660(entry, frame.f_170);
  gen_callee_00f46b_00265d68(frame.f_170);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3840);
  GT_STORE_P(frame.f_16c , entry);
  gen_callee_ee699f_0024eab0(frame.f_bc, &frame.f_16c);
  gen_callee_baca3d_0024f5a4(result14, frame.f_b8, frame.f_bc, 0xffffffff, 0xe);
  gen_callee_3403e7_002579ec(frame.f_bc);
  gen_callee_00f46b_00265d68(frame.f_b8);
  result15 = frame.f_44;
  if (frame.f_44 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493dcc);
  }
  gen_callee_7fecae_00265b3c(frame.f_c0, gen_str_00493ec8);
  entry = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_7fecae_00265b3c(frame.f_178, gen_str_00493eac);
  gen_callee_62f78b_0024e660(entry, frame.f_178);
  gen_callee_00f46b_00265d68(frame.f_178);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3840);
  GT_STORE_P(frame.f_174 , entry);
  gen_callee_ee699f_0024eab0(frame.f_c4, &frame.f_174);
  gen_callee_baca3d_0024f5a4(result15, frame.f_c0, frame.f_c4, 0xffffffff, 0xf);
  gen_callee_3403e7_002579ec(frame.f_c4);
  gen_callee_00f46b_00265d68(frame.f_c0);
  if (frame.f_44 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493dcc);
  }
  gen_callee_dbfa2e_00265b3c(frame.f_c8, gen_arrs8_00493ed0);
  entry = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_7fecae_00265b3c(frame.f_180, gen_str_00493ed8);
  gen_callee_62f78b_0024e660(entry, frame.f_180);
  gen_callee_00f46b_00265d68(frame.f_180);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3ca8);
  GT_STORE_P(frame.f_17c , entry);
  gen_callee_ee699f_0024eab0(frame.f_cc, &frame.f_17c);
  gen_callee_bca531_0024f5a4(frame.f_44, frame.f_c8, frame.f_cc, 0xffffffff, 0x10);
  gen_callee_3403e7_002579ec(frame.f_cc);
  gen_callee_00f46b_00265d68(frame.f_c8);
  result16 = frame.f_50;
  if (frame.f_50 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493dcc);
  }
  handle2 = gen_callee_583cf8_00257c20(0x44, 4);
  gen_callee_a0b87d_0025770c(handle2, &frame.f_44, 10);
  GT_STORE_P(frame.f_184 , handle2);
  gen_callee_ee699f_0024eab0(frame.f_d0, &frame.f_184);
  gen_callee_dfd513_00382be8(result16, gen_str_00493ee0, frame.f_d0, 0xffffffff, 0);
  gen_callee_3403e7_002579ec(frame.f_d0);
  result17 = frame.f_50;
  if (frame.f_50 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493dcc);
  }
  handle3 = gen_callee_583cf8_00257c20(0x44, 4);
  gen_callee_a0b87d_0025770c(handle3, &frame.f_44, 10);
  GT_STORE_P(frame.f_188 , handle3);
  gen_callee_ee699f_0024eab0(frame.f_d4, &frame.f_188);
  gen_callee_dfd513_00382be8(result17, gen_str_00493f04, frame.f_d4, 0xffffffff, 0xf0);
  gen_callee_3403e7_002579ec(frame.f_d4);
  if (frame.f_50 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493dcc);
  }
  gen_callee_fe3773_00383108(frame.f_50, gen_str_00493ee8, gt_u32_from_ptr((const void *)gen_func_000028b0));
  gen_callee_5725f3_002579ec(&frame.f_44);
  gen_callee_1e0ba7_00382f3c(&frame.f_4c, gen_str_00493f14, 8);
  result18 = frame.f_4c;
  if (frame.f_4c == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493dcc);
  }
  gen_callee_7fecae_00265b3c(frame.f_d8, gen_str_00493f20);
  entry = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_7fecae_00265b3c(frame.f_190, gen_str_00493e9c);
  gen_callee_62f78b_0024e660(entry, frame.f_190);
  gen_callee_00f46b_00265d68(frame.f_190);
  GT_STORE_P(entry->f_0 , gen_tbl_004b39b8);
  GT_STORE_P(frame.f_18c , entry);
  gen_callee_ee699f_0024eab0(frame.f_dc, &frame.f_18c);
  gen_callee_baca3d_0024f5a4(result18, frame.f_d8, frame.f_dc, 0xffffffff, 0);
  gen_callee_3403e7_002579ec(frame.f_dc);
  gen_callee_00f46b_00265d68(frame.f_d8);
  result19 = frame.f_4c;
  if (frame.f_4c == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493dcc);
  }
  gen_callee_7fecae_00265b3c(frame.f_e0, gen_str_00493f28);
  entry = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_7fecae_00265b3c(frame.f_198, gen_str_00493e9c);
  gen_callee_62f78b_0024e660(entry, frame.f_198);
  gen_callee_00f46b_00265d68(frame.f_198);
  GT_STORE_P(entry->f_0 , gen_tbl_004b39b8);
  GT_STORE_P(frame.f_194 , entry);
  gen_callee_ee699f_0024eab0(frame.f_e4, &frame.f_194);
  gen_callee_baca3d_0024f5a4(result19, frame.f_e0, frame.f_e4, 0xffffffff, 4);
  gen_callee_3403e7_002579ec(frame.f_e4);
  gen_callee_00f46b_00265d68(frame.f_e0);
  if (frame.f_4c == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493dcc);
  }
  gen_callee_fe3773_00383108(frame.f_4c, gen_str_00493f34, gt_u32_from_ptr((const void *)gen_func_00002730));
  gen_callee_1e0ba7_00382f3c(&frame.f_48, gen_str_00493f40, 0xc);
  result20 = frame.f_48;
  if (frame.f_48 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493dcc);
  }
  gen_callee_dbfa2e_00265b3c(frame.f_e8, gen_arrs8_00493f4c);
  entry = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_7fecae_00265b3c(frame.f_1a0, gen_str_00493e9c);
  gen_callee_62f78b_0024e660(entry, frame.f_1a0);
  gen_callee_00f46b_00265d68(frame.f_1a0);
  GT_STORE_P(entry->f_0 , gen_tbl_004b39b8);
  GT_STORE_P(frame.f_19c , entry);
  gen_callee_ee699f_0024eab0(frame.f_ec, &frame.f_19c);
  gen_callee_baca3d_0024f5a4(result20, frame.f_e8, frame.f_ec, 0xffffffff, 0);
  gen_callee_3403e7_002579ec(frame.f_ec);
  gen_callee_00f46b_00265d68(frame.f_e8);
  result21 = frame.f_48;
  if (frame.f_48 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493dcc);
  }
  gen_callee_7fecae_00265b3c(frame.f_f0, gen_str_00493efc);
  entry = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_7fecae_00265b3c(frame.f_1a8, gen_str_00493e9c);
  gen_callee_62f78b_0024e660(entry, frame.f_1a8);
  gen_callee_00f46b_00265d68(frame.f_1a8);
  GT_STORE_P(entry->f_0 , gen_tbl_004b39b8);
  GT_STORE_P(frame.f_1a4 , entry);
  gen_callee_ee699f_0024eab0(frame.f_f4, &frame.f_1a4);
  gen_callee_baca3d_0024f5a4(result21, frame.f_f0, frame.f_f4, 0xffffffff, 0);
  gen_callee_3403e7_002579ec(frame.f_f4);
  gen_callee_00f46b_00265d68(frame.f_f0);
  if (frame.f_48 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493dcc);
  }
  gen_callee_7fecae_00265b3c(frame.f_f8, gen_str_00493f54);
  entry = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_7fecae_00265b3c(frame.f_1b0, gen_str_00493e9c);
  gen_callee_62f78b_0024e660(entry, frame.f_1b0);
  gen_callee_00f46b_00265d68(frame.f_1b0);
  GT_STORE_P(entry->f_0 , gen_tbl_004b39b8);
  GT_STORE_P(frame.f_1ac , entry);
  gen_callee_ee699f_0024eab0(frame.f_fc, &frame.f_1ac);
  gen_callee_bca531_0024f5a4(frame.f_48, frame.f_f8, frame.f_fc, 0xffffffff, 0);
  gen_callee_3403e7_002579ec(frame.f_fc);
  gen_callee_00f46b_00265d68(frame.f_f8);
  gen_callee_c120bb_000021d8(&frame.f_48);
  result22 = frame.f_58;
  if (frame.f_58 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493dcc);
  }
  handle4 = gen_callee_583cf8_00257c20(0x44, 4);
  gen_callee_a0b87d_0025770c(handle4, &frame.f_54, 0x5a);
  GT_STORE_P(frame.f_1b4 , handle4);
  gen_callee_ee699f_0024eab0(frame.f_100, &frame.f_1b4);
  gen_callee_dfd513_00382be8(result22, gen_str_00493e48, frame.f_100, 0xffffffff, 0);
  gen_callee_3403e7_002579ec(frame.f_100);
  result23 = frame.f_58;
  if (frame.f_58 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493dcc);
  }
  handle5 = gen_callee_583cf8_00257c20(0x44, 4);
  gen_callee_a0b87d_0025770c(handle5, &frame.f_50, 0x5a);
  GT_STORE_P(frame.f_1b8 , handle5);
  gen_callee_ee699f_0024eab0(frame.f_104, &frame.f_1b8);
  gen_callee_dfd513_00382be8(result23, gen_str_00493e54, frame.f_104, 0xffffffff, 0x5460);
  gen_callee_3403e7_002579ec(frame.f_104);
  result24 = frame.f_58;
  if (frame.f_58 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493dcc);
  }
  handle6 = gen_callee_583cf8_00257c20(0x44, 4);
  gen_callee_a0b87d_0025770c(handle6, &frame.f_4c, 0x66);
  GT_STORE_P(frame.f_1bc , handle6);
  gen_callee_ee699f_0024eab0(frame.f_108, &frame.f_1bc);
  gen_callee_dfd513_00382be8(result24, gen_str_00493f68, frame.f_108, 0xffffffff, 0xfd20);
  gen_callee_3403e7_002579ec(frame.f_108);
  result25 = frame.f_58;
  if (frame.f_58 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493dcc);
  }
  handle7 = gen_callee_583cf8_00257c20(0x44, 4);
  gen_callee_a0b87d_0025770c(handle7, &frame.f_48, 0x5a);
  GT_STORE_P(frame.f_1c0 , handle7);
  gen_callee_ee699f_0024eab0(frame.f_10c, &frame.f_1c0);
  gen_callee_dfd513_00382be8(result25, gen_str_00493de4, frame.f_10c, 0xffffffff, 0x10050);
  gen_callee_3403e7_002579ec(frame.f_10c);
  gen_callee_e852a3_000022d0(&frame.f_58);
  gen_data_004de8e4 = frame.f_58;
  state2 = GT_LOAD_P(GenObj_sg2_b1_GenObjNest_000032f8_1, frame.f_40)->f_0;
  if (state2 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493e68);
  }
  gen_callee_17e008_00382fb0(state2, gen_str_00493f74, gt_u32_from_ptr((const void *)gen_func_00001efc));
  state3 = GT_LOAD_P(GenObj_sg2_b1_GenObjNest_000032f8_1, frame.f_40)->f_0;
  if (state3 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493e68);
  }
  gen_callee_17e008_00382fb0(state3, gen_str_00493f8c, gt_u32_from_ptr((const void *)gen_func_00001fd0));
  state4 = GT_LOAD_P(GenObj_sg2_b1_GenObjNest_000032f8_1, frame.f_40)->f_0;
  if (state4 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493e68);
  }
  gen_callee_17e008_00382fb0(state4, gen_str_00493fa8, gt_u32_from_ptr((const void *)gen_func_00002384));
  gen_callee_5725f3_002579ec(&frame.f_48);
  gen_callee_5725f3_002579ec(&frame.f_4c);
  gen_callee_5725f3_002579ec(&frame.f_50);
  gen_callee_5725f3_002579ec(&frame.f_54);
  return gen_callee_5725f3_002579ec(&frame.f_58);
}
