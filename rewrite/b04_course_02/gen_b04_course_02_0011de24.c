/* GT PSP EBOOT 0x0011de24 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_0011de24(Arg0Object_3084b2 *value, Arg1Object_270077 *value2)
{
  u8 state;
  LocalView_b04_course_02_0011de24_ptr *object_ptr;
  LocalView_b04_course_02_0011de24_tmp *item_ptr;
  u8 status;
  s32 mode;
  object_ptr = FUN_001220ec(GT_LOAD_P(LocalView_b04_course_02_0011de24_tmp, value->ptr_8));
  state = value->u8_c;
  value->u8_c = 0;
  FUN_1eba_0034a648(((void *) value2) + 0x100);
  item_ptr = (void *) GT_LOAD_FN(Vcall_0011de24_1, GT_LOAD_P(Vtable_0011de24_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, 2);
  if (item_ptr == 0)
  {
    item_ptr = (void *) GT_LOAD_FN(Vcall_0011de24_1, GT_LOAD_P(Vtable_0011de24_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, 4);
    if (item_ptr == 0)
    {
      status = value->u8_c;
      goto label_1;
    }
    item_ptr = GT_LOAD_P(LocalView_b04_course_02_0011de24_tmp, value->ptr_8);
  }
  else
  {
    item_ptr = GT_LOAD_P(LocalView_b04_course_02_0011de24_tmp, value->ptr_8);
  }
  mode = item_ptr->s32_1fc;
  if (mode == 7)
  {
    FUN_0011ddac(item_ptr, 8);
  }
  else
  {
    if (mode == 0x1a)
    {
      FUN_0011ddac(item_ptr, 0);
    }
    else
      if (mode == 5)
    {
      FUN_0011ddac(item_ptr, 9);
      goto label_2;
    }
    FUN_650c_0034b3b0(3.1415927410125732f, ((void *) value2) + 0x100);
    FUN_650c_0034b3b0(3.1415927410125732f, value2);
  }
  label_2:
  value->u8_c = 1;

  status = value->u8_c;
  label_1:
  if (status != state)
  {
    value2->u8_b0 = 1;
    status = value->u8_c;
  }

  if (status != '\0')
  {
    GT_LOAD_P(LocalView_b04_course_02_0011de24_tmp, value->ptr_8)->u8_24c = 1;
  }
  return;
}
