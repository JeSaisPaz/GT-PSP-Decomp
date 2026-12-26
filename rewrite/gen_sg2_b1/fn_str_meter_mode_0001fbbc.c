/* GT PSP EBOOT 0x0001fbbc - leaf helper */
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

void fn_str_meter_mode_0001fbbc(s32 *object)
{
  GenFrame_0001fbbc frame;
  void *handle;
  GenObj_sg2_b1_0001fbbc_ptr *entry;
  s32 result;
  void *handle2;
  void *handle3;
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
  s32 state;
  gen_callee_7fecae_00265b3c(frame.f_e0, gen_str_0049597c);
  handle = gen_callee_583cf8_00257c20(0x5c, 4);
  gen_callee_424cfd_00250f3c(handle, frame.f_e0, 0x14c);
  GT_STORE_P(frame.f_dc , handle);
  gen_callee_2ac166_0024eab0(frame.f_38, &frame.f_dc);
  gen_callee_00f46b_00265d68(frame.f_e0);
  result = frame.f_38[0];
  if (frame.f_38[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_3c, gen_str_00495994);
  entry = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_7fecae_00265b3c(frame.f_e8, gen_str_00495748);
  gen_callee_62f78b_0024e660(entry, frame.f_e8);
  gen_callee_00f46b_00265d68(frame.f_e8);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3f98);
  GT_STORE_P(frame.f_e4 , entry);
  gen_callee_ee699f_0024eab0(frame.f_40, &frame.f_e4);
  gen_callee_baca3d_0024f5a4(result, frame.f_3c, frame.f_40, 0xffffffff, 0);
  gen_callee_3403e7_002579ec(frame.f_40);
  gen_callee_00f46b_00265d68(frame.f_3c);
  result2 = frame.f_38[0];
  if (frame.f_38[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_44, gen_str_004959a0);
  entry = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_7fecae_00265b3c(frame.f_f0, gen_str_0049577c);
  gen_callee_62f78b_0024e660(entry, frame.f_f0);
  gen_callee_00f46b_00265d68(frame.f_f0);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3840);
  GT_STORE_P(frame.f_ec , entry);
  gen_callee_ee699f_0024eab0(frame.f_48, &frame.f_ec);
  gen_callee_baca3d_0024f5a4(result2, frame.f_44, frame.f_48, 0xffffffff, 2);
  gen_callee_3403e7_002579ec(frame.f_48);
  gen_callee_00f46b_00265d68(frame.f_44);
  result3 = frame.f_38[0];
  if (frame.f_38[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_4c, gen_str_004959ac);
  entry = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_7fecae_00265b3c(frame.f_f8, gen_str_0049577c);
  gen_callee_62f78b_0024e660(entry, frame.f_f8);
  gen_callee_00f46b_00265d68(frame.f_f8);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3840);
  GT_STORE_P(frame.f_f4 , entry);
  gen_callee_ee699f_0024eab0(frame.f_50, &frame.f_f4);
  gen_callee_baca3d_0024f5a4(result3, frame.f_4c, frame.f_50, 0xffffffff, 3);
  gen_callee_3403e7_002579ec(frame.f_50);
  gen_callee_00f46b_00265d68(frame.f_4c);
  result4 = frame.f_38[0];
  if (frame.f_38[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_54, gen_str_004959c0);
  entry = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_7fecae_00265b3c(frame.f_100, gen_str_0049577c);
  gen_callee_62f78b_0024e660(entry, frame.f_100);
  gen_callee_00f46b_00265d68(frame.f_100);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3840);
  GT_STORE_P(frame.f_fc , entry);
  gen_callee_ee699f_0024eab0(frame.f_58, &frame.f_fc);
  gen_callee_baca3d_0024f5a4(result4, frame.f_54, frame.f_58, 0xffffffff, 0x140);
  gen_callee_3403e7_002579ec(frame.f_58);
  gen_callee_00f46b_00265d68(frame.f_54);
  result5 = frame.f_38[0];
  if (frame.f_38[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_5c, gen_str_004959c8);
  entry = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_7fecae_00265b3c(frame.f_108, gen_str_0049577c);
  gen_callee_62f78b_0024e660(entry, frame.f_108);
  gen_callee_00f46b_00265d68(frame.f_108);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3840);
  GT_STORE_P(frame.f_104 , entry);
  gen_callee_ee699f_0024eab0(frame.f_60, &frame.f_104);
  gen_callee_baca3d_0024f5a4(result5, frame.f_5c, frame.f_60, 0xffffffff, 0x145);
  gen_callee_3403e7_002579ec(frame.f_60);
  gen_callee_00f46b_00265d68(frame.f_5c);
  result6 = frame.f_38[0];
  if (frame.f_38[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_64, gen_str_004959dc);
  gen_callee_d94f18_003881e4(frame.f_68);
  gen_callee_baca3d_0024f5a4(result6, frame.f_64, frame.f_68, 0xffffffff, 0x8c);
  gen_callee_3403e7_002579ec(frame.f_68);
  gen_callee_00f46b_00265d68(frame.f_64);
  result7 = frame.f_38[0];
  if (frame.f_38[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_6c, gen_str_004959f0);
  gen_callee_d94f18_003881e4(frame.f_70);
  gen_callee_baca3d_0024f5a4(result7, frame.f_6c, frame.f_70, 0xffffffff, 0x90);
  gen_callee_3403e7_002579ec(frame.f_70);
  gen_callee_00f46b_00265d68(frame.f_6c);
  result8 = frame.f_38[0];
  if (frame.f_38[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_74, gen_str_00495a08);
  gen_callee_d94f18_003881e4(frame.f_78);
  gen_callee_baca3d_0024f5a4(result8, frame.f_74, frame.f_78, 0xffffffff, 0x94);
  gen_callee_3403e7_002579ec(frame.f_78);
  gen_callee_00f46b_00265d68(frame.f_74);
  result9 = frame.f_38[0];
  if (frame.f_38[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_7c, gen_str_00495a1c);
  gen_callee_d94f18_003881e4(frame.f_80);
  gen_callee_baca3d_0024f5a4(result9, frame.f_7c, frame.f_80, 0xffffffff, 0x98);
  gen_callee_3403e7_002579ec(frame.f_80);
  gen_callee_00f46b_00265d68(frame.f_7c);
  result10 = frame.f_38[0];
  if (frame.f_38[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_84, gen_str_00495a34);
  gen_callee_d94f18_003881e4(frame.f_88);
  gen_callee_baca3d_0024f5a4(result10, frame.f_84, frame.f_88, 0xffffffff, 0x9c);
  gen_callee_3403e7_002579ec(frame.f_88);
  gen_callee_00f46b_00265d68(frame.f_84);
  result11 = frame.f_38[0];
  if (frame.f_38[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_8c, gen_str_00495a48);
  gen_callee_d94f18_003881e4(frame.f_90);
  gen_callee_baca3d_0024f5a4(result11, frame.f_8c, frame.f_90, 0xffffffff, 0xa0);
  gen_callee_3403e7_002579ec(frame.f_90);
  gen_callee_00f46b_00265d68(frame.f_8c);
  result12 = frame.f_38[0];
  if (frame.f_38[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_94, gen_str_00495a5c);
  gen_callee_d94f18_003881e4(frame.f_98);
  gen_callee_baca3d_0024f5a4(result12, frame.f_94, frame.f_98, 0xffffffff, 0xa4);
  gen_callee_3403e7_002579ec(frame.f_98);
  gen_callee_00f46b_00265d68(frame.f_94);
  result13 = frame.f_38[0];
  if (frame.f_38[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_9c, gen_str_00495a70);
  gen_callee_d94f18_003881e4(frame.f_a0);
  gen_callee_baca3d_0024f5a4(result13, frame.f_9c, frame.f_a0, 0xffffffff, 0xa8);
  gen_callee_3403e7_002579ec(frame.f_a0);
  gen_callee_00f46b_00265d68(frame.f_9c);
  result14 = frame.f_38[0];
  if (frame.f_38[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_a4, gen_str_00495a84);
  gen_callee_d94f18_003881e4(frame.f_a8);
  gen_callee_baca3d_0024f5a4(result14, frame.f_a4, frame.f_a8, 0xffffffff, 0xac);
  gen_callee_3403e7_002579ec(frame.f_a8);
  gen_callee_00f46b_00265d68(frame.f_a4);
  result15 = frame.f_38[0];
  if (frame.f_38[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_ac, gen_str_00495a98);
  gen_callee_d94f18_003881e4(frame.f_b0);
  gen_callee_baca3d_0024f5a4(result15, frame.f_ac, frame.f_b0, 0xffffffff, 0xb4);
  gen_callee_3403e7_002579ec(frame.f_b0);
  gen_callee_00f46b_00265d68(frame.f_ac);
  result16 = frame.f_38[0];
  if (frame.f_38[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_b4, gen_str_00495aac);
  entry = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_7fecae_00265b3c(frame.f_110, gen_str_00495730);
  gen_callee_62f78b_0024e660(entry, frame.f_110);
  gen_callee_00f46b_00265d68(frame.f_110);
  GT_STORE_P(entry->f_0 , gen_tbl_004b4110);
  GT_STORE_P(frame.f_10c , entry);
  gen_callee_ee699f_0024eab0(frame.f_b8, &frame.f_10c);
  gen_callee_baca3d_0024f5a4(result16, frame.f_b4, frame.f_b8, 0xffffffff, 0xb0);
  gen_callee_3403e7_002579ec(frame.f_b8);
  gen_callee_00f46b_00265d68(frame.f_b4);
  result17 = frame.f_38[0];
  if (frame.f_38[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_bc, gen_str_00495ac8);
  entry = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_7fecae_00265b3c(frame.f_118, gen_str_00495748);
  gen_callee_62f78b_0024e660(entry, frame.f_118);
  gen_callee_00f46b_00265d68(frame.f_118);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3f98);
  GT_STORE_P(frame.f_114 , entry);
  gen_callee_ee699f_0024eab0(frame.f_c0, &frame.f_114);
  gen_callee_baca3d_0024f5a4(result17, frame.f_bc, frame.f_c0, 0xffffffff, 0x108);
  gen_callee_3403e7_002579ec(frame.f_c0);
  gen_callee_00f46b_00265d68(frame.f_bc);
  result18 = frame.f_38[0];
  if (frame.f_38[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_c4, gen_str_00495ad8);
  gen_callee_d94f18_003881e4(frame.f_cc);
  handle2 = gen_callee_583cf8_00257c20(0x44, 4);
  gen_callee_a0b87d_0025770c(handle2, frame.f_cc, 10);
  GT_STORE_P(frame.f_11c , handle2);
  gen_callee_ee699f_0024eab0(frame.f_c8, &frame.f_11c);
  gen_callee_baca3d_0024f5a4(result18, frame.f_c4, frame.f_c8, 0xffffffff, 0xb8);
  gen_callee_3403e7_002579ec(frame.f_c8);
  gen_callee_3403e7_002579ec(frame.f_cc);
  gen_callee_00f46b_00265d68(frame.f_c4);
  result19 = frame.f_38[0];
  if (frame.f_38[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049571c);
  }
  gen_callee_7fecae_00265b3c(frame.f_d0, gen_str_00495aec);
  gen_callee_d94f18_003881e4(frame.f_d8);
  handle3 = gen_callee_583cf8_00257c20(0x44, 4);
  gen_callee_a0b87d_0025770c(handle3, frame.f_d8, 10);
  GT_STORE_P(frame.f_120 , handle3);
  gen_callee_ee699f_0024eab0(frame.f_d4, &frame.f_120);
  gen_callee_baca3d_0024f5a4(result19, frame.f_d0, frame.f_d4, 0xffffffff, 0xe0);
  gen_callee_3403e7_002579ec(frame.f_d4);
  gen_callee_3403e7_002579ec(frame.f_d8);
  gen_callee_00f46b_00265d68(frame.f_d0);
  state = *object;
  if (state == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00495738);
  }
  gen_callee_d8a189_00278e50(state, frame.f_38);
  gen_data_004deb10 = frame.f_38[0];
  gen_callee_5725f3_002579ec(frame.f_38);
  return;
}
