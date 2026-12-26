/* GT PSP EBOOT 0x00327118 - leaf helper */
#include "p2r8_b12_00.h"
LocalView_p2r8_b12_00_00327118_ptr *p2r8_p2r8_b12_00_00327118(u32 value)
{
  s32 state;
  LocalView_p2r8_b12_00_00327118_ptr *object_ptr;
  LocalView_p2r8_b12_00_00327118_ptr2 *item_ptr;
  if (GT_LOAD_P(void, gen_ptr_005733f4) == 0)
  {
    label_1:
    object_ptr = 0;

  }
  else
  {
    object_ptr = (LocalView_p2r8_b12_00_00327118_ptr *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_005733f4))[1]);
    item_ptr = GT_LOAD_P(void, gen_ptr_005733f4);
    while (state = GT_LOAD_FN(Vcall_00327118_1, GT_LOAD_P(Vtable_00327118_ptr, object_ptr->ptr_0)->ptr_10)(object_ptr, value), state == 0)
    {
      item_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_00327118_ptr2, item_ptr->ptr_0);
      if (item_ptr == 0)
        goto label_1;
      object_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_00327118_ptr, item_ptr->ptr_4);
    }

  }
  return object_ptr;
}
