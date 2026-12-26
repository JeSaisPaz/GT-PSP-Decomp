/* GT PSP EBOOT 0x00018318 - MCarCollection script object destructor (variant). */
#include "gtgarage.h"

extern char PTR_FUN_004ba450[];

u32 car_collection_dtor2(GtScriptObject *self, u32 value2, u32 value3, float fvalue4)
{
  (void) value2;
    void *holder;

    GT_STORE_P(self->vtbl , (const void *)PTR_FUN_004ba450);
    holder = (void *)GT_LOAD_P(const void, self->holder);
    if (holder != 0) {
        GT_LOAD_FN(GtDeleteWithFn, *(GT_FNPTR32(GtDeleteWithFn) *) GT_LOAD_P(void, *(GT_PTR32(void) *)holder))(holder, (void *)GT_LOAD_P(void, self->engine), gt_ptr_from_u32(value3), fvalue4);
        GT_STORE_P(self->holder , 0);
        GT_STORE_P(self->engine , 0);
    }
    return FUN_002740b0(self);
}
