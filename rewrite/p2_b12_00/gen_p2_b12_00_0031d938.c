/* GT PSP EBOOT 0x0031d938 - leaf helper */
#include "p2_b12_00.h"
s32 gen_p2_b12_00_0031d938(s8 *object)
{
  s32 state;
  LocalView_p2_b12_00_0031d938_ptr *object_ptr;
  if (object == 0)
  {
    object = (void *) gen_str_004b13bc;
  }
  if (GT_LOAD_P(void, gen_ptr_005733f0) == 0)
  {
    label_1:
    state = 0;

  }
  else
  {
    state = ((u32 *) GT_LOAD_P(void, gen_ptr_005733f0))[1];
    object_ptr = (LocalView_p2_b12_00_0031d938_ptr *) GT_LOAD_P(void, gen_ptr_005733f0);
    while (state = FUN_0031d8f0(state, object), state == 0)
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b12_00_0031d938_ptr, object_ptr->ptr_0);
      if (object_ptr == 0)
        goto label_1;
      state = object_ptr->s32_4;
    }

  }
  return state;
}
