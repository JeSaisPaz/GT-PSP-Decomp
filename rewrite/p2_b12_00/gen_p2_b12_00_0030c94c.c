/* GT PSP EBOOT 0x0030c94c - leaf helper */
#include "p2_b12_00.h"
void gen_p2_b12_00_0030c94c(u32 value, Arg1Object_a107ec *value2)
{
  LocalView_p2_b12_00_0030c94c_tmp *object_ptr;
  s32 state;
  s32 status;
  (void) value;
  if ((GT_LOAD_P(LocalView_p2_b12_00_0030c94c_tmp, value2->ptr_54) == 0) || ((object_ptr = (void *) GT_LOAD_FN(Vcall_0030c94c_1, GT_LOAD_P(Vtable_0030c94c_obj1, ((LocalView_p2_b12_00_0030c94c_obj1 *) GT_LOAD_P(LocalView_p2_b12_00_0030c94c_tmp, value2->ptr_54))->ptr_0)->ptr_8)(((LocalView_p2_b12_00_0030c94c_obj1 *) GT_LOAD_P(LocalView_p2_b12_00_0030c94c_tmp, value2->ptr_54)), value2), object_ptr == 0)))
  {
    value2->u32_a8 = 2;
  }
  else
    if (value2->s32_7c == 0)
  {
    status = object_ptr->s32_2c;
    if (status == 0)
    {
      status = value2->s32_b8;
      object_ptr->s32_2c = status;
      state = object_ptr->s32_28;
    }
    else
    {
      state = object_ptr->s32_28;
    }
    if (state == 0)
    {
      status = FUN_00311490(status, 1);
      if (status == 0)
      {
        value2->u32_a8 = 3;
      }
      else
      {
        object_ptr->s32_28 = status;
        object_ptr->u8_30 = 1;
      }
    }
  }
  return;
}
