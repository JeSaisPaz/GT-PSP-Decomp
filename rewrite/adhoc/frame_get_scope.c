/* GT PSP EBOOT 0x0025d624 - return the frame current scope. */
#include "adhoc.h"

GtAdhocObject *adhoc_frame_get_scope(GtAdhocThread *f)
{
    return GT_LOAD_P(GtAdhocObject, f->scope);
}
