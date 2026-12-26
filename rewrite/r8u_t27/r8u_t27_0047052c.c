/* GT PSP EBOOT 0x0047052c - leaf helper */
#include "r8u_t27.h"

u32 *r8u_t27_0047052c(GenObj_t27_arg0_1db263 *object, u32 value2)
{
  u32 *handle;
  if (((s32) object->f_8) < 0)
  {
    handle = gen_callee_00470458(object, value2, 0);
    return handle;
  }
  if (((void *) object) != gen_arru32_00573498)
  {
    gen_callee_0035c804(&object->f_8, 1);
  }
  return ((void *) object) + 0xc;
}
