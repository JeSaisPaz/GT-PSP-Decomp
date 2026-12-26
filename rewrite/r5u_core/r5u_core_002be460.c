/* GT PSP EBOOT 0x002be460 - leaf helper */
#include "r5u_core.h"

void r5u_core_002be460(R5uObj_002be460_object *object)
{
  u32 result;
  R5uFp_002be460_ptr word;
  word = GT_LOAD_FN(R5uFp_002be460_ptr, GT_LOAD_P(R5uVt_002be460_object, object->f_0)->f_c);
  result = r5u_callee_002be6bc(GT_LOAD_P(void, object->f_14));
  (*word)(object, result);
  return;
}
