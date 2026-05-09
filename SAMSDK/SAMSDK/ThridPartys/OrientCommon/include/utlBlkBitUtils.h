#ifndef utlBlkBitUtils_h
#define utlBlkBitUtils_h


// This file contains utils for omi_BlkBitVect and related classes

// Begin local includes
#include <cowListString.h>
#include <QStringList>
#include <QVector>

class  omiBlkBitVect;

class utlBlkBitUtils
{
public:
	static cowListString GetMaskString(const omiBlkBitVect& mask);
	static QStringList GetMaskStringForRemote(const omiBlkBitVect& mask);
	static void GetMaskFromString(const cowListString& maskStr, omiBlkBitVect& mask);
	static void GetLabelsFromString(QString inputString, QVector<int>& outputArray);
};

#endif // #ifdef utl_BlkBitUtils_h