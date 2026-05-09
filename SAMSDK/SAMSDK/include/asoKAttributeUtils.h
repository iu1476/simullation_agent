/*   -*- mode: c++ -*-   */
#ifndef asoKAttributeUtils_h
#define asoKAttributeUtils_h

// Includes

// Begin local includes
#include <utlBtreeString2Int.h>
#include <omiIntTablePtr.h>

// Forward declarations
class asoKAssembly;
class QString;
class ptoCPartAttribute;
class ptoCPartAttributeList;
class ptoCConnectorOrientation;
class rgnCRegion;
class gslPoint;
class dtuDatum;



// Class definition

class asoKAttributeUtils
{
public:

	asoKAttributeUtils() {};

	static utlBtreeString2Int GetConnectorMap(
		const ptoCPartAttributeList& aolist, 
		bool fromOrients = true
	);

	static QString FindNewCnxStamp(const utlBtreeString2Int& csaStamps);

	static utlBtreeString2Int FindAllCnxStamps(const asoKAssembly& assy);

	static bool FindOrientation(
		const rgnCRegion& inputRegion,
		const asoKAssembly* assy,
		const QString& modelName,
		int& orientIndex,
		ptoCConnectorOrientation& connOri,
		omiIntTablePtr* oriRegionTable = NULL
	); //region from connector orient list for optimization when caling repeatedly , will get populated inside fxn as needed during repeated calls
	//remember to clear if allocated!

	static int FindAttributeFromEntityId(
		uint entityId,
		const asoKAssembly* assy,
		const QString& modelName,
		const ptoCPartAttributeList& list
	);

	static int FindAttributeFromRegion(
		const rgnCRegion& inputRegion,
		const asoKAssembly* assy,
		const QString& modelName,
		const ptoCPartAttributeList& list
	);

	static dtuDatum* ComputeLocalCsys(
		const asoKAssembly* assy,
		const QString& modelName,
		const gslPoint& point1,
		const gslPoint& point2,
		const ptoCConnectorOrientation& connOri,
		int end
	); //end=1 or end=2
};

#endif  // #ifdef asoKAttributeUtils_h