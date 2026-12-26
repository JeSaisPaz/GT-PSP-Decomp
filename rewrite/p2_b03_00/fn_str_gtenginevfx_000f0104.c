/* GT PSP EBOOT 0x000f0104 - leaf helper */
#include "p2_b03_00.h"
void fn_str_gtenginevfx_000f0104(s32 value, s32 value2)
{
  LocalView_p2_b03_00_000f0104_tmp *object_ptr;
  void *aux_ptr;
  if ((value == 1) && (value2 == 0xffff))
  {
    object_ptr = FUN_003b5194();
    aux_ptr = FUN_00397f48();
    GT_STORE_P(object_ptr->ptr_8 , aux_ptr);
    GT_STORE_P(object_ptr->ptr_4 , gen_str_0049cb88);
  }
  return;
}
