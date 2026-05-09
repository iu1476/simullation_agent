#ifndef ddrExtensionTable_h
#define ddrExtensionTable_h

// Begin local includes
#include <clsxcMap.h>
#include <mdlExtension.h>
#include <mdlExtensionMap.h>
#include <mdlOdbExtensionTable.h>
#include <cowList.h>

CLSxcMAP_DECL_ADD(QString, mdlExtensionCOW, mdlExtension, ddrExtensionMap);

MDLODBEXTENSIONTABLE_DECL(mdlExtension, ddrExtensionTable);

#endif