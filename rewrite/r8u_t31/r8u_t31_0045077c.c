/* GT PSP EBOOT 0x0045077c - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

s32 r8u_t31_0045077c(GenObj_t31_arg0_8cddad *value, u8 value2)
{
  GenFrame_0045077c frame;
  s8 result;
  u8 *handle;
  s32 offset;
  s32 state;
  GenObj_t31_0045077c_ptr2 *entry;
  handle = frame.f_110;
  entry = GT_LOAD_P(GenObj_t31_0045077c_ptr2, value->f_7c);
  if (entry == 0)
  {
    gen_callee_003569fc();
  }
  if (((s8) entry->f_1c) != '\0')
  {
    return (s32) (*((s8 *) R8U_P(R8U_P((((s32) R8U_A(entry)) + value2) + 0x1d))));
  }
  offset = 0;
  do
  {
    *handle = (s8) offset;
    state = offset + 1;
    handle = R8U_P(R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) frame.f_110) + offset))) + 1);
    offset = state;
  }
  while (state != 0x100);
  GT_LOAD_FN(GenVfn_0045077c_1, GT_LOAD_P(GenVt_0045077c_ptr2, entry->f_0)->f_1c)(entry, frame.f_110, R8U_A((void *) frame.f_110) + 0x100, ((s32) R8U_A(entry)) + 0x1d);
  entry->f_1c_u8 = 1;
  offset = gen_callee6_00332170(frame.f_110, ((s32) R8U_A(entry)) + 0x1d, 0x100);
  if (offset == 0)
  {
    result = GT_LOAD_FN(GenVfn_0045077c_2, GT_LOAD_P(GenVt_0045077c_ptr2, entry->f_0)->f_18)(entry, (s32) ((s8) value2));
  }
  else
  {
    entry->f_1c_u8 = 2;
    result = GT_LOAD_FN(GenVfn_0045077c_2, GT_LOAD_P(GenVt_0045077c_ptr2, entry->f_0)->f_18)(entry, (s32) ((s8) value2));
  }
  return (s32) result;
}
