/* GT PSP EBOOT 0x000182b8 - MCarCollection script object destructor. */
#include "gtgarage.h"

extern char PTR_FUN_004ba450[];

u32 car_collection_dtor(GtScriptObject *self)
{
    void *holder;

    GT_STORE_P(self->vtbl , (const void *)PTR_FUN_004ba450);
    holder = (void *)GT_LOAD_P(const void, self->holder);
    if (holder != 0) {
        GT_LOAD_FN(GtDeleteWithFn, *(GT_FNPTR32(GtDeleteWithFn) *) GT_LOAD_P(void, *(GT_PTR32(void) *)holder))(holder, (void *)GT_LOAD_P(void, self->engine), 0, 0.0f);
        GT_STORE_P(self->holder , 0);
        GT_STORE_P(self->engine , 0);
    }
    return FUN_002740b0(self);
}
