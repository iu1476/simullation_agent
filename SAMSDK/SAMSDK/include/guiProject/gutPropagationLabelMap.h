/*   -*- mode: c++ -*-   */
#ifndef gutPropagationLabelMap_h
#define gutPropagationLabelMap_h

// Includes

// Begin local includes
#include <mdlPropagationStatus.h>
#include <QString>

class gutPropagationLabelMap
{
public:
    static QString LabelString(mdlPropagationStatusEnm id);
    static QString TreeLabelString(mdlPropagationStatusEnm id);
    static QString TreeLabelString(const QString& id);
};


#endif // gutPropagationLabelMap_h