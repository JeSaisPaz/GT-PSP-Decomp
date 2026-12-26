/* GT PSP EBOOT 0x003065f0 - leaf helper */
#include "p2r8_b12_00.h"
LocalView_p2r8_b12_00_003065f0_tmp *p2r8_p2r8_b12_00_003065f0(Arg0Object_6214ff *object)
{
  LocalView_p2r8_b12_00_003065f0_tmp *object_ptr;
  FUN_003304e0(gen_arru8_005433e8);
  object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r8_b12_00_003065f0_tmp, object->ptr_0)->voidptr_110);
  if ((object_ptr == 0) || (object_ptr->s8_ac == '\0'))
  {
    object_ptr = 0;
  }
  FUN_0033057c(gen_arru8_005433e8);
  return object_ptr;
}
