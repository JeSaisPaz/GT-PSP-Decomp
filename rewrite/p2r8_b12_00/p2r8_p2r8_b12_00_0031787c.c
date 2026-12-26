/* GT PSP EBOOT 0x0031787c - leaf helper */
#include "p2r8_b12_00.h"
void p2r8_p2r8_b12_00_0031787c(void)
{
  LocalView_p2r8_b12_00_0031787c_ptr *object_ptr;
  LocalView_p2r8_b12_00_0031787c_ptr2 *item_ptr;
  if (GT_LOAD_P(void, gen_ptr_005733e0) != 0)
  {
    object_ptr = (LocalView_p2r8_b12_00_0031787c_ptr *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_005733e0))[1]);
    item_ptr = GT_LOAD_P(void, gen_ptr_005733e0);
    while (1)
    {
      if (((GenCode ) GT_LOAD_FN(Vcall_0031787c_1, object_ptr->ptr_0)) == 0)
      {
        item_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_0031787c_ptr2, item_ptr->ptr_0);
      }
      else
      {
        GT_LOAD_FN(Vcall_0031787c_1, object_ptr->ptr_0)(object_ptr->u32_4);
        item_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_0031787c_ptr2, item_ptr->ptr_0);
      }
      if (item_ptr == 0)
        break;
      object_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_0031787c_ptr, item_ptr->ptr_4);
    }

  }
  return;
}
