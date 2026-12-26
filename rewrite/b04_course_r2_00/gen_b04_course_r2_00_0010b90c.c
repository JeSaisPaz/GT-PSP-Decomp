/* GT PSP EBOOT 0x0010b90c - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_0010b90c(float value, Arg1Object_c5dde6 *object2, void *value3, Arg3Object_9c24d7 *object4)
{
  s32 state;
  u32 word;
  u32 data_word;
  s32 status;
  state = GT_LOAD_FN(Vcall_0010b90c_1, GT_LOAD_P(Vtable_0010b90c_object4, object4->ptr_0)->ptr_6c)(object4, value3, object4, value);
  if (((state == 0) || ((status = GT_LOAD_FN(Vcall_0010b90c_1, GT_LOAD_P(Vtable_0010b90c_object4, object4->ptr_0)->ptr_7c)(object4, 0, 0, 0.0f), status != 0))) || (object2->s8_0 != '\0'))
  {
    data_word = 0;
    word = 0x41200000;
  }
  else
  {
    word = 0x3f000000;
    data_word = 0x3f800000;
    if (object2->s8_1 == '\0')
    {
      word = 0x3f800000;
      data_word = 0;
    }
  }
  object2->u32_24 = word;
  object2->u32_1c = data_word;
  object2->u32_20 = word;
  FUN_002b47b4(GenMulF(object2->f32_18, GenMulF(object2->f32_18, object2->f32_4)), value3);
  FUN_002b4bdc(value, ((void *) object2) + 8);
  FUN_f959_002b4bdc(value, &object2->f32_18);
  return;
}
