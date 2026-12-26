/* GT PSP EBOOT 0x0029dee4 - leaf helper */
#include "r5u_core.h"

void r5u_core_0029dee4(R5uObj_0029dee4_object *object, R5uObj_0029dee4_object2 *object2)
{
  u32 result;
  result = ((R5uHdr_0029dee4 *) ((u8 *) GT_LOAD_P(void, object2->f_0) - 0xc))->f_0;
  r5u_callee_0026db00(object, result);
  GT_LOAD_FN(R5uVfn_0029dee4_1, GT_LOAD_P(R5uVt_0029dee4_object, object->f_0)->f_10c)(object, GT_LOAD_P(void, object2->f_0), result);
  return;
}
