/* GT PSP EBOOT 0x0039cd34 - leaf helper */
#include "p2_b14_00.h"
s32 gen_p2_b14_00_0039cd34(Arg0Object_682b06 *object)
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
      aux_ptr = (void *) GT_LOAD_FN(Vcall_0039cd34_1, GT_LOAD_P(Vtable_0039cd34_obj1, ((LocalView_p2_b14_00_0039cd34_obj1 *) GT_LOAD_P(void, object->voidptr_0))->ptr_0)->ptr_8)(((LocalView_p2_b14_00_0039cd34_obj1 *) GT_LOAD_P(void, object->voidptr_0)));
    }
    if ((gen_u8_005717c0 == '\0') && ((state = FUN_0036041c(gen_arrs8_005717c0), state != 0)))
    {
      gen_data_00571844 = 0;
      gen_data_00571840 = 0;
      gen_data_0057183c = 0;
      FUN_00360494(gen_arru8_005717c0);
    }
    if (aux_ptr == gen_arru32_0057183c)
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
