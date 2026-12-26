/* GT PSP EBOOT 0x002c6144 - leaf helper */
#include "r5_up108.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

u32 r5_up108_002c6144(s32 source)
{
  if (source < (-0x7faaf6fa))
  {
    if ((-0x7faaf6fd) < source)
    {
      return 0x80001029;
    }
    if (source < (-0x7ffdfcdb))
    {
      if (((-0x7ffdfcde) < source) || (source == (-0x7ffdfe6d)))
      {
        return 0x80001015;
      }
      if (source < (-0x7ffdfe6c))
      {
        if (source == (-0x7fffffff))
        {
          return 0x8000102f;
        }
        if (source == (-0x7ffefffe))
        {
          return 0x80001014;
        }
      }
      else
      {
        if (source == (-0x7ffdfce0))
        {
          return 0x80001015;
        }
        if (source == (-0x7ffdfcdf))
        {
          return 0x80001016;
        }
      }
    }
    else
    {
      if ((-0x7faaf6fe) < source)
      {
        return 0x8000102b;
      }
      if ((-0x7faaf700) < source)
      {
        return 0x80001028;
      }
      if (source == (-0x7ffdfcdb))
      {
        return 0x80001017;
      }
    }
  }
  else
  {
    if (source == (-0x7faaf6ee))
    {
      return 0x80001028;
    }
    if (source < (-0x7faaf6ed))
    {
      if (source < (-0x7faaf6f6))
      {
        if (source < (-0x7faaf6f9))
        {
          return 0x80001028;
        }
        return 0x80001029;
      }
      if (source == (-0x7faaf6f0))
      {
        return 0x8000102a;
      }
      if (source == (-0x7faaf6ef))
      {
        return 0x8000102b;
      }
    }
    else
    {
      if (source == (-0x7faaf6eb))
      {
        return 0x8000102e;
      }
      if (source < (-0x7faaf6ea))
      {
        if (source == (-0x7faaf6ed))
        {
          return 0x8000102c;
        }
        if (source == (-0x7faaf6ec))
        {
          return 0x8000102d;
        }
      }
      else
      {
        if (source == (-0x7faaf6ea))
        {
          return 0x80001028;
        }
        if (source == (-0x7faaf6e9))
        {
          return 0x8000102c;
        }
      }
    }
  }
  return 0x80001063;
}
