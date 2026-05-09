/* -*- mode: c++ -*- */
#ifndef smgGliderBase_h
#define smgGliderBase_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// begin local includes

#include <sesCCompassOptions.h>

//
// Forward declarations
//

class gdrASelector;
class gdrRenderer;
class smgScene;
class sesCCompassOptions;

//
// Class definition
//



class smgGliderBase //: public sesCGliderOptions
{
public:
	smgGliderBase(const sesCCompassOptions& opts);

	// Draw methods
	void draw(gdrRenderer&, smgScene&) const;
	void highlight(gdrRenderer&, smgScene&, bool bForDyn = false) const;

	void ASelect(gdrASelector&, smgScene&);

	enum ActiveEnum
	{
		smg_None = 0,
		smg_Top,
		smg_Base,
		smg_XLabel,
		smg_YLabel,
		smg_ZLabel,
		smg_XBaseAxis,
		smg_YBaseAxis,
		smg_ZBaseAxis,
		smg_ZAxis,
		smg_XAxis,
		smg_YAxis,
		smg_XYArc,
		smg_YZArc,
		smg_ZXArc,
		smg_ZXPlane,
		smg_YZPlane,
		smg_XYPlane
	};

	ActiveEnum Found(int vpid = 0, sesCPlaneEnum* peMainAxis = 0);
	int  FoundVP();
	void ClearFound();

private:

	bool setBaseTransform(gdrRenderer&, const smgScene& scene) const;

	// Selection
	static int            m_nActiveVP;
	static ActiveEnum     m_eActiveID;
	static sesCPlaneEnum m_ePrivPlane;
	ActiveEnum ConvertToPlane(ActiveEnum eID) const;
	ActiveEnum ConvertFromPlane(ActiveEnum eID) const;
};

#endif  // #ifdef smgGliderBase_h