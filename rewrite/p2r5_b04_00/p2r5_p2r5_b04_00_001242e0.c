/* GT PSP EBOOT 0x001242e0 - leaf helper */
#include "p2r5_b04_00.h"
void p2r5_p2r5_b04_00_001242e0(Arg0Object_e0210e *value)
{
  LocalView_p2r5_b04_00_001242e0_tmp *object_ptr;
  void *aux_ptr;
  LocalView_p2r5_b04_00_001242e0_ptr *item_ptr;
  if ((((value->s32_1fb8 == 3) && ((object_ptr = FUN_91c7_001233b4(value), object_ptr == 0))) && (value->s32_2050 == 0)) && (value->u8_2054 != '\x01'))
  {
    object_ptr = FUN_0012378c(value, 3);
    if (object_ptr->s8_cc == '\0')
    {
      item_ptr = GT_LOAD_P(LocalView_p2r5_b04_00_001242e0_ptr, value->ptr_1f70);
      GT_STORE_P(value->ptr_1fa4 , item_ptr);
      GT_LOAD_FN(Vcall_001242e0_1, GT_LOAD_P(Vtable_001242e0_ptr, item_ptr->ptr_0)->ptr_18)(item_ptr, 0);
      value->u8_1fc5 = 1;
    }
    else
    {
      object_ptr = FUN_00123120(value);
      aux_ptr = FUN_0012378c(value, 0);
      if (object_ptr == aux_ptr)
      {
        FUN_8cdc_001241e4(value, 3);
        return;
      }
    }
  }
  return;
}
