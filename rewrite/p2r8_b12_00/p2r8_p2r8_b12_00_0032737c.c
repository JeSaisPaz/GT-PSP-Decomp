/* GT PSP EBOOT 0x0032737c - leaf helper */
#include "p2r8_b12_00.h"
s32 p2r8_p2r8_b12_00_0032737c(u32 value, u32 value2)
{
  s32 state;
  LocalView_p2r8_b12_00_0032737c_ptr *object_ptr;
  LocalView_p2r8_b12_00_0032737c_ptr2 *item_ptr;
  if (GT_LOAD_P(void, gen_ptr_005733f4) == 0)
  {
    label_1:
    state = 0;

  }
  else
  {
    object_ptr = (LocalView_p2r8_b12_00_0032737c_ptr *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_005733f4))[1]);
    item_ptr = GT_LOAD_P(void, gen_ptr_005733f4);
    while (state = GT_LOAD_FN(Vcall_0032737c_1, GT_LOAD_P(Vtable_0032737c_ptr, object_ptr->ptr_0)->ptr_14)(object_ptr, value, value2), state == 0)
    {
      item_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_0032737c_ptr2, item_ptr->ptr_0);
      if (item_ptr == 0)
        goto label_1;
      object_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_0032737c_ptr, item_ptr->ptr_4);
    }

  }
  return state;
}
