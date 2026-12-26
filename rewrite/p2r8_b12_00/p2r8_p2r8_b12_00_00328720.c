/* GT PSP EBOOT 0x00328720 - leaf helper */
#include "p2r8_b12_00.h"
void p2r8_p2r8_b12_00_00328720(void *value, Arg1Object_2ae03e *value2)
{
  s32 result;
  LocalView_p2r8_b12_00_00328720_tmp2 *object_ptr;
  LocalView_p2r8_b12_00_00328720_tmp3 *item_ptr;
  result = FUN_003284a4(value, GT_LOAD_P(u8, value2->ptr_4) - ((u8 *) value2));
  item_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_00328720_tmp3, value2->ptr_8);
  object_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_00328720_tmp2, value2->ptr_c);
  if (item_ptr == 0)
  {
    GT_STORE_P(*((GT_PTR32(void) *) (((result * 4) + value) + 0x10)), (void *) object_ptr);
  }
  else
  {
    GT_STORE_P(item_ptr->ptr_c , object_ptr);
  }
  if (object_ptr != 0)
  {
    GT_STORE_P(object_ptr->ptr_8 , item_ptr);
  }
  return;
}
