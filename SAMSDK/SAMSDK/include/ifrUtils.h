/* -*- mode: c++ -*- */
#ifndef ifr_Utils_h
#define ifr_Utils_h
///////////////////////////////////////////////////////////////////////////////

// Forward declarations

// Begin Local Includes

#include <bdoTheory.h>
#include <QString>
#include <mgnCElemTypeTypes.h>

//

class ifrUtils
{
public:

    static bdoTheory ElementTheory(const QString& elementType);

    static mgnCAnalysisFamily ElementFamily(const QString& elementType);

    static QString StripQuotes(const QString& name);

    static bool AllowDoubleSidedSurface(const QString& name);
};

#endif  // #ifdef ifr_Utils_h