/* GT PSP EBOOT 0x00327330 - leaf helper */
#include "p2r8_b12_00.h"
void p2r8_p2r8_b12_00_00327330(void)
{
  LocalView_p2r8_b12_00_00327330_ptr *object_ptr;
  LocalView_p2r8_b12_00_00327330_ptr2 *item_ptr;
  if (GT_LOAD_P(void, gen_ptr_005733f4) != 0)
  {
    object_ptr = (LocalView_p2r8_b12_00_00327330_ptr *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_005733f4))[1]);
    item_ptr = GT_LOAD_P(void, gen_ptr_005733f4);
    while (1)
    {
      GT_LOAD_FN(Vcall_00327330_1, GT_LOAD_P(Vtable_00327330_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
      item_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_00327330_ptr2, item_ptr->ptr_0);
      if (item_ptr == 0)
        break;
      object_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_00327330_ptr, item_ptr->ptr_4);
    }

  }
  return;
}
