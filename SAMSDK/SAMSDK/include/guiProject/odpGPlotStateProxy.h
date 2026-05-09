/* -*- mode: c++ -*- */
#ifndef odpGPlotStateProxy_h
#define odpGPlotStateProxy_h

//
// Begin local includes
//
#include <qryGMemberProxy.h>

//
// SECTION: Class definition
//

class odpGPlotStateProxy : public qryGMemberProxy
{
public:
    odpGPlotStateProxy(const QString& vpName);
    ~odpGPlotStateProxy();

    int PlotState();

private:
    odpGPlotStateProxy(const odpGPlotStateProxy&);
    odpGPlotStateProxy& operator=(const odpGPlotStateProxy&);
    bool operator==(const odpGPlotStateProxy&);
    bool operator!=(const odpGPlotStateProxy&);
};

#endif // ifdef odpGPlotStateProxy_h