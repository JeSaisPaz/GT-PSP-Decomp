/* GT PSP EBOOT 0x0031b4f4 - leaf helper */
#include "gen_bulk2_2c_n.h"

u32 gen_2c_n_0031b4f4(GenObj_2c_n_arg0_31e67e *object, s32 value2, s32 value3)
{
  u32 word;
  gen_callee_00330d40(((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) object))))))))))))) + 8);
  word = 1;
  if ((object->f_0 != value2) || (object->f_4 != value3))
  {
    word = 0;
  }
  gen_callee_00330d80(((void *) object) + 8);
  return word;
}
