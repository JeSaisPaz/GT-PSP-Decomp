/* GT PSP EBOOT 0x0031b56c - leaf helper */
#include "gen_bulk2_2c_n.h"

u32 gen_2c_n_0031b56c(GenObj_2c_n_arg0_31e67e *object, s32 value2, s32 value3)
{
  s32 state;
  gen_callee_00330d40(((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) object))))))))))))) + 8);
  state = object->f_0;
  if (state == value2)
  {
    object->f_4 = value3;
  }
  gen_callee_00330d80(((void *) object) + 8);
  return (u8) (state == value2);
}
