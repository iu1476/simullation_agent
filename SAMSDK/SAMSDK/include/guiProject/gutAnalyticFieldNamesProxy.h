/* -*- mode: c++ -*- */
#ifndef gutAnalyticalFieldNamesProxy_h
#define gutAnalyticalFieldNamesProxy_h

// Includes
// Begin local includes
#include <kfdGAnalyticalFieldContProxy.h>
#include <cowListString.h>

class gutAnalyticalFieldNamesProxy : public kfdGAnalyticalFieldContainerProxy
{
public:
    // Constructor and destructor:
    gutAnalyticalFieldNamesProxy();
    gutAnalyticalFieldNamesProxy(const cowListString& opts);
    ~gutAnalyticalFieldNamesProxy();

    void SetClientOptions(const cowListString& opts) { clientOptions = opts; Notify(); }
    const cowListString GetClientOptions() { return clientOptions; }
    const int ClientSize() const { return clientOptions.Length(); }
    // Interface for returning AnalyticalField names available for selection:
    cowListString Keys();         // AnalyticalField names used by the GUI
    void SetShowFields(const bool& show) { showFields = show; Notify(); }
    void SetShowMappedFields(const bool& show) { showMappedFields = show; Notify(); }
private:
    // Copy constructor and operators with no definitions:
    gutAnalyticalFieldNamesProxy(const gutAnalyticalFieldNamesProxy&);
    gutAnalyticalFieldNamesProxy& operator=(const gutAnalyticalFieldNamesProxy&);
    int operator==(const gutAnalyticalFieldNamesProxy&) const;
    int operator!=(const gutAnalyticalFieldNamesProxy&) const;

    // Members:
    cowListString clientOptions; // 704
    bool showFields; // 736
    bool showMappedFields; // 737
};

#endif  // #ifdef gutAnalyticalFieldNamesProxy_h