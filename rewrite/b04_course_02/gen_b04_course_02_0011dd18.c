/* GT PSP EBOOT 0x0011dd18 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_0011dd18(Arg0Object_502830 *value)
{
  LocalView_b04_course_02_0011dd18_ptr *object_ptr;
  s32 state;
  s32 status;
  object_ptr = FUN_001220ec(GT_LOAD_P(LocalView_b04_course_02_0011dd18_ptr, value->ptr_8));
  state = GT_LOAD_FN(Vcall_0011dd18_1, GT_LOAD_P(Vtable_0011dd18_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, 8);
  if (state != 0)
  {
    FUN_0011dca0(GT_LOAD_P(LocalView_b04_course_02_0011dd18_ptr, value->ptr_8), 10);
    GT_LOAD_P(LocalView_b04_course_02_0011dd18_ptr, value->ptr_8)->u8_24d = 1;
  }
  status = GT_LOAD_FN(Vcall_0011dd18_1, GT_LOAD_P(Vtable_0011dd18_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, 0x10);
  if (status != 0)
  {
    FUN_0011dca0(GT_LOAD_P(LocalView_b04_course_02_0011dd18_ptr, value->ptr_8), 0xb);
    GT_LOAD_P(LocalView_b04_course_02_0011dd18_ptr, value->ptr_8)->u8_24d = 1;
  }
  return;
}
