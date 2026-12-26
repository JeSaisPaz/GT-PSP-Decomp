/* GT PSP EBOOT 0x001b9608 - leaf helper */
#include "p2_b06_01.h"
s32 *gen_p2_b06_01_001b9608(Arg0Object_2581a1 *object)
{
  s32 state;
  s32 *aux_ptr;
  state = GT_LOAD_FN(Vcall_001b9608_1, GT_LOAD_P(Vtable_001b9608_object, object->ptr_0)->ptr_184)(object);
  aux_ptr = (void *) object;
  if (state == 0)
  {
    aux_ptr = 0;
    state = FUN_192f_001b94dc(object);
    if (state != 0)
    {
      aux_ptr = FUN_00161ce0(state);
      return aux_ptr;
    }
  }
  return aux_ptr;
}
