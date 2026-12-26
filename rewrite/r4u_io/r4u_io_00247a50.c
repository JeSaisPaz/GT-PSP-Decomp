/* GT PSP EBOOT 0x00247a50 - leaf helper */
#include "r4u_io.h"

void r4u_io_00247a50(u32 *object, s32 value2, R4uObj_00247a50_object3 *object3)
{
  R4uFrame_00247a50 frame;
  u32 result;
  s32 offset;
  u32 result2;
  R4uObj_00247a50_ptr *entry;
  s32 result3;
  if (0 < value2)
  {
    r4u_callee_00323fa8(frame.f_cc);
    entry = (void *) GT_LOAD_P(void, object3->f_0_ptr);
    frame.f_c8 = 9;
    frame.f_c4 = 3;
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004aad38);
    }
    result = GT_LOAD_FN(R4uVfn_00247a50_1, GT_LOAD_P(R4uVt_00247a50_ptr, entry->f_0)->f_dc)(entry, 0);
    entry = (void *) GT_LOAD_P(void, object3->f_0_ptr);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004aad38);
    }
    offset = GT_LOAD_FN(R4uVfn_00247a50_2, GT_LOAD_P(R4uVt_00247a50_ptr, entry->f_0)->f_d8)(entry);
    result3 = (offset + (((offset + 0xfffeU) / 0xffff) * 8)) + 0x20;
    result2 = r4u_callee_00331da0(result3);
    offset = r4u_callee_00324aa4(frame.f_cc, result, offset, result2, result3);
    if (offset == 0)
    {
      r4u_callee_00331254(result2);
      if (((void *) object3) != object)
      {
        r4u_callee_00257ad8(object, object3->f_0);
      }
    }
    else
    {
      r4u_callee_00240d9c(&frame.f_d0, result2, frame.f_38, 1);
      if (object != (&frame.f_d0))
      {
        r4u_callee_00257ad8(object, frame.f_d0);
      }
      r4u_callee_002579ec(&frame.f_d0);
    }
    r4u_callee_00323fec(frame.f_cc);
  }
  return;
}
