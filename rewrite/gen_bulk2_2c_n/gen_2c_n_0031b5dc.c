/* GT PSP EBOOT 0x0031b5dc - leaf helper */
#include "gen_bulk2_2c_n.h"

u32 gen_2c_n_0031b5dc(GenObj_2c_n_arg0_31e67e *object, s32 value2, s32 value3, s32 value4, s32 value5)
{
  u32 word;
  word = 0;
  gen_callee_00330d40(((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) object))))))))))))) + 8);
  if ((object->f_0 == value2) && (object->f_4 == value4))
  {
    object->f_0 = value3;
    word = 1;
    object->f_4 = value5;
  }
  gen_callee_00330d80(((void *) object) + 8);
  return word;
}
