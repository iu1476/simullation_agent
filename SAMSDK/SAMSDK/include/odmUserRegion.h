#ifndef odmUserRegion_h
#define odmUserRegion_h

//
// SECTION: System includes
//

//
// Begin Local includes
//
#include <odmKey.h>
#include <odmRegion.h>
#include <cowListString.h>

class odmUserRegion : public odmRegion
{

public:
	/// Constructor
	odmUserRegion(
		const odmRegionKey& key,
		const odmInstance* inst,
		const odmInstanceRegions& instRegions
	);

	/// Destructor
	virtual ~odmUserRegion();

	virtual bool isUserRegion() const { return true; }

private:
	void processUserRegions(const odmInstanceRegions& instRegions);
	void createNodeMap();

	/// Unimplemented copy constructor
	odmUserRegion(const odmUserRegion&);

	/// Unimplemented assignment operator
	odmUserRegion& operator=(const odmUserRegion& rhs);

};

#endif // #ifndef odmUserRegion_h