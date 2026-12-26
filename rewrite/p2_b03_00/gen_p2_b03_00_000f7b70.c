/* GT PSP EBOOT 0x000f7b70 - leaf helper */
#include "p2_b03_00.h"
u8 *gen_p2_b03_00_000f7b70(Arg0Object_a59392 *object)
{
  LocalView_p2_b03_00_000f7b70_tmp *object_ptr;
  s32 word;
  u8 *aux_ptr;
  object_ptr = (void *) GT_LOAD_FN(Vcall_000f7b70_1, GT_LOAD_P(Vtable_000f7b70_object, object->ptr_0)->ptr_30)(object);
  aux_ptr = ((void *) object_ptr) + 0x3c;
  if ((object_ptr == 0) || (object_ptr->s32_18 == 0))
  {
    aux_ptr = 0;
  }
  return aux_ptr;
}
