/* GT PSP EBOOT 0x003a9adc - leaf helper */
#include "r7u_world.h"

void r7u_world_003a9adc(R7uObj_003a9adc_object *object, R7uObj_003a9adc_object2 *object2)
{
  *((u32 *) GT_LOAD_P(void, object->f_0)) = object2->f_0;
  *((u32 *) (GT_LOAD_P(void, object->f_0) + 4)) = object2->f_4;
  *((u32 *) (GT_LOAD_P(void, object->f_0) + 8)) = object2->f_8;
  return;
}
