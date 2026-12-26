/* GT PSP EBOOT 0x000f6f9c - leaf helper */
#include "p2_b03_00.h"
u8 *gen_p2_b03_00_000f6f9c(Arg0Object_5f8f7d *object, s32 value2)
{
  u8 *aux_ptr;
  if (GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f6f9c_1, object->ptr_4) != 0)
  {
    return GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f6f9c_1, object->ptr_4)->voidptr_b0) + (value2 * 0x10);
  }
  aux_ptr = gen_arru8_0048646c;
  if (GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f6f9c_2, object->ptr_0) != 0)
  {
    aux_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f6f9c_2, object->ptr_0)->voidptr_90) + (value2 * 0x10);
  }
  return aux_ptr;
}
