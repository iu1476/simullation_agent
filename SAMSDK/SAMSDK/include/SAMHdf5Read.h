#ifndef FE_HDF5Read_h
#define FE_HDF5Read_h

#include "odbOdb.h"
#include "odbTypes.h"
#include "odbEnum.h"
#include "resResult.h"
#include "resFieldStep.h"
#include "odiKPartInstance.h"
#include "resTypes.h"
#include "resFrame.h"
#include "resFieldDescription.h"
#include <ddbDdb.h>
#include <ddbField.h>
#include "odbSectionPoint.h"

#include "hdf5.h"
#include "H5Cpp.h"
#include "H5StrType.h"
#include "H5Group.h"
#include "H5File.h"

#include <cowMap.T>
#include <cowMapInt2Int.h>
using namespace H5;

class odbSequenceSequenceFloat;

template <class A, class B> class cowMap;
typedef cowMap<int, cowMapInt2Int> cowMapInt2IntMap;

class SAMHdf5Read
{
public:
	SAMHdf5Read();
	virtual ~SAMHdf5Read();

	bool open(const char* path);
	odbOdb& read();
	void close();

private:

	void readSectionCategory(odbOdb& odb);
	void readPart(odbOdb& odb);
	void readMaterial(odbOdb& odb);
	void readSection(odbOdb& odb);

	void readAssembly(odbOdb& odb);
	void readResultData(odbOdb& odb);
	void readDataSet(const Group& parent, resFieldDataFloat& data, bool &isPair);
	odbStep& createOdbStep(odbOdb& odb, const QString& stepName);
	//ddbResult& createStepNew(ddrDdbContainer& ddbCont,odbOdb& odb, const QString& stepName);

public:
	resResult& createStep(odbOdb& odb, const QString& stepName, const int domain);
	void addData(
		odbOdb& odb,
		const QString& fieldName,
		const QString& description,
		resStep& step,
		const odbSequenceString& components,
		const odbSequenceInvariant& validInvar,
		const odbEnum::odbDataTypeEnum& dataType,
		odbEnum::odbResultPositionEnum position,
		const odiKPartInstance& instance,
		const odbSequenceInt& labels,
		resFieldDataFloat& data,
		const odbSequenceSequenceSequenceFloat& coordinateSystem,
		const bool& hasImag,
		resFrame& frame,
		const odbSectionPoint& sectionPoint = odbSectionPoint()
	);

	void WriteData(
		resFrame& frame,
		resFieldDescription& fieldD,
		const resFieldDataFloat& data,
		const odbSequenceSequenceSequenceFloat& coordSystem);

	void WriteVectorData(
		resFrame& frame,
		const resFieldDescription& fieldD,
		const resFieldDataFloat& data,
		const odbSequenceSequenceSequenceFloat& coordSystem);

	void WriteScalarData(
		resFrame& frame,
		const resFieldDescription& fieldD,
		const resFieldDataFloat& data,
		const odbSequenceSequenceSequenceFloat& coordSystem);

	void WriteTensorData(
		resFrame& frame,
		const resFieldDescription& fieldD,
		const resFieldDataFloat& data,
		const odbSequenceSequenceSequenceFloat& coordSystem);

	void AllocatePrin(const Group& parent, resFieldDataFloat& fieldData) const;

private:
	H5File m_h5File;
	char* file_path;
	StrType str_type;
	cowMapInt2IntMap meshElemClassMap;
};

#endif