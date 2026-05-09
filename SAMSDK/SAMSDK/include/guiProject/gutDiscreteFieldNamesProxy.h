/* -*- mode: c++ -*- */
#ifndef gutDiscreteFieldNamesProxy_h
#define gutDiscreteFieldNamesProxy_h
///////////////////////////////////////////////////////////////////////////////
// File Name: gutDiscreteFieldNamesProxy.h
// Description:
//    This class, derived from the kfdG_DiscreteFieldContainerProxy class, is
//    designed for the query proxy for the DiscreteField names that can be selected
//    by the user via the GUI.
//

// Includes
// Begin local includes
#include <kfdGDiscreteFieldContProxy.h>
#include <kfdCDiscreteField.h>
#include <cowListString.h>

class gutDiscreteFieldNamesProxy : public kfdGDiscreteFieldContProxy
{
public:

    // Constructor and destructor:
    gutDiscreteFieldNamesProxy();
    gutDiscreteFieldNamesProxy(const cowListString& opts);
    virtual ~gutDiscreteFieldNamesProxy();

    void SetClientOptions(const cowListString& opts) { clientOptions = opts; Notify(); }
    void SetClientOptionsWithoutNotify(const cowListString& opts) { clientOptions = opts; }
    const cowListString GetClientOptions() { return clientOptions; }
    const int ClientSize() const { return clientOptions.Length(); }
    // Interface for returning DiscreteField names available for selection:
    cowListString Keys();         // DiscreteField names used by the GUI

    inline void SetShowLocation(kfdCDiscreteField::locationEnum show) { showLocation = show; }
    inline void SetShowFieldType(kfdCDiscreteField::discreteFieldTypeEnum s) { showFieldType = s; }
    inline void SetShowOnlyPartLevel(const bool& onlyPart) { showOnlyPartLevelFields = onlyPart; }

private:
    // Copy constructor and operators with no definitions:
    gutDiscreteFieldNamesProxy(const gutDiscreteFieldNamesProxy&);
    gutDiscreteFieldNamesProxy& operator=(const gutDiscreteFieldNamesProxy&);
    int operator==(const gutDiscreteFieldNamesProxy&) const;
    int operator!=(const gutDiscreteFieldNamesProxy&) const;

    // Members:
    cowListString clientOptions; // 704
    kfdCDiscreteField::locationEnum showLocation; // 736, 184
    kfdCDiscreteField::discreteFieldTypeEnum showFieldType; // 740, 185
    bool showOnlyPartLevelFields; // 744
};

#endif  // #ifdef gutDiscreteFieldNamesProxy_h