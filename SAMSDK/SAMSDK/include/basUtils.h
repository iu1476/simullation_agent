/* -*- mode: c++ -*- */
#ifndef basUtils_h
#define basUtils_h
///////////////////////////////////////////////////////////////////////////////

// Forward declarations

// Begin Local Includes
#include <QString>

//

class basUtils
{
public:
    static bool GetModelName(int modelId, QString&);
    static QString GetUpgradedOdbFileName(const QString&);
    static QString RunRemoteConverter(QString&);

};

#endif  // #ifdef basUtils_h