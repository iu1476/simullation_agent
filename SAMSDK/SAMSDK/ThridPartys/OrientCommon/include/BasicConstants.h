#ifndef BasicConstants_h
#define BasicConstants_h

#include <float.h>

#define SAM_PI                    3.14159265358979323846
#define SAM_2_PI				  6.28318530717958647693
#define SAM_PI_2                  1.57079632679489661923
#define SAM_PI_4                  0.78539816339744830962
#define SAM_PI_10                 0.31415926535897932385
#define SAM_PI_16                 0.19634954084936207740
#define SAM_PI_20                 0.15707963267948966192
#define SAM_PI_30				  0.10471975511965977462
#define SAM_SQRT1_2				  0.70710678118654752440

// Begin local includes

static const float floatpi = static_cast<float>(SAM_PI);
static const float float2_pi   = static_cast<float>(SAM_2_PI);
static const float floatpi_2 = static_cast<float>(SAM_PI_2);
static const float floatpi_4 = static_cast<float>(SAM_PI_4);
static const float floatpi_10 = static_cast<float>(SAM_PI_10);
static const float floatpi_20 = static_cast<float>(SAM_PI_20);
static const float floatpi_16 = static_cast<float>(SAM_PI_16);
static const float floatpi_30 = static_cast<float>(SAM_PI_30);
static const float floatsqrt1_2 = static_cast<float>(SAM_SQRT1_2);

static const double double_tpi = SAM_PI;
static const double double_2_tpi = SAM_2_PI;
static const double double_tpi_2 = SAM_PI_2;
static const double double_tpi_4 = SAM_PI_4;
static const double double_tpi_10 = SAM_PI_10;
static const double double_tpi_16 = SAM_PI_16;
static const double double_tpi_20 = SAM_PI_20;
static const double double_tpi_30 = SAM_PI_30;
static const double double_sqrt1_2 = SAM_SQRT1_2;

static const float float_dtor = 0.0174532925199433f;
static const double double_dtor = 0.0174532925199433;

static const float float_rtod = 57.29577951308232f;
static const double double_rtod = 57.295779513082320876798154814;

#endif     // BasicConstants_h
