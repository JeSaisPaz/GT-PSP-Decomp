/* GT PSP EBOOT 0x00030670 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_rear_tire_00030670(s32 *object)
{
  GenFrame_00030670 frame;
  void *handle;
  GenObj_front02_00030670_ptr *entry;
  s32 result;
  s32 result2;
  s32 result3;
  s32 result4;
  s32 result5;
  s32 state;
  gen_callee_00265b3c(frame.f_68, gen_str_00497490);
  handle = gen_callee_00257c20(0x5c, 4);
  gen_callee_00250f3c(handle, frame.f_68, 8);
  GT_STORE_P(frame.f_64 , handle);
  gen_callee_0024eab0(frame.f_38, &frame.f_64);
  gen_callee_00265d68(frame.f_68);
  result = frame.f_38[0];
  if (frame.f_38[0] == 0)
  {
    gen_callee_00257b7c(gen_str_004971d4);
  }
  gen_callee_00265b3c(frame.f_3c, gen_str_0049749c);
  entry = gen_callee_00257c20(0x38, 4);
  gen_callee_00265b3c(frame.f_70, gen_str_004974a8);
  gen_callee_0024e660(entry, frame.f_70);
  gen_callee_00265d68(frame.f_70);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3840);
  GT_STORE_P(frame.f_6c , entry);
  gen_callee2_0024eab0(frame.f_40, &frame.f_6c);
  gen_callee_0024f5a4(result, frame.f_3c, frame.f_40, 0xffffffff, 1);
  gen_callee_002579ec(frame.f_40);
  gen_callee_00265d68(frame.f_3c);
  result2 = frame.f_38[0];
  if (frame.f_38[0] == 0)
  {
    gen_callee_00257b7c(gen_str_004971d4);
  }
  gen_callee_00265b3c(frame.f_44, gen_str_004974b0);
  entry = gen_callee_00257c20(0x38, 4);
  gen_callee_00265b3c(frame.f_78, gen_str_004974a8);
  gen_callee_0024e660(entry, frame.f_78);
  gen_callee_00265d68(frame.f_78);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3840);
  GT_STORE_P(frame.f_74 , entry);
  gen_callee2_0024eab0(frame.f_48, &frame.f_74);
  gen_callee_0024f5a4(result2, frame.f_44, frame.f_48, 0xffffffff, 2);
  gen_callee_002579ec(frame.f_48);
  gen_callee_00265d68(frame.f_44);
  result3 = frame.f_38[0];
  if (frame.f_38[0] == 0)
  {
    gen_callee_00257b7c(gen_str_004971d4);
  }
  gen_callee_00265b3c(frame.f_4c, gen_str_004974bc);
  entry = gen_callee_00257c20(0x38, 4);
  gen_callee_00265b3c(frame.f_80, gen_str_004974a8);
  gen_callee_0024e660(entry, frame.f_80);
  gen_callee_00265d68(frame.f_80);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3840);
  GT_STORE_P(frame.f_7c , entry);
  gen_callee2_0024eab0(frame.f_50, &frame.f_7c);
  gen_callee_0024f5a4(result3, frame.f_4c, frame.f_50, 0xffffffff, 3);
  gen_callee_002579ec(frame.f_50);
  gen_callee_00265d68(frame.f_4c);
  result4 = frame.f_38[0];
  if (frame.f_38[0] == 0)
  {
    gen_callee_00257b7c(gen_str_004971d4);
  }
  gen_callee_00265b3c(frame.f_54, gen_str_004974cc);
  entry = gen_callee_00257c20(0x38, 4);
  gen_callee_00265b3c(frame.f_88, gen_str_004974e0);
  gen_callee_0024e660(entry, frame.f_88);
  gen_callee_00265d68(frame.f_88);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3f98);
  GT_STORE_P(frame.f_84 , entry);
  gen_callee2_0024eab0(frame.f_58, &frame.f_84);
  gen_callee_0024f5a4(result4, frame.f_54, frame.f_58, 0xffffffff, 4);
  gen_callee_002579ec(frame.f_58);
  gen_callee_00265d68(frame.f_54);
  result5 = frame.f_38[0];
  if (frame.f_38[0] == 0)
  {
    gen_callee_00257b7c(gen_str_004971d4);
  }
  gen_callee_00265b3c(frame.f_5c, gen_str_004974e8);
  entry = gen_callee_00257c20(0x38, 4);
  gen_callee_00265b3c(frame.f_90, gen_str_004974e0);
  gen_callee_0024e660(entry, frame.f_90);
  gen_callee_00265d68(frame.f_90);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3f98);
  GT_STORE_P(frame.f_8c , entry);
  gen_callee2_0024eab0(frame.f_60, &frame.f_8c);
  gen_callee_0024f5a4(result5, frame.f_5c, frame.f_60, 0xffffffff, 6);
  gen_callee_002579ec(frame.f_60);
  gen_callee_00265d68(frame.f_5c);
  state = *object;
  if (state == 0)
  {
    gen_callee_00257b7c(gen_str_004974f8);
  }
  gen_callee_00278e50(state, frame.f_38);
  gen_data_004deb90 = frame.f_38[0];
  gen_callee2_002579ec(frame.f_38);
  return;
}
