/* GT PSP EBOOT 0x00202e9c - leaf helper */
#include "g2m_b08.h"
void gen_g2m_b08_00202e9c(Arg0Object_eb2fdd *object, float fvalue2)
{
  GT_LOAD_FN(Vcall_00202e9c_1, GT_LOAD_P(Vtable_00202e9c_object, object->ptr_0)->ptr_1b8)(object, 0xffffffff, fvalue2);
  return;
}
