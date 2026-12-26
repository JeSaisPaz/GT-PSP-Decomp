/* GT PSP EBOOT 0x000faa18 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000faa18(Arg0Object_d28a94 *object)
{
  LocalView_p2_b03_00_000faa18_ptr *object_ptr;
  object_ptr = ((void *) object) + 0x10;
  FUN_003304e0(object_ptr);
  object->u8_b = 0;
  FUN_000fa6bc(object);
  FUN_000fa308(object);
  FUN_0033057c(object_ptr);
  sceKernelDeleteLwMutex_00324dc4(object_ptr);
  object_ptr = GT_LOAD_P(void, object->voidptr_4);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_000faa18_1, GT_LOAD_P(Vtable_000faa18_ptr, object_ptr->ptr_0)->ptr_0)(object_ptr, object->u32_0);
    object->u32_0 = 0;
    object->u32_4 = 0;
  }
  return;
}
