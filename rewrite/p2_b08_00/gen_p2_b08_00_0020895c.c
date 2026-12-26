/* GT PSP EBOOT 0x0020895c - leaf helper */
#include "p2_b08_00.h"
u32 gen_p2_b08_00_0020895c(Arg0Object_61f7fe *value)
{
  u32 result;
  u32 call_result;
  call_result = value->u32_1c;
  result = FUN_00208918();
  return FUN_001a530c(call_result, result);
}
