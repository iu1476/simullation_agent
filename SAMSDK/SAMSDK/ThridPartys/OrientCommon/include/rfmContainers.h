#ifndef rfmContainers_h
#define rfmContainers_h

#include <omiBtree.h>
#include <QString>

class rfmTableMetadata;
OMIBTREE_DECL(QString, size_t, rfmMapString2FileOffset);
OMIBTREE_DECL(size_t, QString, rfmMapFileOffset2String);
OMIBTREE_DECL(size_t, rfmTableMetadata*, rfmMapFileOffset2MDPtr);

#endif