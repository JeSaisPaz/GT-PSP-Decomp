/* GT PSP EBOOT 0x0010a764 - leaf helper */
#include "g2x_extra.h"
void fn_str_gtrender_0010a764(s32 value, s32 value2)
{
  LocalView_g2x_extra_0010a764_tmp *object_ptr;
  void *aux_ptr;
  if ((value == 1) && (value2 == 0xffff))
  {
    object_ptr = (void *) FUN_00397fc0();
    aux_ptr = (void *) FUN_00397f48();
    GT_STORE_P(object_ptr->ptr_8 , (void *) aux_ptr);
    GT_STORE_P(object_ptr->ptr_4 , (void *) gen_str_0049d75c);
    object_ptr = (void *) FUN_00397ed0();
    aux_ptr = (void *) FUN_00397fc0();
    GT_STORE_P(object_ptr->ptr_8 , (void *) aux_ptr);
    GT_STORE_P(object_ptr->ptr_4 , (void *) gen_str_0049d768);
  }
  return;
}
