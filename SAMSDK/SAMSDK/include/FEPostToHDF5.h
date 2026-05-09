#ifndef FE_PostToHDF5_h
#define FE_PostToHDF5_h

//post treatment
#include "FEOdb.h"
#include "FEDdb.h"
#include "FEDdbPart.h"
#include "FEDdbPartInstance.h"
#include "FEDdbAssembly.h"
#include "FEDdbStep.h"
#include "FEDdbFrame.h"
#include "FEDdbSet.h"
#include "FEDdbSubset.h"
#include <FEDdbVectorFlt.h>
#include <FEDdbScalarFlt.h>
#include <FEDdbTensorFlt.h>
#include <FEDdbTensor3dFullFlt.h>
#include <FEDdbTensor3dPlanarFlt.h>
#include <FEDdbTensor3dSurfaceFlt.h>

//sam
#include <cowMapString2ListInt.h>
//hdf5exprots

//hdf5
#include <hdf5.h>
#include <H5Cpp.h>
using namespace H5;

class FEPostToHDF5
{
public:
	FEPostToHDF5();
	virtual ~FEPostToHDF5();

	bool open(const char* path);
	void write(const FEOdb* odb);
	void close();

private:
	//post
	void writeSectionCategories();
	void writePart();
	void writeAssembly();
	void writeSetData(Group& nsetParent, Group& elsetParent, const FEDdbSet* set, const FEDdbAssembly* assy);
	void writeResultData();
	void writeData(Group& parent, const FEDdbField* ddbField);

private:
	H5File m_h5File;
	const FEOdb* odb;
	StrType str_type;
	DataSpace att_datspc;
};

#endif