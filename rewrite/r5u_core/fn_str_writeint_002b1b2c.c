/* GT PSP EBOOT 0x002b1b2c - leaf helper */
#include "r5u_core.h"

u32 fn_str_writeint_002b1b2c(R5uObj_002b1b2c_object *object)
{
  R5uFrame_002b1b2c frame;
  s32 state;
  R5uFp_002b1b2c_ptr word;
  s32 state2;
  word = GT_LOAD_FN(R5uFp_002b1b2c_ptr, GT_LOAD_P(R5uVt_002b1b2c_object, object->f_0)->f_108);
  r5u_callee_00381eb8(&frame.f_7c, r5u_str_004aff4c, frame.f_7f);
  (*word)(object, &frame.f_7c);
  if (((GT_LOAD_P(u8, frame.f_7c) + (-0xc)) != r5u_arru8_00570fd0) && ((state = r5u_callee_0035c804(GT_LOAD_P(u8, frame.f_7c) + (-4), 0xffffffff), state < 1)))
  {
    r5u_callee_0038142c(GT_LOAD_P(u8, frame.f_7c) + (-0xc), &frame.f_80);
  }
  state2 = r5u_callee_0026c1b8();
  if (state2 != 0)
  {
    r5u_callee_00257a08(state2);
  }
  if (object->f_38 != 0)
  {
    r5u_callee_00257930(object->f_38);
  }
  object->f_38 = state2;
  r5u_callee_0038450c(object, r5u_arru8_004f2f14, (u32) (__UINTPTR_TYPE__) r5u_func_002b1a68);
  r5u_callee_00386004(object, r5u_arru8_004f2f24, (u32) (__UINTPTR_TYPE__) r5u_data_002b18d8);
  GT_STORE_P(frame.f_20 , GT_LOAD_P(void, r5u_ptr_0048c3c4));
  frame.f_1c = r5u_data_0048c3c8;
  r5u_callee_00435ab0(object, r5u_str_004aff5c, &frame.f_20);
  GT_STORE_P(frame.f_28 , GT_LOAD_P(void, r5u_ptr_0048c3bc));
  frame.f_24 = r5u_data_0048c3c0;
  r5u_callee_00435914(object, r5u_str_004aff68, &frame.f_28);
  GT_STORE_P(frame.f_30 , GT_LOAD_P(void, r5u_ptr_0048c3b4));
  frame.f_2c = r5u_data_0048c3b8;
  r5u_callee_00435778(object, r5u_str_004aff74, &frame.f_30);
  GT_STORE_P(frame.f_38 , GT_LOAD_P(void, r5u_ptr_0048c3ac));
  frame.f_34 = r5u_data_0048c3b0;
  r5u_callee_004355dc(object, r5u_str_004aff80, &frame.f_38);
  GT_STORE_P(frame.f_40 , GT_LOAD_P(void, r5u_ptr_0048c3a4));
  frame.f_3c = r5u_data_0048c3a8;
  r5u_callee_00435440(object, r5u_str_004aff8c, &frame.f_40);
  GT_STORE_P(frame.f_48 , GT_LOAD_P(void, r5u_ptr_0048c39c));
  frame.f_44 = r5u_data_0048c3a0;
  r5u_callee_004352a4(object, r5u_str_004aff98, &frame.f_48);
  GT_STORE_P(frame.f_50 , GT_LOAD_P(void, r5u_ptr_0048c394));
  frame.f_4c = r5u_data_0048c398;
  r5u_callee_00435108(object, r5u_str_004affa4, &frame.f_50);
  GT_STORE_P(frame.f_58 , GT_LOAD_P(void, r5u_ptr_0048c38c));
  frame.f_54 = r5u_data_0048c390;
  r5u_callee_00434f6c(object, r5u_str_004affb0, &frame.f_58);
  GT_STORE_P(frame.f_60 , GT_LOAD_P(void, r5u_ptr_0048c384));
  frame.f_5c = r5u_data_0048c388;
  r5u_callee_00434dd0(object, r5u_str_004affbc, &frame.f_60);
  GT_STORE_P(frame.f_68 , GT_LOAD_P(void, r5u_ptr_0048c37c));
  frame.f_64 = r5u_data_0048c380;
  r5u_callee_00434c34(object, r5u_str_004affc8, &frame.f_68);
  GT_STORE_P(frame.f_70 , GT_LOAD_P(void, r5u_ptr_0048c374));
  frame.f_6c = r5u_data_0048c378;
  r5u_callee_00434a98(object, r5u_str_004affd4, &frame.f_70);
  GT_STORE_P(frame.f_78 , GT_LOAD_P(void, r5u_ptr_0048c36c));
  frame.f_74 = r5u_data_0048c370;
  r5u_callee_004348fc(object, r5u_str_004affe0, &frame.f_78);
  return r5u_callee_003838e8(object, r5u_str_004afff0, (u32) (__UINTPTR_TYPE__) r5u_data_002b17e4, (u32) (__UINTPTR_TYPE__) r5u_data_002b17e4);
}
