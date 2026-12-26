/* GT PSP EBOOT 0x0036134c - leaf helper */
#include "p2r7_b13_01.h"
void p2r7_p2r7_b13_01_0036134c(Arg0Object_9d9850 *value, u32 value2)
{
  FnPtr_0036134c_ptr word;
  LocalView_p2r7_b13_01_0036134c_ptr2 *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2r7_b13_01_0036134c_ptr2, value->ptr_18);
  if (object_ptr != 0)
  {
    word = GT_LOAD_FN(FnPtr_0036134c_ptr, GT_LOAD_P(Vtable_0036134c_ptr2, object_ptr->ptr_0)->ptr_4);
    while (1)
    {
      (*word)(value2, value, object_ptr->s32_8);
      object_ptr = (void *) GT_LOAD_P(Vtable_0036134c_ptr2, object_ptr->ptr_0);
      if (object_ptr == 0)
        break;
      word = GT_LOAD_FN(FnPtr_0036134c_ptr, GT_LOAD_P(Vtable_0036134c_ptr2, object_ptr->ptr_0)->ptr_4);
    }

  }
  return;
}
