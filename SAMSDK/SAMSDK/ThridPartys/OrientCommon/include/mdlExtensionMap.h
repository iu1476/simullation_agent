#ifndef mdlExtensionMap_h
#define mdlExtensionMap_h

// Begin local includes
#include <cowMap.h>
#include <QString>
#include <mdlExtension.h>
#include <cowList.h>

COWLIST_DECL(mdlExtensionCOW, mdlExtensionCOWLST);
COWMAP_ITER_DECL(QString, mdlExtensionCOW, mdlExtensionMap);

#endif
