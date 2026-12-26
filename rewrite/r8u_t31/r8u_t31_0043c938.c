/* GT PSP EBOOT 0x0043c938 - std::find over a pointer range: the entry whose u16 at +4 is the wanted number */
#include "r8u_t31.h"

GenObj_t31_arg0_242caf *r8u_t31_0043c938(GenObj_t31_arg0_242caf *object, s32 *object2, u32 value3)
{
  u32 *slot = (u32 *) object;
  u32 *end = (u32 *) object2;
  s32 count = (s32) (R8U_A(end) - R8U_A(slot)) >> 2;
  while (count > 0 && *((u16 *) gt_ptr_from_u32(*slot + 4)) != value3)
  {
    slot = slot + 1;
    count = count - 1;
  }
  return (void *) (count > 0 ? slot : end);
}
