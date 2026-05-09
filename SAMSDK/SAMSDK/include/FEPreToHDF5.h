#ifndef FE_PreToHDF5_h
#define FE_PreToHDF5_h

//pretreatment
//#include "FEModel.h"
// #include <FEAssembly.h>
// #include <FEUtils.h>
// #include <FESubset.h>
// #include <FEStep.h>

//bme_mesh
// #include <SFeatureList.h>
// #include <SFeature.h>
// #include <SFeatureType.h>
// #include <FEMeshData.h>
// #include <FEMeshConnect.h>
// #include <SPrimaryObjectTheory.h>

#include <QString>

//sam
class rgnFSet;
class asoKAssembly;
class ftrFeatureList;
//hdf5
#include "hdf5.h"
#include "H5Cpp.h"
#include "H5StrType.h"
#include "H5Group.h"
#include "H5File.h"
using namespace H5;

class FEPreToHDF5
{
public:
	FEPreToHDF5(QString modelName);
	virtual ~FEPreToHDF5();

 	bool open(const char* path);
	void write();
 	void close();

private:
	//pre
 	void exportPartDataToHDF5();
 	void exportAssemblyDataToHDF5();
	void writeAssemblySetData(Group& nsetParent, Group& elsetParent, const rgnFSet* set, const asoKAssembly& assy, const QString ownerName);

private:
	QString inpModelName;

	H5File m_h5File;
	StrType str_type;
	DataSpace att_datspc;

};

#endif