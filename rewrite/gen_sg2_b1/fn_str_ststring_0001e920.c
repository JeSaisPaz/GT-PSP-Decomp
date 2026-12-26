/* GT PSP EBOOT 0x0001e920 - leaf helper */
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

void fn_str_ststring_0001e920(s32 *object)
{
  GenFrame_0001e920 frame;
  void *handle;
  GenObj_sg2_b1_0001e920_ptr *entry;
  s32 result;
  void *handle2;
  void *handle3;
  void *handle4;
  void *handle5;
  void *handle6;
  void *handle7;
  void *handle8;
  void *handle9;
  void *handle10;
  void *handle11;
  void *handle12;
  void *handle13;
  void *handle14;
  void *handle15;
  void *handle16;
  void *handle17;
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
  s32 state;
  GT_STORE_P(frame.f_40 , (void *) object);
  gen_callee_7fecae_00265b3c(frame.f_160, gen_str_004957c0);
  handle = gen_callee_583cf8_00257c20(0x5c, 4);
  gen_callee_424cfd_00250f3c(handle, frame.f_160, 0x26d0);
  GT_STORE_P(frame.f_15c , handle);
  gen_callee_2ac166_0024eab0(frame.f_50, &frame.f_15c);
  gen_callee_00f46b_00265d68(frame.f_160);
  result = frame.f_50[0];
  if (frame.f_50[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_54, gen_str_004957d8);
  entry = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_7fecae_00265b3c(frame.f_168, gen_str_0049577c);
  gen_callee_62f78b_0024e660(entry, frame.f_168);
  gen_callee_00f46b_00265d68(frame.f_168);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3840);
  GT_STORE_P(frame.f_164 , entry);
  gen_callee_ee699f_0024eab0(frame.f_5c, &frame.f_164);
  handle2 = gen_callee_583cf8_00257c20(0x44, 4);
  gen_callee_a0b87d_0025770c(handle2, frame.f_5c, 4);
  GT_STORE_P(frame.f_16c , handle2);
  gen_callee_ee699f_0024eab0(frame.f_58, &frame.f_16c);
  gen_callee_baca3d_0024f5a4(result, frame.f_54, frame.f_58, 0xffffffff, 0);
  gen_callee_3403e7_002579ec(frame.f_58);
  gen_callee_3403e7_002579ec(frame.f_5c);
  gen_callee_00f46b_00265d68(frame.f_54);
  result2 = frame.f_50[0];
  if (frame.f_50[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_dbfa2e_00265b3c(frame.f_60, gen_arrs8_00495798);
  gen_callee_7ba914_0038825c(frame.f_64);
  gen_callee_baca3d_0024f5a4(result2, frame.f_60, frame.f_64, 4, 0x4f8);
  gen_callee_3403e7_002579ec(frame.f_64);
  gen_callee_00f46b_00265d68(frame.f_60);
  result3 = frame.f_50[0];
  if (frame.f_50[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_68, gen_str_004957e4);
  gen_callee_7ba914_0038825c(frame.f_6c);
  gen_callee_baca3d_0024f5a4(result3, frame.f_68, frame.f_6c, 4, 0x4f0);
  gen_callee_3403e7_002579ec(frame.f_6c);
  gen_callee_00f46b_00265d68(frame.f_68);
  result4 = frame.f_50[0];
  if (frame.f_50[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_70, gen_str_004957f0);
  gen_callee_7ba914_0038825c(frame.f_74);
  gen_callee_baca3d_0024f5a4(result4, frame.f_70, frame.f_74, 4, 0x4e8);
  gen_callee_3403e7_002579ec(frame.f_74);
  gen_callee_00f46b_00265d68(frame.f_70);
  result5 = frame.f_50[0];
  if (frame.f_50[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_78, gen_str_004957fc);
  gen_callee_7ba914_0038825c(frame.f_7c);
  gen_callee_baca3d_0024f5a4(result5, frame.f_78, frame.f_7c, 4, 0x500);
  gen_callee_3403e7_002579ec(frame.f_7c);
  gen_callee_00f46b_00265d68(frame.f_78);
  result6 = frame.f_50[0];
  if (frame.f_50[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_80, gen_str_0049580c);
  gen_callee_7ba914_0038825c(frame.f_84);
  gen_callee_baca3d_0024f5a4(result6, frame.f_80, frame.f_84, 4, 0x508);
  gen_callee_3403e7_002579ec(frame.f_84);
  gen_callee_00f46b_00265d68(frame.f_80);
  result7 = frame.f_50[0];
  if (frame.f_50[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_88, gen_str_0049581c);
  gen_callee_7ba914_0038825c(frame.f_8c);
  gen_callee_baca3d_0024f5a4(result7, frame.f_88, frame.f_8c, 4, 0x510);
  gen_callee_3403e7_002579ec(frame.f_8c);
  gen_callee_00f46b_00265d68(frame.f_88);
  result8 = frame.f_50[0];
  if (frame.f_50[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_90, gen_str_0049582c);
  entry = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_7fecae_00265b3c(frame.f_174, gen_str_0049583c);
  gen_callee_62f78b_0024e660(entry, frame.f_174);
  gen_callee_00f46b_00265d68(frame.f_174);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3b30);
  GT_STORE_P(frame.f_170 , entry);
  gen_callee_ee699f_0024eab0(frame.f_94, &frame.f_170);
  gen_callee_baca3d_0024f5a4(result8, frame.f_90, frame.f_94, 4, 0x568);
  gen_callee_3403e7_002579ec(frame.f_94);
  gen_callee_00f46b_00265d68(frame.f_90);
  result9 = frame.f_50[0];
  if (frame.f_50[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_98, gen_str_00495844);
  entry = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_7fecae_00265b3c(frame.f_17c, gen_str_004957a8);
  gen_callee_62f78b_0024e660(entry, frame.f_17c);
  gen_callee_00f46b_00265d68(frame.f_17c);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3e20);
  GT_STORE_P(frame.f_178 , entry);
  gen_callee_ee699f_0024eab0(frame.f_9c, &frame.f_178);
  gen_callee_baca3d_0024f5a4(result9, frame.f_98, frame.f_9c, 4, 0x518);
  gen_callee_3403e7_002579ec(frame.f_9c);
  gen_callee_00f46b_00265d68(frame.f_98);
  result10 = frame.f_50[0];
  if (frame.f_50[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_a0, gen_str_00495858);
  entry = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_7fecae_00265b3c(frame.f_184, gen_str_004957a8);
  gen_callee_62f78b_0024e660(entry, frame.f_184);
  gen_callee_00f46b_00265d68(frame.f_184);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3e20);
  GT_STORE_P(frame.f_180 , entry);
  gen_callee_ee699f_0024eab0(frame.f_a4, &frame.f_180);
  gen_callee_baca3d_0024f5a4(result10, frame.f_a0, frame.f_a4, 4, 0x538);
  gen_callee_3403e7_002579ec(frame.f_a4);
  gen_callee_00f46b_00265d68(frame.f_a0);
  result11 = frame.f_50[0];
  if (frame.f_50[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_a8, gen_str_00495868);
  gen_callee_7ba914_0038825c(frame.f_b0);
  handle3 = gen_callee_583cf8_00257c20(0x44, 4);
  gen_callee_a0b87d_0025770c(handle3, frame.f_b0, 0x10);
  GT_STORE_P(frame.f_188 , handle3);
  gen_callee_ee699f_0024eab0(frame.f_ac, &frame.f_188);
  gen_callee_baca3d_0024f5a4(result11, frame.f_a8, frame.f_ac, 4, 0x368);
  gen_callee_3403e7_002579ec(frame.f_ac);
  gen_callee_3403e7_002579ec(frame.f_b0);
  gen_callee_00f46b_00265d68(frame.f_a8);
  result12 = frame.f_50[0];
  if (frame.f_50[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_b4, gen_str_0049587c);
  gen_callee_7ba914_0038825c(frame.f_bc);
  handle4 = gen_callee_583cf8_00257c20(0x44, 4);
  gen_callee_a0b87d_0025770c(handle4, frame.f_bc, 0x10);
  GT_STORE_P(frame.f_18c , handle4);
  gen_callee_ee699f_0024eab0(frame.f_b8, &frame.f_18c);
  gen_callee_baca3d_0024f5a4(result12, frame.f_b4, frame.f_b8, 4, 1000);
  gen_callee_3403e7_002579ec(frame.f_b8);
  gen_callee_3403e7_002579ec(frame.f_bc);
  gen_callee_00f46b_00265d68(frame.f_b4);
  result13 = frame.f_50[0];
  if (frame.f_50[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_c0, gen_str_00495894);
  gen_callee_7ba914_0038825c(frame.f_c8);
  handle5 = gen_callee_583cf8_00257c20(0x44, 4);
  gen_callee_a0b87d_0025770c(handle5, frame.f_c8, 0x10);
  GT_STORE_P(frame.f_190 , handle5);
  gen_callee_ee699f_0024eab0(frame.f_c4, &frame.f_190);
  gen_callee_baca3d_0024f5a4(result13, frame.f_c0, frame.f_c4, 4, 0x468);
  gen_callee_3403e7_002579ec(frame.f_c4);
  gen_callee_3403e7_002579ec(frame.f_c8);
  gen_callee_00f46b_00265d68(frame.f_c0);
  result14 = frame.f_50[0];
  if (frame.f_50[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_cc, gen_str_004958a8);
  entry = gen_callee_583cf8_00257c20(0x3c, 4);
  gen_callee_7fecae_00265b3c(frame.f_198, gen_str_00495768);
  gen_callee_62f78b_0024e660(entry, frame.f_198);
  gen_callee_00f46b_00265d68(frame.f_198);
  entry->f_38 = 4;
  GT_STORE_P(entry->f_0 , gen_tbl_004b4288);
  GT_STORE_P(frame.f_194 , entry);
  gen_callee_ee699f_0024eab0(frame.f_d0, &frame.f_194);
  gen_callee_baca3d_0024f5a4(result14, frame.f_cc, frame.f_d0, 4, 0x578);
  gen_callee_3403e7_002579ec(frame.f_d0);
  gen_callee_00f46b_00265d68(frame.f_cc);
  result15 = frame.f_50[0];
  if (frame.f_50[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_d4, gen_str_004958b8);
  entry = gen_callee_583cf8_00257c20(0x3c, 4);
  gen_callee_7fecae_00265b3c(frame.f_1a0, gen_str_00495768);
  gen_callee_62f78b_0024e660(entry, frame.f_1a0);
  gen_callee_00f46b_00265d68(frame.f_1a0);
  entry->f_38 = 0x80;
  GT_STORE_P(entry->f_0 , gen_tbl_004b4288);
  GT_STORE_P(frame.f_19c , entry);
  gen_callee_ee699f_0024eab0(frame.f_d8, &frame.f_19c);
  gen_callee_baca3d_0024f5a4(result15, frame.f_d4, frame.f_d8, 4, 0x588);
  gen_callee_3403e7_002579ec(frame.f_d8);
  gen_callee_00f46b_00265d68(frame.f_d4);
  result16 = frame.f_50[0];
  if (frame.f_50[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_dc, gen_str_004958c8);
  entry = gen_callee_583cf8_00257c20(0x3c, 4);
  gen_callee_7fecae_00265b3c(frame.f_1a8, gen_str_00495768);
  gen_callee_62f78b_0024e660(entry, frame.f_1a8);
  gen_callee_00f46b_00265d68(frame.f_1a8);
  entry->f_38 = 0x20;
  GT_STORE_P(entry->f_0 , gen_tbl_004b4288);
  GT_STORE_P(frame.f_1a4 , entry);
  gen_callee_ee699f_0024eab0(frame.f_e4, &frame.f_1a4);
  handle6 = gen_callee_583cf8_00257c20(0x44, 4);
  gen_callee_a0b87d_0025770c(handle6, frame.f_e4, 4);
  GT_STORE_P(frame.f_1ac , handle6);
  gen_callee_ee699f_0024eab0(frame.f_e0, &frame.f_1ac);
  gen_callee_baca3d_0024f5a4(result16, frame.f_dc, frame.f_e0, 0xffffffff, 0xa08);
  gen_callee_3403e7_002579ec(frame.f_e0);
  gen_callee_3403e7_002579ec(frame.f_e4);
  gen_callee_00f46b_00265d68(frame.f_dc);
  result17 = frame.f_50[0];
  if (frame.f_50[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_e8, gen_str_004958dc);
  entry = gen_callee_583cf8_00257c20(0x3c, 4);
  gen_callee_7fecae_00265b3c(frame.f_1b4, gen_str_00495768);
  gen_callee_62f78b_0024e660(entry, frame.f_1b4);
  gen_callee_00f46b_00265d68(frame.f_1b4);
  entry->f_38 = 0x20;
  GT_STORE_P(entry->f_0 , gen_tbl_004b4288);
  GT_STORE_P(frame.f_1b0 , entry);
  gen_callee_ee699f_0024eab0(frame.f_f0, &frame.f_1b0);
  handle7 = gen_callee_583cf8_00257c20(0x44, 4);
  gen_callee_a0b87d_0025770c(handle7, frame.f_f0, 4);
  GT_STORE_P(frame.f_1b8 , handle7);
  gen_callee_ee699f_0024eab0(frame.f_ec, &frame.f_1b8);
  gen_callee_baca3d_0024f5a4(result17, frame.f_e8, frame.f_ec, 0xffffffff, 0x988);
  gen_callee_3403e7_002579ec(frame.f_ec);
  gen_callee_3403e7_002579ec(frame.f_f0);
  gen_callee_00f46b_00265d68(frame.f_e8);
  result18 = frame.f_50[0];
  if (frame.f_50[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_f4, gen_str_004958ec);
  entry = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_7fecae_00265b3c(frame.f_1c0, gen_str_0049583c);
  gen_callee_62f78b_0024e660(entry, frame.f_1c0);
  gen_callee_00f46b_00265d68(frame.f_1c0);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3b30);
  GT_STORE_P(frame.f_1bc , entry);
  gen_callee_ee699f_0024eab0(frame.f_f8, &frame.f_1bc);
  gen_callee_baca3d_0024f5a4(result18, frame.f_f4, frame.f_f8, 4, 0x18);
  gen_callee_3403e7_002579ec(frame.f_f8);
  gen_callee_00f46b_00265d68(frame.f_f4);
  result19 = frame.f_50[0];
  if (frame.f_50[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_fc, gen_str_00495900);
  entry = gen_callee_583cf8_00257c20(0x3c, 4);
  gen_callee_7fecae_00265b3c(frame.f_1c8, gen_str_00495768);
  gen_callee_62f78b_0024e660(entry, frame.f_1c8);
  gen_callee_00f46b_00265d68(frame.f_1c8);
  entry->f_38 = 0x20;
  GT_STORE_P(entry->f_0 , gen_tbl_004b4288);
  GT_STORE_P(frame.f_1c4 , entry);
  gen_callee_ee699f_0024eab0(frame.f_104, &frame.f_1c4);
  handle8 = gen_callee_583cf8_00257c20(0x44, 4);
  gen_callee_a0b87d_0025770c(handle8, frame.f_104, 4);
  GT_STORE_P(frame.f_1cc , handle8);
  gen_callee_ee699f_0024eab0(frame.f_100, &frame.f_1cc);
  gen_callee_baca3d_0024f5a4(result19, frame.f_fc, frame.f_100, 0xffffffff, 0x788);
  gen_callee_3403e7_002579ec(frame.f_100);
  gen_callee_3403e7_002579ec(frame.f_104);
  gen_callee_00f46b_00265d68(frame.f_fc);
  result20 = frame.f_50[0];
  if (frame.f_50[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_108, gen_str_0049590c);
  entry = gen_callee_583cf8_00257c20(0x3c, 4);
  gen_callee_7fecae_00265b3c(frame.f_1d4, gen_str_00495768);
  gen_callee_62f78b_0024e660(entry, frame.f_1d4);
  gen_callee_00f46b_00265d68(frame.f_1d4);
  entry->f_38 = 0x20;
  GT_STORE_P(entry->f_0 , gen_tbl_004b4288);
  GT_STORE_P(frame.f_1d0 , entry);
  gen_callee_ee699f_0024eab0(frame.f_110, &frame.f_1d0);
  handle9 = gen_callee_583cf8_00257c20(0x44, 4);
  gen_callee_a0b87d_0025770c(handle9, frame.f_110, 4);
  GT_STORE_P(frame.f_1d8 , handle9);
  gen_callee_ee699f_0024eab0(frame.f_10c, &frame.f_1d8);
  gen_callee_baca3d_0024f5a4(result20, frame.f_108, frame.f_10c, 0xffffffff, 0x808);
  gen_callee_3403e7_002579ec(frame.f_10c);
  gen_callee_3403e7_002579ec(frame.f_110);
  gen_callee_00f46b_00265d68(frame.f_108);
  result21 = frame.f_50[0];
  if (frame.f_50[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_114, gen_str_00495920);
  entry = gen_callee_583cf8_00257c20(0x3c, 4);
  gen_callee_7fecae_00265b3c(frame.f_1e0, gen_str_00495768);
  gen_callee_62f78b_0024e660(entry, frame.f_1e0);
  gen_callee_00f46b_00265d68(frame.f_1e0);
  entry->f_38 = 0x20;
  GT_STORE_P(entry->f_0 , gen_tbl_004b4288);
  GT_STORE_P(frame.f_1dc , entry);
  gen_callee_ee699f_0024eab0(frame.f_11c, &frame.f_1dc);
  handle10 = gen_callee_583cf8_00257c20(0x44, 4);
  gen_callee_a0b87d_0025770c(handle10, frame.f_11c, 4);
  GT_STORE_P(frame.f_1e4 , handle10);
  gen_callee_ee699f_0024eab0(frame.f_118, &frame.f_1e4);
  gen_callee_baca3d_0024f5a4(result21, frame.f_114, frame.f_118, 0xffffffff, 0x908);
  gen_callee_3403e7_002579ec(frame.f_118);
  gen_callee_3403e7_002579ec(frame.f_11c);
  gen_callee_00f46b_00265d68(frame.f_114);
  result22 = frame.f_50[0];
  if (frame.f_50[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_120, gen_str_00495930);
  entry = gen_callee_583cf8_00257c20(0x3c, 4);
  gen_callee_7fecae_00265b3c(frame.f_1ec, gen_str_00495768);
  gen_callee_62f78b_0024e660(entry, frame.f_1ec);
  gen_callee_00f46b_00265d68(frame.f_1ec);
  entry->f_38 = 0x20;
  GT_STORE_P(entry->f_0 , gen_tbl_004b4288);
  GT_STORE_P(frame.f_1e8 , entry);
  gen_callee_ee699f_0024eab0(frame.f_128, &frame.f_1e8);
  handle11 = gen_callee_583cf8_00257c20(0x44, 4);
  gen_callee_a0b87d_0025770c(handle11, frame.f_128, 4);
  GT_STORE_P(frame.f_1f0 , handle11);
  gen_callee_ee699f_0024eab0(frame.f_124, &frame.f_1f0);
  gen_callee_baca3d_0024f5a4(result22, frame.f_120, frame.f_124, 0xffffffff, 0x888);
  gen_callee_3403e7_002579ec(frame.f_124);
  gen_callee_3403e7_002579ec(frame.f_128);
  gen_callee_00f46b_00265d68(frame.f_120);
  result23 = frame.f_50[0];
  if (frame.f_50[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_12c, gen_str_00495940);
  entry = gen_callee_583cf8_00257c20(0x3c, 4);
  gen_callee_7fecae_00265b3c(frame.f_1f8, gen_str_00495768);
  gen_callee_62f78b_0024e660(entry, frame.f_1f8);
  gen_callee_00f46b_00265d68(frame.f_1f8);
  entry->f_38 = 0x20;
  GT_STORE_P(entry->f_0 , gen_tbl_004b4288);
  GT_STORE_P(frame.f_1f4 , entry);
  gen_callee_ee699f_0024eab0(frame.f_138, &frame.f_1f4);
  handle12 = gen_callee_583cf8_00257c20(0x44, 4);
  gen_callee_a0b87d_0025770c(handle12, frame.f_138, 0x10);
  GT_STORE_P(frame.f_1fc , handle12);
  gen_callee_ee699f_0024eab0(frame.f_134, &frame.f_1fc);
  handle13 = gen_callee_583cf8_00257c20(0x44, 4);
  gen_callee_a0b87d_0025770c(handle13, frame.f_134, 4);
  GT_STORE_P(frame.f_200 , handle13);
  gen_callee_ee699f_0024eab0(frame.f_130, &frame.f_200);
  gen_callee_baca3d_0024f5a4(result23, frame.f_12c, frame.f_130, 0xffffffff, 0x1288);
  gen_callee_3403e7_002579ec(frame.f_130);
  gen_callee_3403e7_002579ec(frame.f_134);
  gen_callee_3403e7_002579ec(frame.f_138);
  gen_callee_00f46b_00265d68(frame.f_12c);
  result24 = frame.f_50[0];
  if (frame.f_50[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_13c, gen_str_00495954);
  entry = gen_callee_583cf8_00257c20(0x3c, 4);
  gen_callee_7fecae_00265b3c(frame.f_208, gen_str_00495768);
  gen_callee_62f78b_0024e660(entry, frame.f_208);
  gen_callee_00f46b_00265d68(frame.f_208);
  entry->f_38 = 0x20;
  GT_STORE_P(entry->f_0 , gen_tbl_004b4288);
  GT_STORE_P(frame.f_204 , entry);
  gen_callee_ee699f_0024eab0(frame.f_148, &frame.f_204);
  handle14 = gen_callee_583cf8_00257c20(0x44, 4);
  gen_callee_a0b87d_0025770c(handle14, frame.f_148, 0x10);
  GT_STORE_P(frame.f_20c , handle14);
  gen_callee_ee699f_0024eab0(frame.f_144, &frame.f_20c);
  handle15 = gen_callee_583cf8_00257c20(0x44, 4);
  gen_callee_a0b87d_0025770c(handle15, frame.f_144, 4);
  GT_STORE_P(frame.f_210 , handle15);
  gen_callee_ee699f_0024eab0(frame.f_140, &frame.f_210);
  gen_callee_baca3d_0024f5a4(result24, frame.f_13c, frame.f_140, 0xffffffff, 0x1a88);
  gen_callee_3403e7_002579ec(frame.f_140);
  gen_callee_3403e7_002579ec(frame.f_144);
  gen_callee_3403e7_002579ec(frame.f_148);
  gen_callee_00f46b_00265d68(frame.f_13c);
  result25 = frame.f_50[0];
  if (frame.f_50[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_14c, gen_str_00495968);
  entry = gen_callee_583cf8_00257c20(0x3c, 4);
  gen_callee_7fecae_00265b3c(frame.f_218, gen_str_00495768);
  gen_callee_62f78b_0024e660(entry, frame.f_218);
  gen_callee_00f46b_00265d68(frame.f_218);
  entry->f_38 = 0x20;
  GT_STORE_P(entry->f_0 , gen_tbl_004b4288);
  GT_STORE_P(frame.f_214 , entry);
  gen_callee_ee699f_0024eab0(frame.f_158, &frame.f_214);
  handle16 = gen_callee_583cf8_00257c20(0x44, 4);
  gen_callee_a0b87d_0025770c(handle16, frame.f_158, 0x10);
  GT_STORE_P(frame.f_21c , handle16);
  gen_callee_ee699f_0024eab0(frame.f_154, &frame.f_21c);
  handle17 = gen_callee_583cf8_00257c20(0x44, 4);
  gen_callee_a0b87d_0025770c(handle17, frame.f_154, 4);
  GT_STORE_P(frame.f_220 , handle17);
  gen_callee_ee699f_0024eab0(frame.f_150, &frame.f_220);
  gen_callee_baca3d_0024f5a4(result25, frame.f_14c, frame.f_150, 0xffffffff, 0xa88);
  gen_callee_3403e7_002579ec(frame.f_150);
  gen_callee_3403e7_002579ec(frame.f_154);
  gen_callee_3403e7_002579ec(frame.f_158);
  gen_callee_00f46b_00265d68(frame.f_14c);
  state = GT_LOAD_P(GenObj_sg2_b1_GenObjNest_0001e920_1, frame.f_40)->f_0;
  if (state == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00495738);
  }
  gen_callee_d8a189_00278e50(state, frame.f_50);
  gen_data_004deb14 = frame.f_50[0];
  gen_callee_5725f3_002579ec(frame.f_50);
  return;
}
