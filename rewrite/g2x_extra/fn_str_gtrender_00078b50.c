/* GT PSP EBOOT 0x00078b50 - leaf helper */
#include "g2x_extra.h"
void fn_str_gtrender_00078b50(s32 value, s32 value2)
{
  LocalView_g2x_extra_00078b50_tmp *object_ptr;
  void *aux_ptr;
  if ((value == 1) && (value2 == 0xffff))
  {
    object_ptr = (void *) FUN_00397fc0();
    aux_ptr = (void *) FUN_00397f48();
    GT_STORE_P(object_ptr->ptr_8 , (void *) aux_ptr);
    GT_STORE_P(object_ptr->ptr_4 , (void *) gen_str_0049c0c0);
    object_ptr = (void *) FUN_00396da8();
    aux_ptr = (void *) FUN_00397fc0();
    GT_STORE_P(object_ptr->ptr_8 , (void *) aux_ptr);
    GT_STORE_P(object_ptr->ptr_4 , (void *) gen_str_0049c0cc);
    object_ptr = (void *) FUN_00397fc0();
    aux_ptr = (void *) FUN_00397f48();
    GT_STORE_P(object_ptr->ptr_8 , (void *) aux_ptr);
    GT_STORE_P(object_ptr->ptr_4 , (void *) gen_str_0049c0c0);
    object_ptr = (void *) FUN_00397ed0();
    aux_ptr = (void *) FUN_00397fc0();
    GT_STORE_P(object_ptr->ptr_8 , (void *) aux_ptr);
    GT_STORE_P(object_ptr->ptr_4 , (void *) gen_str_0049c0e0);
    object_ptr = (void *) FUN_00397e58();
    aux_ptr = (void *) FUN_00397f48();
    GT_STORE_P(object_ptr->ptr_8 , (void *) aux_ptr);
    GT_STORE_P(object_ptr->ptr_4 , (void *) gen_str_0049c0fc);
    object_ptr = (void *) FUN_00397de0();
    aux_ptr = (void *) FUN_00397e58();
    GT_STORE_P(object_ptr->ptr_8 , (void *) aux_ptr);
    GT_STORE_P(object_ptr->ptr_4 , (void *) gen_str_0049c0cc);
  }
  return;
}
