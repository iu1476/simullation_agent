/* -*- mode: c++ -*- */
#ifndef cowMapString2String_h
#define cowMapString2String_h

// Begin local includes

#include <cowMap.h>
#include <QString>

COWMAP_ITER_DECL(QString, QString, cowMapString2String);
typedef cowConstMapSortedIt<QString, QString> cowMapString2StringSIT;

#endif // cow_MapString2String_h