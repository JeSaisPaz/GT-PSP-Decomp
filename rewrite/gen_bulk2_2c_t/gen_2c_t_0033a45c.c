/* GT PSP EBOOT 0x0033a45c - leaf helper */
#include "gen_bulk2_2c_t.h"

void gen_2c_t_0033a45c(GenObj_2c_t_arg0_4c72f7 *object, u16 value2, void *value3, void *value4, u32 value5, u32 value6, u8 value7, u8 value8, u16 value9, u8 value10, u16 value11, u32 value12)
{
  void *handle;
  void *handle2;
  gen_callee_0033a280(object);
  object->f_0 = value2;
  object->f_8 = value10;
  object->f_c = value5;
  handle = gen_callee_00328b18(value12, value5, 0x10);
  GT_STORE_P(object->f_4 , handle);
  if (value4 == 0)
  {
    gen_callee_00332018(handle, 0, object->f_c);
    object->f_10 = value6;
  }
  else
  {
    gen_callee_00375a88(handle, value4, object->f_c);
    object->f_10 = value6;
  }
  object->f_14 = value7;
  object->f_16 = value9;
  object->f_15 = value8;
  object->f_28 = value11;
  handle2 = gen_callee_00328b18(value12, object->f_c, 0x10);
  GT_STORE_P(object->f_58 , handle2);
  gen_callee_00332018(handle2, 0, object->f_c);
  if (value3 != 0)
  {
    gen_callee_00378830(((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) object))))))))))))) + 0x34, value3, 0x20);
  }
  object->f_5c = value12;
  return;
}
