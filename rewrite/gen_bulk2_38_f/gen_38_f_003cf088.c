/* GT PSP EBOOT 0x003cf088 - leaf helper */
#include "gen_bulk2_38_f.h"

GenObj_38_f_arg3_c05959 *gen_38_f_003cf088(GenObj_38_f_arg3_c05959 *object, u16 *object2, u16 *object3, GenObj_38_f_arg3_c05959 *object4)
{
  u8 result;
  u16 result2;
  u32 *handle;
  u32 result3;
  handle = GT_LOAD_P(void, object4->f_4);
  result = object4->f_8;
  result3 = object4->f_0;
  if (object2 != object3)
  {
    result2 = *object2;
    while (1)
    {
      object2 = ((void *) object2) + 2;
      gen_callee_002f6208(*handle, result3, result, result2, handle);
      if (object3 == object2)
        break;
      result2 = *object2;
    }

  }
  object->f_8 = result;
  object->f_0 = result3;
  GT_STORE_P(object->f_4 , handle);
  return object;
}
