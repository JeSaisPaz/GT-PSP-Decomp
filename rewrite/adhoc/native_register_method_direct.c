/* GT PSP EBOOT 0x00383108 - define a class method native with the default descriptor. */
#include "adhoc.h"

u32 native_register_method_direct(GtAdhocClassInfo *cls, const char *name,
                                         GtAdhocNativeFn fn)
{
    GtAdhocMethodDesc desc;

    desc = gt_desc_00483d04;
    return adhoc_native_register_method_0038305c(cls, name, &desc, fn);
}
