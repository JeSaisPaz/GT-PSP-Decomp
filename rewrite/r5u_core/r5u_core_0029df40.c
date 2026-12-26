/* GT PSP EBOOT 0x0029df40 - leaf helper */
#include "r5u_core.h"

void r5u_core_0029df40(R5uObj_0029df40_object *object, GT_PTR32(u8) *object2)
{
  s32 state;
  u8 *cursor;
  R5uFp_0029df40_ptr word;
  state = r5u_callee_0026dc1c(gt_u32_from_ptr(object));
  if (state == 0)
  {
    return;
  }
  r5u_callee_00382674(object2, state, 0);
  cursor = GT_LOAD_P(u8, *object2);
  word = GT_LOAD_FN(R5uFp_0029df40_ptr, GT_LOAD_P(R5uVt_0029df40_object, object->f_0)->f_110);
  if ((-1) < (((R5uHdr_0029df40 *) (cursor - 4))->f_0))
  {
    r5u_callee_00384ff8(object2);
    cursor = GT_LOAD_P(u8, *object2);
  }
  (*word)(object, cursor, state);
  return;
}
