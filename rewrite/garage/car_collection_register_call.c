/* GT PSP EBOOT 0x000170cc - trigger MCarCollection registration. */
#include "gtgarage.h"

void car_collection_register_call(void)
{
    car_collection_register(1, 0xffffu);
}
