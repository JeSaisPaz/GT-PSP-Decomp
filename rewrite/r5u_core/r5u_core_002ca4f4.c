/* GT PSP EBOOT 0x002ca4f4 - leaf helper */
#include "r5u_core.h"

void r5u_core_002ca4f4(R5uObj_002ca4f4_object *object)
{
  u32 *handle;
  u32 *handle2;
  handle = ((void *) object) + 0x420;
  GT_STORE_P(object->f_0 , r5u_tbl_004d2b28);
  r5u_callee_002c9d14(object);
  handle2 = ((void *) object) + 0x334;
  sceMpegFinish();
  r5u_callee2_0032ae2c(((void *) object) + 0x2c);
  r5u_callee2_0032ae2c(((void *) object) + 0x18);
  r5u_callee2_0032ae2c(((void *) object) + 4);
  if ((handle != 0) && (((void *) handle) != (((void *) object) + 0x510)))
  {
    r5u_callee_00324dc4(((R5uObj_002ca4f4_object *) ((void *) object + 0x4a0)));
    r5u_callee_00324be0(((R5uObj_002ca4f4_object *) ((void *) object + 0x474)));
    r5u_callee_00324be0(((R5uObj_002ca4f4_object *) ((void *) object + 0x448)));
    r5u_callee_00324dc4(handle);
  }
  if ((handle2 != 0) && (handle2 != handle))
  {
    r5u_callee_00324dc4(((R5uObj_002ca4f4_object *) ((void *) object + 0x3b8)));
    r5u_callee_00324be0(((R5uObj_002ca4f4_object *) ((void *) object + 0x38c)));
    r5u_callee_00324be0(((R5uObj_002ca4f4_object *) ((void *) object + 0x360)));
    r5u_callee_00324be0(handle2);
  }
  r5u_callee_00324dc4(((R5uObj_002ca4f4_object *) ((void *) object + 0x164)));
  r5u_callee_00308808(((R5uObj_002ca4f4_object *) ((void *) object + 0x40)));
  r5u_callee_00360654(object);
  return;
}
