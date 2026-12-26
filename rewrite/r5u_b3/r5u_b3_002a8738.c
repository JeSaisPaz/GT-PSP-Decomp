/* GT PSP EBOOT 0x002a8738 - store u8 from stream slot 0x30 */
#include "r5u_b3.h"

void r5u_b3_002a8738(u32 unused, R5uB3Data_002a8738 *data, GT_PTR32(R5uB3Obj_002a8738) *slot)
{
  u8 *out;
  R5uB3Obj_002a8738 *object;
  (void) unused;
  out = GT_LOAD_P(u8, data->f_1c);
  if (out == 0)
  {
    if (GT_LOAD_P(R5uB3Src_002a8738, data->f_18) == 0)
    {
      r5u_callee_00257b7c(r5u_str_004af2d4);
    }
    out = GT_LOAD_P(u8, GT_LOAD_P(R5uB3Src_002a8738, data->f_18)->f_c);
  }
  object = GT_LOAD_P(R5uB3Obj_002a8738, *slot);
  if (object != 0)
  {
    *out = GT_LOAD_FN(GtFn_R5uB3Vt_002a8738_f_30, GT_LOAD_P(R5uB3Vt_002a8738, object->f_0)->f_30)(object);
  }
}
