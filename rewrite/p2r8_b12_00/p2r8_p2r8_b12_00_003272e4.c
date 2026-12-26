/* GT PSP EBOOT 0x003272e4 - leaf helper */
#include "p2r8_b12_00.h"
void p2r8_p2r8_b12_00_003272e4(void)
{
  LocalView_p2r8_b12_00_003272e4_ptr *object_ptr;
  LocalView_p2r8_b12_00_003272e4_ptr2 *item_ptr;
  if (GT_LOAD_P(void, gen_ptr_005733f4) != 0)
  {
    object_ptr = (LocalView_p2r8_b12_00_003272e4_ptr *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_005733f4))[1]);
    item_ptr = GT_LOAD_P(void, gen_ptr_005733f4);
    while (1)
    {
      GT_LOAD_FN(Vcall_003272e4_1, GT_LOAD_P(Vtable_003272e4_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
      item_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_003272e4_ptr2, item_ptr->ptr_0);
      if (item_ptr == 0)
        break;
      object_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_003272e4_ptr, item_ptr->ptr_4);
    }

  }
  return;
}
