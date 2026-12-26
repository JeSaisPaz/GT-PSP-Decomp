/* GT PSP EBOOT 0x0036143c - leaf helper */
#include "p2_b13_01.h"
void gen_p2_b13_01_0036143c(VtableObject_p2_b13_01_004d81b8 *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004d81b8);
  FUN_0036134c(object, 0);
  FUN_003613dc(object);
  if (GT_LOAD_P(void, object->voidptr_68) != (((void *) object) + 0x24))
  {
    if (GT_LOAD_P(void, object->voidptr_68) == 0)
    {
      object->u32_68 = 0;
    }
    else
    {
      thunk_FUN_5ca4_0035dfc0(object->u32_68);
      object->u32_68 = 0;
    }
  }
  FUN_0035934c(((void *) object) + 0x6c);
}
