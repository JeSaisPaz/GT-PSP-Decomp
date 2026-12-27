/* GT PSP EBOOT 0x00257970 - leaf helper */
#include "r4u_rest.h"
#include "../include/gt_script.h"

u32 r4u_rest_00257970(R4uObj_00257970_object *object)
{
  s32 offset;
  offset = object->f_4;
  object->f_4 = offset + (-1);
  if (offset == 1)
  {
#if !GT_GUEST_LAYOUT
    if (gt_script_mods != 0)
    {
      gt_script_release(object);
      return 1;
    }
#endif
    GT_LOAD_FN(R4uVfn_00257970_1, GT_LOAD_P(R4uVt_00257970_object, object->f_0)->f_8)(object);
    return r4u_rest_00257930((void *) object);
  }
  return 1;
}
