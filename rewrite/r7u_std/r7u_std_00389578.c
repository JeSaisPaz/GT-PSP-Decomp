/* GT PSP EBOOT 0x00389578 - leaf helper */
#include "r7u_std.h"

u32 r7u_std_00389578(R7uObj_00389578_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bab68);
  return r7u_callee_002942d4(object);
}
