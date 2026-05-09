#ifndef ddbScopedElementArg_h
#define ddbScopedElementArg_h

// Begin local includes
#include <ddbElementArg.h>
#include <ddbPartInstance.h>
#include <cow2DArray.h>

struct ddbScopedConnectivityEntry
{
	int nodeLabel;
	ddbPartInstance instance;
};

COW2DARRAY_DECL(ddbScopedConnectivityEntry, ddbScopedConnectivity);


class ddbScopedElementArg : public ddbElementArg
{
public:
	ddbScopedElementArg(QString meshType,
		const cowListInt& elementLabels,
		const ddbScopedConnectivity& elementConns,
		int numSectionPts,
		QString catLabel,
		const cowListString& locationLabels);

	ddbScopedElementArg() :ddbElementArg(), connectivity(0, 0) {}
	const ddbScopedConnectivity& ConstGetConns() const;
private:
	ddbScopedConnectivity connectivity;
};

#endif