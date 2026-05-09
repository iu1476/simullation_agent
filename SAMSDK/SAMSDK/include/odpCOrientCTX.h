/* -*- mode: c++ -*- */
#ifndef odpCOrientCTX_h
#define odpCOrientCTX_h

//
// Begin local includes
//
#include <odpCGenericPlotCTX.h>
#include <odpCQuaternionCTX.h>
#include <g3dTypes.h>

//
// SECTION: Class definition for odpCOrientCTX
//

class odpCOrientCTX : public odpCGenericPlotCTX
{
public:
	odpCOrientCTX();
	odpCOrientCTX(const odpCOrientCTX&);
	~odpCOrientCTX();

	// Operators
	bool operator==(const odpCOrientCTX&) const;
	bool operator!=(const odpCOrientCTX&) const;
	const odpCOrientCTX& operator=(const odpCOrientCTX&);

	QString BuildCmd(const odpCOrientCTX&) const;

	// Get methods
	const odpCQuaternionCTX& QuaternionCTX() const { return quatCTX; }
	odpCQuaternionCTX& QuaternionCTX() { return quatCTX; }

	// Set methods
	void SetQuaternionCTX(const odpCQuaternionCTX& value) { quatCTX = value; }

	bool EqualAttributes(const odpCOrientCTX&) const;

protected:
	odpCQuaternionCTX quatCTX;

};

#endif /* odpCOrientCTX_h */