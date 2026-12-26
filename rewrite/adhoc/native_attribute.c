/* GT PSP EBOOT 0x003838e8 - define a class attribute native with the default descriptor. */
#include "adhoc.h"

u32 adhoc_native_attribute(GtAdhocClassInfo *cls, const char *name,
                            GtAdhocNativeFn get, GtAdhocNativeFn set)
{
    GtAdhocMethodDesc desc;

    desc = gt_desc_00483d10;
    return adhoc_native_attribute_desc_0038382c(cls, name, &desc, get, set);
}
