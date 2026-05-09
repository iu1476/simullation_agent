#ifndef kfdKUtils_h
#define kfdKUtils_h

#include <cowMapString2Double.h>
#include <cowMapInt2ListInt.h>
#include <bmeTypes.h>
#include <kfdCDiscreteField.h>
#include <cowMapInt2Double.h>
#include <kfdCMappedField.h>
#include <cow2DArrayDouble.h>
#include <cowMapString2ListDouble.h>

class asoKAssembly;
class rgnKRegion;


void kfdKConvertEntityMapToLabels(
	const asoKAssembly&,
	cowMapInt2ListInt& idMap,
	bmeCType type
);

cowListDouble kfdKEvalDiscreteField(
	const cowMapInt2ListInt& idMap,
	const kfdCDiscreteField& field,
	const QString& modelName,
	bmeCType type
);

cowListDouble kfdKVectorDiscreteField(
	const cowMapInt2ListInt& idMap,
	const kfdCDiscreteField& field,
	const QString& modelName,
	bmeCType type
);



cowMapString2Double kfdKComputeDiscreteField(
	const kfdCDiscreteField& field,
	const QString& modelName,
	bmeCType type,
	rgnKRegion* region,
	QList<QString>& insertionOrder
);

cowMapString2Double kfdKComputeMappedFieldValues(
	const QString& modelName,
	const rgnKRegion* region,
	const kfdCMappedField& mappedField,
	cowListDouble elemInfo,
	QList<QString>& insertionOrder
);

cowMapString2ListDouble kfdKOdbMeshValues(
	const QString& modelName,
	const rgnKRegion* region,
	const kfdCMappedField& mappedField,
	cowListDouble nodeInfo,
	QList<QString> & insertionOrder
);


#endif