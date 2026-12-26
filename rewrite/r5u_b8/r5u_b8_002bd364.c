/* GT PSP EBOOT 0x002bd364 - destructor that also frees the object itself. */
#include "r5u_b8.h"

void r5u_b8_002bd364(R5uB8DestrObj_002bd364 *object)
{
  r5u_b8_destroy_destructor_002bd364(object);
  r5u_callee_00360654(object);
}
