/* GT PSP EBOOT 0x0029da28 - read big-endian u16 through stream buffer */
#include "r5u_b3.h"

void r5u_b3_0029da28(R5uB3Obj_0029da28 *object, u16 *out)
{
  R5uB3Frame_0029da28 frame;
  u8 *cursor;
  u16 result;
  cursor = frame.f_20;
  GT_LOAD_FN(GtFn_R5uB3Vt_0029da28_f_110, GT_LOAD_P(R5uB3Vt_0029da28, object->f_0)->f_110)(object, frame.f_20, 2);
  *out = 0;
  result = 0;
  do
  {
    result = (u16) ((result << 8) | *cursor);
    cursor = cursor + 1;
  }
  while (frame.f_1e != cursor);
  *out = result;
}
