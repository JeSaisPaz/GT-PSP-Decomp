/* GT PSP EBOOT 0x00299dcc - leaf helper */
#include "r5u_core.h"

void r5u_core_00299dcc(R5uObj_00299dcc_object *object)
{
  R5uFrame_00299dcc frame;
  s32 state;
  u32 *handle;
  GT_STORE_P(object->f_0 , r5u_tbl_004d08c0);
  r5u_callee_00299cb0(1);
  r5u_callee_002579ec(((void *) object) + 0x78);
  r5u_callee_002579ec(((void *) object) + 0x74);
  sceKernelDeleteLwMutex(((void *) object) + 0x4c);
  handle = GT_LOAD_P(void, object->f_48) + (-0xc);
  if (handle != r5u_arru32_00570fd0)
  {
    state = r5u_callee2_0035c804(GT_LOAD_P(void, object->f_48) + (-4), 0xffffffff);
    if (state < 1)
    {
      r5u_callee_0038142c(handle, frame.f_1f);
    }
  }
  handle = GT_LOAD_P(void, object->f_44) + (-0xc);
  if ((handle != r5u_arru32_00570fd0) && ((state = r5u_callee2_0035c804(GT_LOAD_P(void, object->f_44) + (-4), 0xffffffff), state < 1)))
  {
    r5u_callee_0038142c(handle, &frame.f_20);
  }
  r5u_callee_002579ec(((void *) object) + 0x40);
  r5u_callee_002579ec(((void *) object) + 0x3c);
  r5u_callee_002579ec(((void *) object) + 0x38);
  r5u_callee_002579ec(((R5uObj_00299dcc_object *) ((void *) object + 0x34)));
  r5u_callee_0042b9f0(((R5uObj_00299dcc_object *) ((void *) object + 0x2c)));
  r5u_callee_0042b9a4(((R5uObj_00299dcc_object *) ((void *) object + 0x24)));
  r5u_callee_0042c1b0(((R5uObj_00299dcc_object *) ((void *) object + 0xc)), object->f_14);
  r5u_callee_00257b5c(object);
  r5u_callee_00331254(object, 0x80, 4);
  return;
}
