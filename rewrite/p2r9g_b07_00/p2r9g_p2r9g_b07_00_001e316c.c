/* GT PSP EBOOT 0x001e316c - leaf helper */
#include "p2r9g_b07_00.h"
LocalView_p2r9g_b07_00_001e316c_tmp *p2r9g_p2r9g_b07_00_001e316c(u32 value, s32 value2)
{
  LocalView_p2r9g_b07_00_001e316c_tmp *object_ptr;
  FUN_003304e0(gen_arru8_004f175c);
  if ((value2 < 0) || ((object_ptr = (void *) FUN_001e2b00(value), ((s32) (((u32) ((__UINTPTR_TYPE__) object_ptr)))) <= ((s32) (((u32) value2))))))
  {
    object_ptr = 0;
  }
  else
  {
    object_ptr = (void *) FUN_001e1a1c(value, value2);
    object_ptr = (LocalView_p2r9g_b07_00_001e316c_tmp *) ((__INTPTR_TYPE__) ((s32) object_ptr->s16_20));
  }
  FUN_0033057c(gen_arru8_004f175c);
  return object_ptr;
}
