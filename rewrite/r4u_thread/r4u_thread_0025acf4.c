/* GT PSP EBOOT 0x0025acf4 - leaf helper */
#include "r4u_thread.h"

u32 r4u_thread_0025acf4(u32 value, u8 *object2, u32 value3, R4uObj_0025acf4_object4 *object4)
{
  u64 code;
  R4uFrame_0025acf4 frame;
  R4uObj_0025acf4_ptr *entry;
  (void) value3;
  entry = GT_LOAD_P(R4uObj_0025acf4_ptr, object4->f_0);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ac080);
  }
  code = *((u64 *) (((void *) gt_ptr_from_u32(value)) + 0x18)) & GT_LOAD_FN(R4uVfn_0025acf4_1, GT_LOAD_P(R4uVt_0025acf4_ptr, entry->f_0)->f_50)(entry);
  r4u_callee_00259ee8(frame.f_30, 0, (u32) code, (u32) (code >> 32));
  if (((void *) object2) != frame.f_30)
  {
    r4u_callee_00257ad8(object2, frame.f_30[0]);
  }
  return r4u_callee2_002579ec(frame.f_30);
}
