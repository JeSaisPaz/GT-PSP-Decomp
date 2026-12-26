/* GT PSP EBOOT 0x00016768 - MCarCollection class type descriptor value. */
#include "gtgarage.h"

void *car_collection_class_type(void)
{
    return GT_LOAD_P(void, DAT_004deac0);
}
