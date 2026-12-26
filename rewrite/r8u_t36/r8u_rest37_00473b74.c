/* GT PSP EBOOT 0x00473b74 - leaf helper */
#include "r8u_t36.h"
#pragma GCC optimize ("O1")
#pragma GCC diagnostic ignored "-Wmisleading-indentation"
#pragma GCC diagnostic ignored "-Wunused-value"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

GenObj_rest37_arg0_6a6c24 *r8u_rest37_00473b74(GenObj_rest37_arg0_6a6c24 *object, GenObj_rest37_arg1_0ed938 *value2, u32 value3, u32 value4, u32 value5, GenObj_rest37_arg6_51f084 *object6)
{
  s32 state;
  u32 word;
  u32 word2;
  u32 word3;
  u32 word4;
  u32 word5;
  u32 word6;
  u32 word7;
  u32 word8;
  u64 result;
  (void) value3;
  (void) value4;
  (void) value5;
  word8 = object6->f_14;
  word2 = *((u32 *) (void *) object6);
  word3 = object6->f_4;
  word5 = object6->f_8;
  word6 = object6->f_c;
  word7 = object6->f_10;
  object->f_0 = 0xffffffff;
  object->f_8 = 0;
  object->f_c = 0;
  object->f_10 = 0;
  object->f_14 = 0;
  object->f_18 = 0;
  object->f_1c = 0;
  object->f_4 = 0xffffffff;
  state = gen_callee_dba182_00472b7c(value2);
  if (state != 0)
  {
    result = gen_callee_c709ba_fix82301c_0035d8ac(R8U_P(R8U_A((void *) value2) + 0x24), 0, value3, value4, value5);
    word = value2->f_78;
    word4 = value2->f_94;
    object->f_0_u64 = result;
    value2->f_9c = word4;
    value2->f_c = word;
    value2->f_81 = 0;
    value2->f_82 = 0;
    value2->f_a0 = word4;
    value2->f_4 = word;
    value2->f_8 = word;
    value2->f_14 = 0;
    value2->f_10 = 0;
    value2->f_18 = 0;
    value2->f_48 = word2;
    value2->f_4c = word3;
    value2->f_50 = word5;
    value2->f_54 = word6;
    value2->f_58 = word7;
    value2->f_5c = word8;
    object->f_8 = word2;
    object->f_c = word3;
    object->f_10 = word5;
    object->f_14 = word6;
    object->f_18 = word7;
    object->f_1c = word8;
  }
  return object;
}
