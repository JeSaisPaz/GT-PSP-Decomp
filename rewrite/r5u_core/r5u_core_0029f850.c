/* GT PSP EBOOT 0x0029f850 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_0029f850(u8 *object, s32 value2, R5uObj_0029f850_object3 *object3)
{
  R5uFrame_0029f850 frame;
  R5uObj_0029f850_ptr *entry;
  s32 offset;
  float fvalue;
  float fvalue2;
  fvalue2 = 3.4028235e+38f;
  if (0 < value2)
  {
    offset = 0;
    entry = GT_LOAD_P(R5uObj_0029f850_ptr, object3->f_0);
    while (1)
    {
      offset = offset + 1;
      object3 = ((void *) object3) + 4;
      if (entry == 0)
      {
        r5u_callee_00257b7c(r5u_str_004aebb8);
      }
      fvalue = (float) GT_LOAD_FN(R5uVfn_0029f850_1, GT_LOAD_P(R5uVt_0029f850_ptr, entry->f_0)->f_54)(entry);
      if (!((fvalue2) < (fvalue)))
      {
        fvalue2 = fvalue;
      }
      if (value2 == offset)
        break;
      entry = GT_LOAD_P(R5uObj_0029f850_ptr, object3->f_0);
    }

  }
  r5u_callee2_00283eec(frame.f_40, fvalue2);
  if (((void *) object) != frame.f_40)
  {
    r5u_callee_00257ad8(object, frame.f_40[0]);
  }
  return r5u_callee_002579ec(frame.f_40);
}
