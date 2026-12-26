/* GT PSP EBOOT 0x00137824 - leaf helper */
#include "b04_course_04.h"
void gen_b04_course_04_00137824(float fvalue, Arg1Object_95bb0d *object2, u32 value3, u32 value4)
{
  u8 state;
  u8 status;
  LocalView_b04_course_04_00137824_ptr *object_ptr;
  float value_f;
  object_ptr = GT_LOAD_P(LocalView_b04_course_04_00137824_ptr, object2->ptr_8);
  status = object_ptr->u8_3;
  if ((status == '\x04') && (value3 == 0))
  {
    FUN_001556b0(object2->u32_0, object_ptr->u8_0);
    status = object_ptr->u8_3;
  }
  if ((status == '\x04') && (value3 < 2))
  {
    FUN_0015536c(object2->u32_0, object_ptr->u8_0);
  }
  if (value3 == 0)
  {
    value_f = GenDivF(fvalue, GT_LOAD_P(LocalView_b04_course_04_NestedView_00137824_1, object2->ptr_c)->f32_68);
  }
  else
  {
    value_f = fvalue;
    if (value3 == 1)
    {
      value_f = GenMulF(fvalue, 100.0f);
    }
  }
  if ((value3 != 0) || (gt_fpu_trunc_w(value_f) < 4))
  {
    if (value3 != 1)
    {
      state = object_ptr->u8_74a;
      goto label_1;
    }
    if (gt_fpu_trunc_w(value_f) < 0x28)
    {
      state = object_ptr->u8_74a;
      goto label_1;
    }
  }
  object_ptr->u8_74e = 0xd;
  state = object_ptr->u8_74a;
  label_1:
  if (state < 0xd)
  {
    FUN_001376ec(fvalue, object2, value3, value4);
  }

  fvalue = GenMulF(fvalue, 0.0001f);
  if (0.2f <= fvalue)
  {
    if (1.0f < fvalue)
    {
      fvalue = 1.0f;
    }
    if ((object_ptr->u8_74a == '\0') || (object_ptr->f32_744 <= fvalue))
    {
      object_ptr->u8_74a = 0x18;
      object_ptr->f32_744 = fvalue;
    }
  }
  return;
}
