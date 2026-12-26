/* GT PSP EBOOT 0x00017bf4 - engine collection data of a script wrapper (variant). */
#include "gtgarage.h"

void *car_collection_engine_of_script(GtScriptObject *self)
{
    return GT_LOAD_P(void, self->engine);
}
