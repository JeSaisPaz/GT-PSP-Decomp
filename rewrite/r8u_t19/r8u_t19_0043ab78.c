/* GT PSP EBOOT 0x0043ab78 - leaf helper */
#include "r8u_t19.h"

u32 r8u_t19_0043ab78(GenObj_t19_arg0_f087ef *object, u32 *object2, u32 value3)
{
  GenObj_t19_0043ab78_ptr *entry;
  if (((void *) object) != object2)
  {
    entry = GT_LOAD_P(GenObj_t19_0043ab78_ptr, object->f_0);
    while (1)
    {
      object = ((void *) object) + 8;
      GT_LOAD_FN(GenVfn_0043ab78_1, GT_LOAD_P(GenVt_0043ab78_ptr, entry->f_0)->f_0)(entry, value3);
      if (((void *) object2) == object)
        break;
      entry = GT_LOAD_P(GenObj_t19_0043ab78_ptr, object->f_0);
    }

  }
  return value3;
}
