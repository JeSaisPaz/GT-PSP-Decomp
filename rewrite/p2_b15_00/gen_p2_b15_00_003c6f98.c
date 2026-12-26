/* GT PSP EBOOT 0x003c6f98 - leaf helper */
#include "p2_b15_00.h"
s32 gen_p2_b15_00_003c6f98(Arg0Object_682b06 *object)
{
  u32 *aux_ptr;
  s32 state;
  if (object == 0)
  {
    state = 0;
  }
  else
  {
    if (GT_LOAD_P(void, object->voidptr_0) == 0)
    {
      if ((gen_u8_00571290 == '\0') && ((state = FUN_0036041c(gen_arrs8_00571290), state != 0)))
      {
        gen_data_0057187c = 0;
        aux_ptr = gen_arru32_00571878;
        gen_data_00571880 = 0;
        gen_data_00571878 = 0;
        FUN_00360494(gen_arru8_00571290);
      }
      else
      {
        aux_ptr = gen_arru32_00571878;
      }
    }
    else
    {
      aux_ptr = (void *) GT_LOAD_FN(Vcall_003c6f98_1, GT_LOAD_P(Vtable_003c6f98_obj1, ((LocalView_p2_b15_00_003c6f98_obj1 *) GT_LOAD_P(void, object->voidptr_0))->ptr_0)->ptr_8)(((LocalView_p2_b15_00_003c6f98_obj1 *) GT_LOAD_P(void, object->voidptr_0)));
    }
    if ((gen_u8_005722b8 == '\0') && ((state = FUN_0036041c(gen_arrs8_005722b8), state != 0)))
    {
      gen_data_0057242c = 0;
      gen_data_00572428 = 0;
      gen_data_00572424 = 0;
      FUN_00360494(gen_arru8_005722b8);
    }
    if (aux_ptr == gen_arru32_00572424)
    {
      state = object->s32_0 + 4;
    }
    else
    {
      state = 0;
    }
  }
  return state;
}
