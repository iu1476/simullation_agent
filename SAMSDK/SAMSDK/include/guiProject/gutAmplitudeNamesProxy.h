/* -*- mode: c++ -*- */
#ifndef gutAmplitudeNamesProxy_h
#define gutAmplitudeNamesProxy_h

//
// Includes
//

// Begin local includes

#include <kamGAmplitudeContainerProxy.h>
#include <cowListString.h>


//
// Class definition
//

class gutAmplitudeNamesProxy : public kamGAmplitudeContainerProxy
{
public:

    // Enum for default amplitude variations:

    enum DefaultAmp { RAMP, STEP, NONE, REQUIRED };

    // Constructor and destructor:

    gutAmplitudeNamesProxy();
    ~gutAmplitudeNamesProxy();

private:

    // Copy constructor and operators with no definitions:
    gutAmplitudeNamesProxy(const gutAmplitudeNamesProxy&);
    gutAmplitudeNamesProxy& operator=(const gutAmplitudeNamesProxy&);
    int operator==(const gutAmplitudeNamesProxy&) const;
    int operator!=(const gutAmplitudeNamesProxy&) const;

public:

    // Interface for setting the step whose amplitude variation determines the
    // step-default amplitude:
    void SetStep(const QString&);

    // Interface for returning amplitude names available for selection:
    // amplitude names used by the GUI
    cowListString Keys();

    // Interface for data member access:

    const QString& StepName() const;
    DefaultAmp DefaultAmplitude() const;
    // Force Ramp/Step/None to be the default, 
    //    not whats required by the step
    void ForceDefaultAmplitude(const DefaultAmp def)
    {
        forcedDefaultAmp = def;
    }
private:

    // Utility method for getting default amplitude of the given step:
    static DefaultAmp GetDefaultAmplitude(const QString&);

    // Members:
    DefaultAmp defaultAmp; // 704, 176 default amplitude
    DefaultAmp forcedDefaultAmp; // 708, 177
    QString stepName; // 712, 89; 720, 90 step name

};


//
// Inline methods
//

inline gutAmplitudeNamesProxy::DefaultAmp gutAmplitudeNamesProxy::DefaultAmplitude() const
{
    return (defaultAmp);
}

inline const QString& gutAmplitudeNamesProxy::StepName() const
{
    return (stepName);
}

#endif  // #ifdef gutAmplitudeNamesProxy_h