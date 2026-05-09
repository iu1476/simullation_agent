#ifndef FE_HDF5Read_h
#define FE_HDF5Read_h

#include "FEOdb.h"
#include "FEDdb.h"
#include "FEDdbPart.h"
#include "FEDdbPartInstance.h"
#include "FEDdbAssembly.h"
#include "FEDdbStep.h"
#include "FEDdbFrame.h"
#include <FEDdbVectorFlt.h>
#include <FEDdbScalarFlt.h>
#include <FEDdbTensorFlt.h>
#include <FEDdbTensor3dFullFlt.h>
#include <FEDdbTensor3dPlanarFlt.h>
#include <FEDdbTensor3dSurfaceFlt.h>
#include "hdf5.h"
#include "H5Cpp.h"
#include "H5StrType.h"
#include "H5Group.h"
#include "H5File.h"
using namespace H5;

class FEHDF5Read
{
public:
	FEHDF5Read();
	virtual ~FEHDF5Read();

	bool open(const char* path);
	FEOdb* read();
	void close();

private:

	void readSectionCategory(FEOdb* odb);
	void readPart(FEOdb* odb);
	void readAssembly(FEOdb* odb);
	void readResultData(FEOdb* odb);
	void readDataSet(const Group& parent, float*& realData, float*& imagData);

private:
	H5File m_h5File;
	char* file_path;
	StrType str_type;
	std::map<std::pair<std::string, int>, int> classCountMap;
};

#endif