/* GT PSP EBOOT 0x00392b54 - append a formatted descriptor to a vector slot */
#include "gen_bulk2_38_a.h"

void gen_38_a_00392b54(GenObj_38_a_arg0_1688ab *vector, u32 format, u32 first, u32 second, u32 third, u32 fourth, u32 fifth, u32 sixth)
{
  u32 arguments[6];
  u8 payload[1028] __attribute__((aligned(16)));
  u8 output_flag[3];
  u8 cleanup_marker;
  u8 *result GT_SLOT_INIT;
  u8 *element;
  u8 *insert_position;
  s32 release_status;

  arguments[0] = first;
  arguments[1] = second;
  arguments[2] = third;
  arguments[3] = fourth;
  arguments[4] = fifth;
  arguments[5] = sixth;
  gen_callee_003333ec(payload, format, arguments);
  gen_callee_0038fcd8(&result, payload, output_flag);
  element = GT_LOAD_P(u8, vector->f_4);
  if (element == GT_LOAD_P(u8, vector->f_8))
  {
    gen_callee_00392974(vector, element, &result);
  }
  else
  {
    insert_position = 0;
    if (element != 0)
    {
      gen_callee_0039032c((s32 *)(void *)element, &result);
      insert_position = GT_LOAD_P(u8, vector->f_4);
    }
    GT_STORE_P(vector->f_4 , insert_position + 4);
  }
  if (((result - 0xc) != gen_arru8_00571298) &&
      ((release_status = gen_callee_0035c804(result - 4, 0xffffffff), release_status < 1)))
  {
    gen_callee_0038f554(result - 0xc, &cleanup_marker);
  }
  return;
}
