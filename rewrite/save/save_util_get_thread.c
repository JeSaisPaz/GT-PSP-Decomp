/* GT PSP EBOOT 0x00218B14 - save util instance field at +0x14. */
#include "save.h"

GtSaveUtilInstance *save_util_get_thread(void *instance)
{
    return GT_LOAD_P(GtSaveUtilInstance, ((GtSaveUtilWrapper *)instance)->instance);
}
