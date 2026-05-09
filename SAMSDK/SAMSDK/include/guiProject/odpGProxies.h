/* -*- mode: c++ -*- */
#ifndef odpGProxies_h
#define odpGProxies_h

//
// Begin local includes
//
#include <omiSingleton.h>
#include <odpGOdbDisplayProxy.h>

// Class definition
class odpGProxies : public omiSingleton<odpGProxies>
{
    friend class omiSingleton<odpGProxies>;
    odpGProxies();
public:

    void Initialize();

    odpGOdbDisplayProxyHandle& OdbDisplayProxy() { return odbDisplayProxy; }

    void SetUseDefaultOpts(bool val) { useDefaultOpts = val; }
    QString GetDefaultOptsOffCmd() const;

    void SetCurPlotState(int val) { curPlotState = val; }
    int  GetCurPlotState() const { return curPlotState; }

private:
    odpGProxies(const odpGProxies&);
    odpGProxies& operator=(const odpGProxies&);
    int operator==(const odpGProxies&) const;
    int operator!=(const odpGProxies&) const;

    odpGOdbDisplayProxyHandle odbDisplayProxy;
    bool useDefaultOpts; // 8
    int  curPlotState; // 12, 3
};

#endif