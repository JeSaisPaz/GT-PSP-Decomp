/* GT PSP EBOOT 0x002bc248 - leaf helper */
#include "g2m_b10.h"
void gen_g2m_b10_002bc248(u32 value, Arg1Object_e106ef *object2)
{
  (void) value;
  thunk_FUN_0030c29c(object2);
  if (object2 == 0)
  {
    return;
  }
  GT_LOAD_FN(Vcall_002bc248_1, GT_LOAD_P(Vtable_002bc248_object2, object2->ptr_0)->ptr_4)(object2);
  return;
}
