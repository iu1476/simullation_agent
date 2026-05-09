#ifndef kopKSymbolUtils_h
#define kopKSymbolUtils_h

#include <dtuDatumEnums.h>
#include <gruListSymbolCOW.h>

class asoKScene;
class dtmCDatumRef;
class kopCTask;
class kopCStopCondition;

bool kopKGetCsys(
    const asoKScene& scn,
    const dtmCDatumRef& csys,
    g3dPoint& origin,
    g3dVector& x1,
    g3dVector& x2,
    g3dVector& x3,
    dtuDatumCsysType& csysType
);

#endif