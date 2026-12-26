/* GT PSP EBOOT 0x0012c7c8 - leaf helper */
#include "g2s_labels.h"
u32 fn_str_s_s_idi_0012c7c8(void)
{
  void *aux_ptr;
  LocalView_g2s_labels_0012c7c8_ptr *object_ptr;
  aux_ptr = (void *) FUN_0035e344(0xc);
  FUN_00133e04(aux_ptr);
  GT_STORE_P(object_ptr->ptr_0 , (void *) aux_ptr);
  FUN_0033367c();
  FUN_00133ebc(object_ptr->u32_0);
  return 1;
}
