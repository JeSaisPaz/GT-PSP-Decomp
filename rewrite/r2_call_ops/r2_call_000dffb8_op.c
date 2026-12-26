/* GT PSP EBOOT 0x000dffb8 - create paired effect objects */
#include "r2_call_ops.h"

void *r2_call_000dffb8_op(void)
{
  s32 code1 = r2_fn_003052f0();
  s32 code2 = r2_fn_00305308();
  s32 probe1 = code1;
  s32 probe2 = code2;
  GenObj_mech_co_000dffb8_tmp2 *object1 = 0;
  GenObj_mech_co_000dffb8_tmp2 *object2 = 0;
  void *result;

  if (code1 == 0)
  {
    probe2 = 0;
    probe1 = code2;
  }
  if (probe1 == 0x10)
  {
    object1 = r2_fn_a_0035e344(0x5c0);
    r2_fn_a_000e7088(object1, 1);
  }
  else if (probe1 == 0x100)
  {
    object1 = r2_fn_a_0035e344(0x5c0);
    r2_fn_a_000e6a7c(object1);
  }
  if (probe2 == 0x10)
  {
    object2 = r2_fn_a_0035e344(0x5c0);
    r2_fn_a_000e7088(object2, 1);
  }
  else if (probe2 == 0x100)
  {
    object2 = r2_fn_a_0035e344(0x5c0);
    r2_fn_a_000e6a7c(object2);
  }
  if ((object1 != 0) && (code1 == 0))
    object1->f_534 = 1;
  if (object2 != 0)
    object2->f_534 = 2;
  result = 0;
  if (object1 != 0)
  {
    result = r2_fn_a_0035e344(8);
    r2_fn_000e0114(result, object1, object2);
  }
  return result;
}
