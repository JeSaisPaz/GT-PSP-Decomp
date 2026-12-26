/* GT PSP EBOOT 0x002ab9c8 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002ab9c8(R5uObj_002ab9c8_object *object)
{
  R5uFrame_002ab9c8 frame;
  s32 state;
  R5uFp_002ab9c8_ptr word;
  void *handle;
  word = GT_LOAD_FN(R5uFp_002ab9c8_ptr, GT_LOAD_P(R5uVt_002ab9c8_object, object->f_0)->f_108);
  r5u_callee_00381eb8(&frame.f_3c, r5u_arru8_004afa60, frame.f_3f);
  (*word)(object, &frame.f_3c);
  if (((GT_LOAD_P(u8, frame.f_3c) + (-0xc)) != r5u_arru8_00570fd0) && ((state = r5u_callee_0035c804(GT_LOAD_P(u8, frame.f_3c) + (-4), 0xffffffff), state < 1)))
  {
    r5u_callee_0038142c(GT_LOAD_P(u8, frame.f_3c) + (-0xc), &frame.f_40);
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
  frame.f_1c = r5u_data_0048bff8;
  GT_STORE_P(frame.f_20 , GT_LOAD_P(void, r5u_ptr_0048bff4));
  frame.f_24 = r5u_data_0048bff0;
  GT_STORE_P(frame.f_28 , GT_LOAD_P(void, r5u_ptr_0048bfec));
  GT_STORE_P(object->f_38 , handle);
  r5u_callee_00432f84(object, r5u_arru8_004afa68, &frame.f_20, &frame.f_28);
  GT_STORE_P(frame.f_30 , GT_LOAD_P(void, r5u_ptr_0048bfe4));
  frame.f_2c = r5u_data_0048bfe8;
  GT_STORE_P(frame.f_38 , GT_LOAD_P(void, r5u_ptr_0048bfdc));
  frame.f_34 = r5u_data_0048bfe0;
  r5u_callee_00432e08(object, r5u_arru8_004afa70, &frame.f_30, &frame.f_38);
  r5u_callee_004221d8(object, r5u_arru8_004f2fc0, r5u_code_002ab4f4);
  r5u_callee_004221d8(object, r5u_arru8_004f2f9c, r5u_code_002ab4fc);
  return r5u_callee_004221d8(object, r5u_arru8_004f2fc4, r5u_code_002ab504);
}
