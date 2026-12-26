/* GT PSP EBOOT 0x0043a4e8 - leaf helper */
#include "r8u_t34.h"
#pragma GCC optimize ("O1")
#pragma GCC diagnostic ignored "-Wmisleading-indentation"
#pragma GCC diagnostic ignored "-Wunused-value"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r8u_rest37_0043a4e8(GenObj_rest37_arg0_cd63f9 *object, GenObj_rest37_arg1_5f5451 *object2, u32 *object3)
{
  u32 word;
  u32 state;
  u32 result;
  u32 result2;
  u32 *handle = 0;
  GenObj_rest37_0043a4e8_ptr2 *entry;
  s32 offset;
  s32 offset2;
  s32 offset3;
  offset3 = (((s32) R8U_A(object2)) - ((s32) R8U_A(object))) >> 3;
  if (0xf < (((s32) R8U_A(object2)) - ((s32) R8U_A(object))))
  {
    offset2 = (offset3 + (-2)) / 2;
    handle = R8U_P(R8U_A((void *) object) + ((offset2 * 2) * 4));
    offset = 0;
    while (1)
    {
      gen_callee_334650_0043a380(object, offset2 - offset, offset3, 0, handle[0], handle[1], handle);
      handle = R8U_P(R8U_A((void *) handle) + (-8));
      if (offset2 == offset)
        break;
      offset = offset + 1;
    }

  }
  if (R8U_A(object2) < R8U_A(object3))
  {
    state = object2->f_4;
    entry = (void *) object2;
    while (1)
    {
      if ((((s32) object->f_4) < ((s32) state)) || ((state == object->f_4) && (object->f_0 < entry->f_0)))
      {
        word = object->f_4;
        result = entry->f_0;
        result2 = entry->f_4;
        entry->f_0 = object->f_0;
        entry->f_4 = word;
        gen_callee_334650_0043a380(object, 0, offset3, state, result, result2, entry);
      }
      handle = R8U_P(R8U_A((void *) entry) + 8);
      if (R8U_A(object3) <= R8U_A(handle))
        break;
      state = entry->f_c;
      entry = (void *) handle;
    }

  }
  gen_callee_2a037d_0043a450(object, object2, handle);
  return;
}
