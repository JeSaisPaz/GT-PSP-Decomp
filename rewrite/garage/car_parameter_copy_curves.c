/* GT PSP EBOOT 0x000a1af4 - copy the 16 spec curve entries to an output buffer. */
#include "gtgarage.h"

void car_parameter_copy_curves(GtCarParameterHandle *h, CarParameterSpecCurveEntry *out)
{
    GtCarParameterSpec *spec = GT_LOAD_P(CarParameterSpec, GT_LOAD_P(CarParameterData, h->data)->spec);
    s32 i;

    for (i = 0; i < 16; ++i)
        out[i] = spec->curves[i];
}
