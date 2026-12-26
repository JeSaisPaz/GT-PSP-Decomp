/* GT PSP EBOOT 0x003cef8c - leaf helper */
#include "gen_bulk2_38_f.h"

GenObj_38_f_arg0_cd63f9 *gen_38_f_003cef8c(GenObj_38_f_arg0_cd63f9 *object, u16 *object2, u16 *object3, GenObj_38_f_arg3_c07377 *object4)
{
  u16 result;
  u32 word;
  u32 *handle;
  if (object2 != object3)
  {
    handle = (void *) GT_LOAD_P(void, object4->f_0_ptr);
    while (1)
    {
      result = *object2;
      object2 = ((void *) object2) + 2;
      gen_callee_002f5e88(*handle, result, handle, object4->f_4);
      if (object3 == object2)
        break;
      handle = (void *) GT_LOAD_P(void, object4->f_0_ptr);
    }

  }
  word = object4->f_0;
  object->f_4 = object4->f_4;
  object->f_0 = word;
  return object;
}
