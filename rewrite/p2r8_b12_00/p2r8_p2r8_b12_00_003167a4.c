/* GT PSP EBOOT 0x003167a4 - leaf helper */
#include "p2r8_b12_00.h"
u32 p2r8_p2r8_b12_00_003167a4(void)
{
  s32 state;
  u32 word;
  LocalView_p2r8_b12_00_003167a4_ptr *object_ptr;
  LocalView_p2r8_b12_00_003167a4_ptr2 *item_ptr;
  if (GT_LOAD_P(void, gen_ptr_005733d8) == 0)
  {
    label_1:
    word = 1;

  }
  else
  {
    object_ptr = (LocalView_p2r8_b12_00_003167a4_ptr *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_005733d8))[1]);
    item_ptr = GT_LOAD_P(void, gen_ptr_005733d8);
    while (1)
    {
      state = GT_LOAD_FN(Vcall_003167a4_1, GT_LOAD_P(Vtable_003167a4_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
      word = 0;
      if (state == 0)
        break;
      item_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_003167a4_ptr2, item_ptr->ptr_0);
      if (item_ptr == 0)
        goto label_1;
      object_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_003167a4_ptr, item_ptr->ptr_4);
    }

  }
  return word;
}
