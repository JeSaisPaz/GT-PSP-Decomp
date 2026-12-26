/* GT PSP EBOOT 0x002b2654 - leaf helper */
#include "r5u_core.h"

u32 fn_str_readbyte_002b2654(R5uObj_002b2654_object *object)
{
  R5uFrame_002b2654 frame;
  s32 state;
  R5uFp_002b2654_ptr word;
  s32 state2;
  word = GT_LOAD_FN(R5uFp_002b2654_ptr, GT_LOAD_P(R5uVt_002b2654_object, object->f_0)->f_108);
  r5u_callee_00381eb8(&frame.f_6c, r5u_str_004b00b4, frame.f_6f);
  (*word)(object, &frame.f_6c);
  if (((GT_LOAD_P(u8, frame.f_6c) + (-0xc)) != r5u_arru8_00570fd0) && ((state = r5u_callee_0035c804(GT_LOAD_P(u8, frame.f_6c) + (-4), 0xffffffff), state < 1)))
  {
    r5u_callee_0038142c(GT_LOAD_P(u8, frame.f_6c) + (-0xc), &frame.f_70);
  }
  state2 = r5u_callee2_0026cc44();
  if (state2 != 0)
  {
    r5u_callee_00257a08(state2);
  }
  if (object->f_38 != 0)
  {
    r5u_callee_00257930(object->f_38);
  }
  object->f_38 = state2;
  r5u_callee_0038450c(object, r5u_arru8_004f2f14, (u32) (__UINTPTR_TYPE__) r5u_func_002b23ac);
  r5u_callee_00386004(object, r5u_arru8_004f2f24, (u32) (__UINTPTR_TYPE__) r5u_data_002b221c);
  r5u_callee_00383108(object, r5u_str_004b00c4, (u32) (__UINTPTR_TYPE__) r5u_data_002b2564);
  GT_STORE_P(frame.f_18 , GT_LOAD_P(void, r5u_ptr_0048c4a0));
  frame.f_14 = r5u_data_0048c4a4;
  r5u_callee_00437a48(object, r5u_str_004b00d0, &frame.f_18);
  GT_STORE_P(frame.f_20 , GT_LOAD_P(void, r5u_ptr_0048c498));
  frame.f_1c = r5u_data_0048c49c;
  r5u_callee_004378ac(object, r5u_str_004b00dc, &frame.f_20);
  GT_STORE_P(frame.f_28 , GT_LOAD_P(void, r5u_ptr_0048c490));
  frame.f_24 = r5u_data_0048c494;
  r5u_callee_00437710(object, r5u_str_004b00e8, &frame.f_28);
  GT_STORE_P(frame.f_30 , GT_LOAD_P(void, r5u_ptr_0048c488));
  frame.f_2c = r5u_data_0048c48c;
  r5u_callee_00437574(object, r5u_str_004b00f0, &frame.f_30);
  GT_STORE_P(frame.f_38 , GT_LOAD_P(void, r5u_ptr_0048c480));
  frame.f_34 = r5u_data_0048c484;
  r5u_callee_004373d8(object, r5u_str_004b00fc, &frame.f_38);
  GT_STORE_P(frame.f_40 , GT_LOAD_P(void, r5u_ptr_0048c478));
  frame.f_3c = r5u_data_0048c47c;
  r5u_callee_0043723c(object, r5u_str_004b0108, &frame.f_40);
  GT_STORE_P(frame.f_48 , GT_LOAD_P(void, r5u_ptr_0048c470));
  frame.f_44 = r5u_data_0048c474;
  r5u_callee_004370a0(object, r5u_str_004b0114, &frame.f_48);
  GT_STORE_P(frame.f_50 , GT_LOAD_P(void, r5u_ptr_0048c468));
  frame.f_4c = r5u_data_0048c46c;
  r5u_callee_00436f04(object, r5u_str_004b0120, &frame.f_50);
  GT_STORE_P(frame.f_58 , GT_LOAD_P(void, r5u_ptr_0048c460));
  frame.f_54 = r5u_data_0048c464;
  r5u_callee_00436d68(object, r5u_str_004b012c, &frame.f_58);
  GT_STORE_P(frame.f_60 , GT_LOAD_P(void, r5u_ptr_0048c458));
  frame.f_5c = r5u_data_0048c45c;
  r5u_callee_00436bcc(object, r5u_str_004b0138, &frame.f_60);
  GT_STORE_P(frame.f_68 , GT_LOAD_P(void, r5u_ptr_0048c450));
  frame.f_64 = r5u_data_0048c454;
  r5u_callee_00436a30(object, r5u_str_004b0144, &frame.f_68);
  return r5u_callee_003838e8(object, r5u_str_004b0154, (u32) (__UINTPTR_TYPE__) r5u_data_002b2414, (u32) (__UINTPTR_TYPE__) r5u_data_002b2414);
}
