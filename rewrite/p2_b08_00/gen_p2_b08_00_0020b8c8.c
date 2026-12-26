/* GT PSP EBOOT 0x0020b8c8 - leaf helper */
#include "p2_b08_00.h"
u32 gen_p2_b08_00_0020b8c8(Arg0Object_17eab6 *value)
{
  u32 result;
  s32 state;
  LocalView_p2_b08_00_0020b8c8_ptr *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2_b08_00_0020b8c8_ptr, value->ptr_4c);
  if (object_ptr != 0)
  {
    (void) state;
    while (1)
    {
      state = GT_LOAD_FN(Vcall_0020b8c8_1, GT_LOAD_P(Vtable_0020b8c8_ptr, object_ptr->ptr_0)->ptr_178)(object_ptr);
      if (state == 0)
      {
        result = GT_LOAD_FN(Vcall_0020b8c8_2, GT_LOAD_P(Vtable_0020b8c8_ptr, object_ptr->ptr_0)->ptr_16c)(object_ptr);
        return result;
      }
      object_ptr = GT_LOAD_P(LocalView_p2_b08_00_0020b8c8_ptr, object_ptr->ptr_4c);
      if (object_ptr == 0)
        break;
      (void) state;
    }

  }
  return 0;
}
