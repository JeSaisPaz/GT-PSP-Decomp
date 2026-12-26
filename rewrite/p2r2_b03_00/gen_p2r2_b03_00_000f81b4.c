/* GT PSP EBOOT 0x000f81b4 - leaf helper */
#include "p2r2_b03_00.h"
void *gen_p2r2_b03_00_000f81b4(Arg0Object_1e2cb9 *object)
{
  LocalView_p2r2_b03_00_000f81b4_tmp *object_ptr;
  s32 state;
  object_ptr = (void *) GT_LOAD_FN(Vcall_000f81b4_1, GT_LOAD_P(Vtable_000f81b4_object, object->ptr_0)->ptr_30)(object);
  if (object_ptr != 0)
  {
    if (GT_LOAD_P(LocalView_p2r2_b03_00_NestedView_000f81b4_1, object_ptr->ptr_4)->s32_2c != 0)
    {
      return 0;
    }
    state = FUN_00102398(((void *) object_ptr) + 0x34);
    if (state != 0)
    {
      return ((void *) object_ptr) + 0x6c;
    }
  }
  return 0;
}
