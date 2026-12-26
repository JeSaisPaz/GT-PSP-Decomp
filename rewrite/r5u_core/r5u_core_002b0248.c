/* GT PSP EBOOT 0x002b0248 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002b0248(R5uObj_002b0248_object *object)
{
  R5uFrame_002b0248 frame;
  s32 state;
  R5uFp_002b0248_ptr word;
  void *handle;
  word = GT_LOAD_FN(R5uFp_002b0248_ptr, GT_LOAD_P(R5uVt_002b0248_object, object->f_0)->f_108);
  r5u_callee_00381eb8(frame.f_2c, r5u_str_004afda8, frame.f_2f);
  (*word)(object, frame.f_2c);
  if (((GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)) != r5u_arru8_00570fd0) && ((state = r5u_callee_0035c804(GT_LOAD_P(u8, frame.f_2c[0]) + (-4), 0xffffffff), state < 1)))
  {
    r5u_callee_0038142c(GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc), &frame.f_30);
  }
  handle = r5u_callee2_00272a94();
  if (handle != 0)
  {
    r5u_callee2_00257a08(handle);
  }
  if (GT_LOAD_P(void, object->f_38) != 0)
  {
    r5u_callee2_00257930(GT_LOAD_P(void, object->f_38));
  }
  GT_STORE_P(object->f_38 , handle);
  r5u_callee_0038450c(object, r5u_arru8_004f2f14, (u32) (__UINTPTR_TYPE__) r5u_func_002b0910);
  r5u_callee_00386004(object, r5u_arru8_004f2f24, (u32) (__UINTPTR_TYPE__) r5u_func_002b05b4);
  r5u_callee_00383108(object, r5u_str_004afdb0, (u32) (__UINTPTR_TYPE__) r5u_func_002b04c0);
  r5u_callee_00386004(object, r5u_arru8_004f2f34, (u32) (__UINTPTR_TYPE__) r5u_func_002b04c0);
  r5u_callee_00383108(object, r5u_str_004afdb8, (u32) (__UINTPTR_TYPE__) r5u_func_002b03b4);
  return r5u_callee_0038951c(object, r5u_arru8_004afdc0, (u32) (__UINTPTR_TYPE__) r5u_func_002b0000, 0);
}
