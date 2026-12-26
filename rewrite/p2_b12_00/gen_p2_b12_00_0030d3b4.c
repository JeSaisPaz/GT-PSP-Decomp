/* GT PSP EBOOT 0x0030d3b4 - leaf helper */
#include "p2_b12_00.h"
u32 gen_p2_b12_00_0030d3b4(void)
{
  s32 state;
  LocalView_p2_b12_00_0030d3b4_ptr *object_ptr;
  u32 word;
  word = 0;
  FUN_00330888(gen_arru8_00543468);
  object_ptr = (LocalView_p2_b12_00_0030d3b4_ptr *) GT_LOAD_P(void, gen_ptr_00543460);
  while (object_ptr != 0)
  {
    state = GT_LOAD_FN(Vcall_0030d3b4_1, GT_LOAD_P(Vtable_0030d3b4_obj1, ((LocalView_p2_b12_00_0030d3b4_obj1 *) GT_LOAD_P(void, object_ptr->voidptr_0))->ptr_0)->ptr_30)(((LocalView_p2_b12_00_0030d3b4_obj1 *) GT_LOAD_P(void, object_ptr->voidptr_0)));
    object_ptr = GT_LOAD_P(LocalView_p2_b12_00_0030d3b4_ptr, object_ptr->ptr_8);
    if (state != 0)
    {
      word = 1;
    }
  }

  FUN_00330b24(gen_arru32_00543468);
  return word;
}
