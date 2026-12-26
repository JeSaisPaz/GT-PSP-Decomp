/* GT PSP EBOOT 0x002a7da4 - store u16 from stream slot 0x48 */
#include "r5u_b3.h"

void r5u_b3_002a7da4(u32 unused, R5uB3Data_002a7da4 *data, GT_PTR32(R5uB3Obj_002a7da4) *slot)
{
  u16 *out;
  R5uB3Obj_002a7da4 *object;
  (void) unused;
  out = GT_LOAD_P(u16, data->f_1c);
  if (out == 0)
  {
    if (GT_LOAD_P(R5uB3Src_002a7da4, data->f_18) == 0)
    {
      r5u_callee_00257b7c(r5u_str_004af1e0);
    }
    out = GT_LOAD_P(u16, GT_LOAD_P(R5uB3Src_002a7da4, data->f_18)->f_c);
  }
  object = GT_LOAD_P(R5uB3Obj_002a7da4, *slot);
  if (object != 0)
  {
    *out = GT_LOAD_FN(GtFn_R5uB3Vt_002a7da4_f_48, GT_LOAD_P(R5uB3Vt_002a7da4, object->f_0)->f_48)(object);
  }
}
