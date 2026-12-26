/* GT PSP EBOOT 0x00016a18 - serialised size of the favourite area (30 handles). */
#include "gtgarage.h"

s32 car_collection_serialized_size(void)
{
    return (s32)car_parameter_serialized_size() * 30 + 800;
}
