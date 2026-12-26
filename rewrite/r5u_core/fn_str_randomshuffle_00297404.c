/* GT PSP EBOOT 0x00297404 - leaf helper */
#include "r5u_core.h"

void fn_str_randomshuffle_00297404(R5uObj_00297404_object *object)
{
  R5uFrame_00297404 frame;
  s32 state;
  R5uFp_00297404_ptr word;
  s32 state2;
  word = GT_LOAD_FN(R5uFp_00297404_ptr, GT_LOAD_P(R5uVt_00297404_object, object->f_0)->f_108);
  r5u_callee_00381eb8(&frame.f_3c, r5u_str_004ae428, frame.f_3f);
  (*word)(object, &frame.f_3c);
  if (((GT_LOAD_P(u8, frame.f_3c) + (-0xc)) != r5u_arru8_00570fd0) && ((state = r5u_callee_0035c804(GT_LOAD_P(u8, frame.f_3c) + (-4), 0xffffffff), state < 1)))
  {
    r5u_callee_0038142c(GT_LOAD_P(u8, frame.f_3c) + (-0xc), &frame.f_40);
  }
  state2 = r5u_callee_00272a94();
  if (state2 != 0)
  {
    r5u_callee_00257a08(state2);
  }
  if (object->f_38 != 0)
  {
    r5u_callee_00257930(object->f_38);
  }
  object->f_38 = state2;
  r5u_callee_0038450c(object, r5u_arru8_004f2f14, (u32) (__UINTPTR_TYPE__) r5u_func_002951ec);
  r5u_callee_00386004(object, r5u_arru8_004f2f24, (u32) (__UINTPTR_TYPE__) r5u_func_002971c4);
  r5u_callee_003838e8(object, r5u_arru8_004ae430, (u32) (__UINTPTR_TYPE__) r5u_func_0029705c, (u32) (__UINTPTR_TYPE__) r5u_func_0029705c);
  r5u_callee_00383108(object, r5u_str_004ae438, (u32) (__UINTPTR_TYPE__) r5u_func_0029705c);
  r5u_callee_00383108(object, r5u_str_004ae440, (u32) (__UINTPTR_TYPE__) r5u_func_00296994);
  r5u_callee_00383108(object, r5u_str_004ae448, (u32) (__UINTPTR_TYPE__) r5u_func_0029522c);
  GT_STORE_P(frame.f_20 , GT_LOAD_P(void, r5u_ptr_0048ba5c));
  frame.f_1c = r5u_data_0048ba60;
  r5u_callee_0042b948(object, r5u_arru8_004ae450, &frame.f_20);
  r5u_callee_00383108(object, r5u_arru8_004ae458, (u32) (__UINTPTR_TYPE__) r5u_func_00296a30);
  r5u_callee_00383108(object, r5u_arru8_004ae460, (u32) (__UINTPTR_TYPE__) r5u_func_002952ac);
  r5u_callee_00383108(object, r5u_arru8_004ae464, (u32) (__UINTPTR_TYPE__) r5u_func_00296310);
  r5u_callee_00383108(object, r5u_str_004ae46c, (u32) (__UINTPTR_TYPE__) r5u_func_0029609c);
  r5u_callee_00383108(object, r5u_arru8_004ae474, (u32) (__UINTPTR_TYPE__) r5u_func_00294f80);
  r5u_callee_00383108(object, r5u_arru8_004ae47c, (u32) (__UINTPTR_TYPE__) r5u_func_00295864);
  r5u_callee_00383108(object, r5u_str_004ae484, (u32) (__UINTPTR_TYPE__) r5u_func_00296b10);
  r5u_callee_00383108(object, r5u_str_004ae48c, (u32) (__UINTPTR_TYPE__) r5u_func_00296448);
  r5u_callee_00383108(object, r5u_arru8_004ae494, (u32) (__UINTPTR_TYPE__) r5u_func_00296c60);
  r5u_callee_00383108(object, r5u_str_004ae49c, (u32) (__UINTPTR_TYPE__) r5u_func_00295e1c);
  r5u_callee_00383108(object, r5u_str_004ae4a4, (u32) (__UINTPTR_TYPE__) r5u_func_00295698);
  frame.f_24 = r5u_data_0048ba58;
  GT_STORE_P(frame.f_28 , GT_LOAD_P(void, r5u_ptr_0048ba54));
  r5u_callee_0042b7ac(object, r5u_str_004ae4ac, &frame.f_28);
  r5u_callee_00383108(object, r5u_str_004ae4b4, (u32) (__UINTPTR_TYPE__) r5u_func_00295198);
  r5u_callee_0038951c(object, r5u_str_004ae4c4, (u32) (__UINTPTR_TYPE__) r5u_func_0029532c, 0);
  GT_STORE_P(frame.f_30 , GT_LOAD_P(void, r5u_ptr_0048ba4c));
  frame.f_2c = r5u_data_0048ba50;
  r5u_callee_0042b610(object, r5u_arru8_004f2fd0, &frame.f_30);
  GT_STORE_P(frame.f_38 , GT_LOAD_P(void, r5u_ptr_0048ba44));
  frame.f_34 = r5u_data_0048ba48;
  r5u_callee_0042b4b8(object, r5u_str_004ae4d8, &frame.f_38);
  return;
}
