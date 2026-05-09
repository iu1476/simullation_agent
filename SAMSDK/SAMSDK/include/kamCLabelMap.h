/*   -*- mode: c++ -*-   */
#ifndef kamCLabelMap_h
#define kamCLabelMap_h

// Includes

// Begin local includes
#include <QString>


///////////////////////////////////////////////////////////////////////////////
//
// File Name: kamK_LabelMap.h
//
// Description: Definition of the label strings.
//

enum kamCTypeLabelEnm 
{
    kamC_TYPE_NONE,
    kamC_TYPE_TABULAR,            // TYP_TIX_kamC_Tabular,
    kamC_TYPE_SMOOTH_STEP,        // TYP_TIX_kamC_SmoothStep,
    kamC_TYPE_EQUALLY_SPACED,     // TYP_TIX_kamC_EquallySpaced,
    kamC_TYPE_PERIODIC,           // TYP_TIX_kamC_Periodic,
    kamC_TYPE_MODULATED,          // TYP_TIX_kamC_Modulated,
    kamC_TYPE_DECAY,              // TYP_TIX_kamC_Decay,
    kamC_TYPE_SOLUTION_DEPENDENT, // TYP_TIX_kamC_SolutionDependent,
    kamC_TYPE_PSD_DEFINITION,     // TYP_TIX_kamC_PsdDefinition,
    kamC_TYPE_SPECTRUM,           // TYP_TIX_kamC_Spectrum
    kamC_TYPE_ACTUATOR_AMPLITUDE, // TYP_TIX_kmaC_ActuatorAmplitude
    kamC_TYPE_USER_AMPLITUDE      // TYP_TIX_kmaC_UserAmplitude
};


enum kamCTimeLabelEnm
{
    kamC_TIME_NONE,
    kamC_TIME_STEP,
    kamC_TIME_TOTAL,
    kamC_TIME_NOT_AVAILABLE
};


class kamCTypeLabelMap  
{
  public:      
    static QString  LabelString(kamCTypeLabelEnm id);
};

class kamCTimeLabelMap  
{
  public:      
    static QString  LabelString(kamCTimeLabelEnm id);
};

#endif // kamCLabelMap_h
