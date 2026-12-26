/* GT PSP EBOOT 0x00114370 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_00114370(Arg0Object_6eee7e *value, s32 value2, u32 *object3)
{
  s32 state;
  s32 status;
  gen_data_004d9d68 = GenBitsF32(0x3c88ab86);
  if (object3 != 0)
  {
    gen_data_004d9d68 = GenBitsF32(*object3);
  }
  gen_u8_004ee8ac = 0;
  state = FUN_000d5cc4(value2);
  if (state != 0)
  {
    gen_u8_004ee8ac = 1;
  }
  status = FUN_000d0c9c(gt_ptr_from_u32(value2 + 4));
  if (status != 0)
  {
    FUN_00113b60(value, value2);
  }
  if (((u8) GT_LOAD_P(LocalView_b04_course_02_NestedView_00114370_1, value->ptr_8)->s8_2180) == '\0')
  {
    return;
  }
  FUN_00124a80(GT_LOAD_P(LocalView_b04_course_02_NestedView_00114370_1, value->ptr_8), value2, object3);
  return;
}
