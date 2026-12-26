/* GT PSP EBOOT 0x0043a380 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_0043a380(s32 value, void *value2, s32 value3, u32 value4, u32 value5, u32 value6)
{
  (void) value4;
  GenObj_t31_0043a380_ptr3 *entry;
  GenObj_t31_0043a380_ptr3 *entry2;
  GenObj_t31_0043a380_ptr3 *entry3;
  u32 state;
  u32 word;
  u8 *handle;
  void *handle2;
  void *handle3;
  handle = R8U_P((R8U_A(value2) * 2) + 2);
  handle2 = value2;
  if (R8U_A(handle) < value3)
  {
    handle3 = value2;
    do
    {
      entry3 = (GenObj_t31_0043a380_ptr3 *) R8U_P(R8U_P(value + (R8U_A(handle) * 8)));
      state = entry3->f_4;
      if ((((s32) ((u32 *) entry3)[-1]) < ((s32) state)) || ((handle2 = handle, (state == ((u32 *) entry3)[-1]) && (((u32 *) entry3)[-2] < entry3->f_0))))
      {
        entry3 = (GenObj_t31_0043a380_ptr3 *) R8U_P(R8U_P(value + ((R8U_A(handle) + (-1)) * 8)));
        state = entry3->f_4;
        handle2 = R8U_P(R8U_A(handle) + (-1));
      }
      handle = R8U_P((R8U_A(handle2) * 2) + 2);
      entry = (GenObj_t31_0043a380_ptr3 *) R8U_P(R8U_P((R8U_A(handle3) * 8) + value));
      entry->f_0 = entry3->f_0;
      entry->f_4 = state;
      handle3 = handle2;
    }
    while (R8U_A(handle) < value3);
  }
  if (value3 == R8U_A(handle))
  {
    handle = R8U_P((value3 * 8) + value);
    word = *((u32 *) R8U_P(R8U_P(R8U_A(handle) + (-4))));
    entry2 = (GenObj_t31_0043a380_ptr3 *) R8U_P(R8U_P((R8U_A(handle2) * 8) + value));
    entry2->f_0 = *((u32 *) R8U_P(R8U_P(R8U_A(handle) + (-8))));
    handle2 = R8U_P(value3 + (-1));
    entry2->f_4 = word;
  }
  gen_callee_0043a2a0(value, handle2, value2, 0, value5, value6);
  return;
}
