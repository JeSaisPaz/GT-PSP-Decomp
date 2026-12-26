/* GT PSP EBOOT 0x0030ce58 - leaf helper */
#include "p2r8_b12_00.h"
void p2r8_p2r8_b12_00_0030ce58(Arg0Object_339e38 *value)
{
  Arg0Object_339e38 *object_ptr;
  LocalView_p2r8_b12_00_0030ce58_ptr *item_ptr;
  if (gen_u8_00543494 == '\0')
  {
    return;
  }
  FUN_00330888(gen_arru8_00543468);
  item_ptr = GT_LOAD_P(void, gen_ptr_00543460);
  if (GT_LOAD_P(void, gen_ptr_00543460) != 0)
  {
    object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00543460)));
    while ((object_ptr->s32_10 <= value->s32_10) && ((item_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_0030ce58_ptr, item_ptr->ptr_8), item_ptr != 0)))
    {
      object_ptr = GT_LOAD_P(Arg0Object_339e38, item_ptr->ptr_0);
    }

  }
  FUN_0031bc10(gen_arru8_0054345c, item_ptr, ((void *) value) + 4);
  FUN_b73d_00330b24(gen_arru32_00543468);
  return;
}
