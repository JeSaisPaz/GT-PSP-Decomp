/* GT PSP EBOOT 0x002553b8 - leaf helper */
#include "r4u_st.h"

void *r4u_st_002553b8(void *value, u32 value2, R4uObj_002553b8_value3 *value3)
{
  R4uFrame_002553b8 frame;
  u32 *word;
  (void) value2;
  if ((value3->f_1c == 0) && (value3->f_18 == 0))
  {
    r4u_callee_00257b7c(r4u_str_004ab934);
  }
  /* the long value sits behind f_1c, else behind the f_18 holder's +0xc pointer */
  word = (value3->f_1c != 0) ? (u32 *) gt_ptr_from_u32((u32) value3->f_1c) : (u32 *) gt_ptr_from_u32(*(u32 *) ((void *) gt_ptr_from_u32((u32) value3->f_18) + 0xc));
  r4u_callee_0027f160(frame.f_20, (((u64) word[1]) << 32) | word[0]);
  r4u_callee_00257a78(value, frame.f_20);
  r4u_callee_002579ec(frame.f_20);
  return value;
}
