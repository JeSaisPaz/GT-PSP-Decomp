/* GT PSP EBOOT 0x00092cc8 - set organizer handler callback */
#include "r1b_leaves.h"

void organizer_handler_set_00092cc8(OrganizerHandlerTable *self, u32 index, void *callback)
{
    GT_STORE_P(self->callback[index] , callback);
}
