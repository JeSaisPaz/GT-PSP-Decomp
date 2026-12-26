/* GT PSP EBOOT 0x0012feb0 - leaf helper */
#include "b04_course_04.h"
extern s32 FUN_feb0_001328dc(u32 ctx, u64 key);
extern void FUN_feb0_00132584(u32 ctx, u64 key, void *out);
u32 gen_b04_course_04_0012feb0(Arg0Object_7be7d7 *value)
{
  u8 buf[32];
  u64 key;
  u8 result;
  u32 call_result;
  s32 state;
  __builtin_memcpy(&key, ((const u8 *) value) + 0x50, 8);
  call_result = FUN_001323fc();
  state = FUN_feb0_001328dc(call_result, key);
  if (state != 0)
  {
    call_result = FUN_001323fc();
    FUN_feb0_00132584(call_result, key, buf);
    result = FUN_0012e4ec(value, buf[4], buf[6], buf[5]);
    value->u8_148 = result;
    result = FUN_0012e4ec(value, buf[16], buf[18], buf[17]);
    value->u8_149 = result;
    result = FUN_0012e4ec(value, buf[8], buf[10], buf[9]);
    value->u8_14a = result;
    result = FUN_0012e4ec(value, buf[20], buf[22], buf[21]);
    value->u8_14b = result;
    result = FUN_0012e4ec(value, buf[12], buf[14], buf[13]);
    value->u8_14c = result;
    result = FUN_0012e4ec(value, buf[24], buf[26], buf[25]);
    value->u8_14d = result;
    return (u8) (1);
  }
  return (u8) (0);
}
