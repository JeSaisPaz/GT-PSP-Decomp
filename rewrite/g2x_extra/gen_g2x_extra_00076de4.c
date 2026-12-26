/* GT PSP EBOOT 0x00076de4 - leaf helper */
#include "g2x_extra.h"
u32 gen_g2x_extra_00076de4(void *value, s32 value2)
{
  void *aux_ptr;
  LocalView_g2x_extra_00076de4_ptr *object_ptr;
  void *temp_ptr;
  u32 result;
  object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((value2 * 0x38) + value) + 0x60))));
  if (object_ptr == 0)
  {
    return 0;
  }
  temp_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00076de4_1, GT_LOAD_P(Vtable_00076de4_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr));
  result = FUN_0038b080(temp_ptr);
  return result;
}
