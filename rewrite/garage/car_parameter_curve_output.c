/* GT PSP EBOOT 0x000a1c18 - build the 12-entry curve output tables. */
#include "gtgarage.h"

void car_parameter_curve_output(GtCarParameterHandle *h, CarParameterCurveOutput *out)
{
    CarParameterSpecRatios *r = &GT_LOAD_P(CarParameterSpec, GT_LOAD_P(CarParameterData, h->data)->spec)->ratios;
    s32 i;

    for (i = 0; i < 12; ++i) {
        out->value[i] = 0;
        out->ratio_a[i] = 0;
        out->ratio_b[i] = 0;
    }
    out->count = r->count;
    for (i = 0; i < r->count + 1; ++i) {
        out->value[i] = (s16)(s32)(r->values_b[i] * 3.6f);
        out->ratio_a[i] = r->points_x[i];
        out->ratio_b[i] = r->points_y[i];
    }
}
