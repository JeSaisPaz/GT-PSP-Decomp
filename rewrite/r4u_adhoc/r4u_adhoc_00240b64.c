/* GT PSP EBOOT 0x00240b64 - leaf helper */
#include "r4u_adhoc.h"

void r4u_adhoc_00240b64(u32 value, u32 value2, s32 value3, R4uObj_00240b64_object4 *object4)
{
  R4uFrame_00240b64 frame;
  u32 result;
  void *handle;
  R4uObj_00240b64_ptr *entry;
  (void) value;
  if (0 < value3)
  {
    entry = GT_LOAD_P(R4uObj_00240b64_ptr, object4->f_0);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004a9df4);
    }
    result = GT_LOAD_FN(R4uVfn_00240b64_1, GT_LOAD_P(R4uVt_00240b64_ptr, entry->f_0)->f_3c)(entry);
    handle = r4u_callee_003275e0(result);
    r4u_callee_00332018(handle, 0, result);
    r4u_callee2_002409b8(frame.f_30, value2);
    if (frame.f_30[0] == 0)
    {
      r4u_callee_00257b7c(r4u_str_004a9e28);
    }
    r4u_callee2_00240598(frame.f_30[0], handle, result, 1);
    r4u_callee2_002579ec(frame.f_30);
  }
  return;
}
