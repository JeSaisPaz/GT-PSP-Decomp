/* GT PSP EBOOT 0x00017068 - engine collection data of a script wrapper. */
#include "gtgarage.h"

GtCarCollectionData *car_collection_engine_of(GtScriptObject *self)
{
    return (GtCarCollectionData *)GT_LOAD_P(void, self->engine);
}
