/* GT PSP EBOOT 0x0035453c - leaf helper */
#include "p2_b13_00.h"
void gen_p2_b13_00_0035453c(u32 value, u8 value2)
{
  u32 result;
  u32 call_result;
  u32 out_value;
  u8 status_value;
  status_value = value2;
  switch (value)
  {
    case 0x42:
      result = 0x402;
      call_result = 0x30a;
      out_value = 0x302;
      status_value = 0xff;
      value2 = 0xff;
      break;

    default:
      result = 0x400;
      call_result = 0x302;
      out_value = 0x303;
      status_value = 0xff;
      value2 = 0xff;
      break;

    case 0x48:
      result = 0x400;
      call_result = 0x302;
      out_value = 0x30a;
      status_value = 0xff;
      value2 = 0xff;
      break;

    case 0x52:
      result = 0x402;
      call_result = 0x30a;
      out_value = 0x304;
      status_value = 0xff;
      value2 = 0xff;
      break;

    case 0x54:
      result = 0x400;
      call_result = 0x304;
      out_value = 0x305;
      status_value = 0xff;
      value2 = 0xff;
      break;

    case 0x58:
      result = 0x400;
      call_result = 0x304;
      out_value = 0x30a;
      status_value = 0xff;
      value2 = 0xff;
      break;

    case 0x62:
      result = 0x402;
      call_result = 0x30a;
      out_value = 0x30a;
      status_value = 0xff;
      break;

    case 100:
      result = 0x400;
      call_result = 0x30a;
      out_value = 0x30a;
      value2 = ~value2;
      break;

    case 0x68:
      result = 0x400;
      call_result = 0x30a;
      out_value = 0x30a;
      value2 = 0xff;
      break;

    case 0x84:
      result = 0x401;
      call_result = 0x302;
      out_value = 0x302;
      status_value = 0xff;
      value2 = 0xff;
      break;

    case 0x89:
      result = 0x400;
      call_result = 0x30a;
      out_value = 0x302;
      status_value = 0;
      value2 = 0xff;
      break;

    case 0x99:
      result = 0x400;
      call_result = 0x30a;
      out_value = 0x304;
      status_value = 0;
      value2 = 0xff;
      break;

    case 0xa4:
      result = 0x401;
      call_result = 0x30a;
      out_value = 0x30a;
      break;

    case 0xa8:
      result = 0x400;
      call_result = 0x30a;
      out_value = 0x30a;
      value2 = 0;
      break;

    case 0xa9:
      result = 0x400;
      call_result = 0x30a;
      out_value = 0x30a;
      status_value = 0;

  }

  FUN_003544d0(result, call_result, out_value);
  FUN_003544f4(status_value, status_value, status_value);
  FUN_003543fc(value2, value2, value2);
  return;
}
