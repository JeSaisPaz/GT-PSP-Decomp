/* GT PSP EBOOT 0x00017070 - base Object class type pointer. */
#include "gtgarage.h"

void *car_collection_base_type(void)
{
    return GT_LOAD_P(void, PTR_s_Object_004db7c4);
}
