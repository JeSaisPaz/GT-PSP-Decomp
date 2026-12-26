/* GT PSP EBOOT 0x0031b730 - leaf helper */
#include "gen_bulk2_2c_n.h"

u32 gen_2c_n_0031b730(GenObj_2c_n_arg0_cd63f9 *object, u32 value2, u32 value3, u32 *object4)
{
  u32 word;
  gen_callee_00330d40(((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) object))))))))))))) + 8);
  word = object->f_0;
  *object4 = object->f_4;
  object->f_0 = value2;
  object->f_4 = value3;
  gen_callee_00330d80(((void *) object) + 8);
  return word;
}
