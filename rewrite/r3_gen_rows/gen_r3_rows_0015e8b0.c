/* GT PSP EBOOT 0x0015e8b0 - issue a synchronous IO request and store the result. */
#include "r3_gen_rows.h"

struct R3IoObject {
  u32 handle_00;                 /* +0x00 */
  u8 pad_04[4];                  /* +0x04..+0x07 */
  u8 context_08[0x34];           /* +0x08..+0x3b */
  u32 result_3C;                 /* +0x3c */
  u8 state_40[];                 /* +0x40.. */
};
_Static_assert(offsetof(R3IoObject, context_08) == 0x08, "R3IoObject context_08");
_Static_assert(offsetof(R3IoObject, result_3C) == 0x3c, "R3IoObject result_3C");
_Static_assert(offsetof(R3IoObject, state_40) == 0x40, "R3IoObject state_40");

void gen_r3_rows_0015e8b0(R3IoObject *object, u32 value2, u32 value3)
{
  u8 frame_data[16];
  u32 result;
  (void) value2;
  gen_callee_003e03b0(object, gt_ptr_from_u32(value2));
  gen_callee_003dffb4(object->context_08, object->handle_00, value3, frame_data);
  result = gen_callee_003dfb38(object->context_08, 0x80);
  object->result_3C = result;
  gen_callee_00324d34(object->state_40);
}
