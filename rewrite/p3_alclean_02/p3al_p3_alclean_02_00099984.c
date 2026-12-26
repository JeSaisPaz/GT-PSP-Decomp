/* GT PSP EBOOT 0x00099984 - leaf helper */
#include "p3_alclean_02.h"
void p3al_p3_alclean_02_00099984(Arg0Object_6360ed *object, u32 value2)
{
  LocalView_p3_alclean_02_00099984_tmp *object_ptr;
  u32 result;
  s32 state;
  object_ptr = FUN_0035e344(0x34);
  thunk_FUN_003304b0(object_ptr);
  object_ptr->u32_2c = value2;
  object_ptr->u32_28 = 0;
  object_ptr->u32_30 = 0;
  FUN_003304e0(object_ptr);
  if (object_ptr->s32_2c != 0)
  {
    result = FUN_e041_0036061c(object_ptr->s32_2c << 3);
    object_ptr->u32_28 = result;
  }
  FUN_0033057c(object_ptr);
  GT_STORE_P(object->ptr_0 , object_ptr);
  if ((gen_u8_00571ef8 == '\0') && ((state = FUN_0036041c(gen_arrs8_00571ef8), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571f00 , (void *) gen_tbl_004be3f0);
    FUN_00360494(gen_arru8_00571ef8);
  }
  GT_STORE_P(object->ptr_4 , (void *) gen_arru8_00571f00);
  return;
}
