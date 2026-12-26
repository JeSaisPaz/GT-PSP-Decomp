/* GT PSP EBOOT 0x0001e3a4 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_ststring_0001e3a4(s32 *object)
{
  GenFrame_0001e3a4 frame;
  void *handle;
  GenObj_front_0001e3a4_ptr *entry;
  s32 result;
  s32 result2;
  s32 result3;
  s32 result4;
  s32 result5;
  s32 result6;
  s32 result7;
  s32 state;
  gen_callee_00265b3c(frame.f_78, gen_str_00495750);
  handle = gen_callee_00257c20(0x5c, 4);
  gen_callee_00250f3c(handle, frame.f_78, 0xa8);
  GT_STORE_P(frame.f_74 , handle);
  gen_callee2_0024eab0(frame.f_38, &frame.f_74);
  gen_callee_00265d68(frame.f_78);
  result = frame.f_38[0];
  if (frame.f_38[0] == 0)
  {
    gen_callee_00257b7c(gen_str_0049571c);
  }
  gen_callee2_00265b3c(frame.f_3c, gen_arrs8_00495760);
  entry = gen_callee_00257c20(0x3c, 4);
  gen_callee_00265b3c(frame.f_80, gen_str_00495768);
  gen_callee_0024e660(entry, frame.f_80);
  gen_callee_00265d68(frame.f_80);
  GT_STORE_P(entry->f_0 , gen_tbl_004b4288);
  entry->f_38 = 0x10;
  GT_STORE_P(frame.f_7c , entry);
  gen_callee_0024eab0(frame.f_40, &frame.f_7c);
  gen_callee_0024f5a4(result, frame.f_3c, frame.f_40, 0xffffffff, 0);
  gen_callee2_002579ec(frame.f_40);
  gen_callee_00265d68(frame.f_3c);
  result2 = frame.f_38[0];
  if (frame.f_38[0] == 0)
  {
    gen_callee_00257b7c(gen_str_0049571c);
  }
  gen_callee_00265b3c(frame.f_44, gen_str_00495774);
  entry = gen_callee_00257c20(0x38, 4);
  gen_callee_00265b3c(frame.f_88, gen_str_0049577c);
  gen_callee_0024e660(entry, frame.f_88);
  gen_callee_00265d68(frame.f_88);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3840);
  GT_STORE_P(frame.f_84 , entry);
  gen_callee_0024eab0(frame.f_48, &frame.f_84);
  gen_callee_0024f5a4(result2, frame.f_44, frame.f_48, 0xffffffff, 0x11);
  gen_callee2_002579ec(frame.f_48);
  gen_callee_00265d68(frame.f_44);
  result3 = frame.f_38[0];
  if (frame.f_38[0] == 0)
  {
    gen_callee_00257b7c(gen_str_0049571c);
  }
  gen_callee_00265b3c(frame.f_4c, gen_str_00495784);
  entry = gen_callee_00257c20(0x38, 4);
  gen_callee_00265b3c(frame.f_90, gen_str_0049577c);
  gen_callee_0024e660(entry, frame.f_90);
  gen_callee_00265d68(frame.f_90);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3840);
  GT_STORE_P(frame.f_8c , entry);
  gen_callee_0024eab0(frame.f_50, &frame.f_8c);
  gen_callee_0024f5a4(result3, frame.f_4c, frame.f_50, 0xffffffff, 0x12);
  gen_callee2_002579ec(frame.f_50);
  gen_callee_00265d68(frame.f_4c);
  result4 = frame.f_38[0];
  if (frame.f_38[0] == 0)
  {
    gen_callee_00257b7c(gen_str_0049571c);
  }
  gen_callee_00265b3c(frame.f_54, gen_str_00495790);
  entry = gen_callee_00257c20(0x38, 4);
  gen_callee_00265b3c(frame.f_98, gen_str_0049577c);
  gen_callee_0024e660(entry, frame.f_98);
  gen_callee_00265d68(frame.f_98);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3840);
  GT_STORE_P(frame.f_94 , entry);
  gen_callee_0024eab0(frame.f_58, &frame.f_94);
  gen_callee_0024f5a4(result4, frame.f_54, frame.f_58, 0xffffffff, 0x13);
  gen_callee2_002579ec(frame.f_58);
  gen_callee_00265d68(frame.f_54);
  result5 = frame.f_38[0];
  if (frame.f_38[0] == 0)
  {
    gen_callee_00257b7c(gen_str_0049571c);
  }
  gen_callee2_00265b3c(frame.f_5c, gen_arrs8_00495798);
  entry = gen_callee_00257c20(0x38, 4);
  gen_callee_00265b3c(frame.f_a0, gen_str_00495748);
  gen_callee_0024e660(entry, frame.f_a0);
  gen_callee_00265d68(frame.f_a0);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3f98);
  GT_STORE_P(frame.f_9c , entry);
  gen_callee_0024eab0(frame.f_60, &frame.f_9c);
  gen_callee_0024f5a4(result5, frame.f_5c, frame.f_60, 0xffffffff, 0x14);
  gen_callee2_002579ec(frame.f_60);
  gen_callee_00265d68(frame.f_5c);
  result6 = frame.f_38[0];
  if (frame.f_38[0] == 0)
  {
    gen_callee_00257b7c(gen_str_0049571c);
  }
  gen_callee_00265b3c(frame.f_64, gen_str_004957a0);
  entry = gen_callee_00257c20(0x38, 4);
  gen_callee_00265b3c(frame.f_a8, gen_str_004957a8);
  gen_callee_0024e660(entry, frame.f_a8);
  gen_callee_00265d68(frame.f_a8);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3e20);
  GT_STORE_P(frame.f_a4 , entry);
  gen_callee_0024eab0(frame.f_68, &frame.f_a4);
  gen_callee_0024f5a4(result6, frame.f_64, frame.f_68, 0xffffffff, 0x20);
  gen_callee2_002579ec(frame.f_68);
  gen_callee_00265d68(frame.f_64);
  result7 = frame.f_38[0];
  if (frame.f_38[0] == 0)
  {
    gen_callee_00257b7c(gen_str_0049571c);
  }
  gen_callee_00265b3c(frame.f_6c, gen_str_004957b0);
  entry = gen_callee_00257c20(0x38, 4);
  gen_callee_00265b3c(frame.f_b0, gen_str_00495748);
  gen_callee_0024e660(entry, frame.f_b0);
  gen_callee_00265d68(frame.f_b0);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3f98);
  GT_STORE_P(frame.f_ac , entry);
  gen_callee_0024eab0(frame.f_70, &frame.f_ac);
  gen_callee_0024f5a4(result7, frame.f_6c, frame.f_70, 0x10, 0x28);
  gen_callee2_002579ec(frame.f_70);
  gen_callee_00265d68(frame.f_6c);
  state = *object;
  if (state == 0)
  {
    gen_callee_00257b7c(gen_str_00495738);
  }
  gen_callee_00278e50(state, frame.f_38);
  gen_data_004deb18 = frame.f_38[0];
  return gen_callee_002579ec(frame.f_38);
}
