/* -*- mode: c++ -*- */
#ifndef gruText3D_h
#define gruText3D_h
//
// Includes
//

//
// begin local includes
//
#include <g3dTypes.h>
#include <g3dXForm.h>
#include <QString>

//
// Forward declarations
//
class fspFontServer;
class gdrRenderer;

//
// Class definition
//


// DNOTE: 3D text items are defined in local (modeling) coordinates. The
// follwing assumtions apply:
//
// Only the behavior of printable characters is predictable when 
// using this object. Newlines, tabs, etc. should be preprocessed
// prior to using this object.
//
// This object always begins the string at the origin of the local
// coordinate system. All positioning (and sizing) of the text must 
// be done through the standard 3D modeling transforms of 3D graphics.
//
// The direction state variable (see SetDirection) controlls the
// advance of the current modeling position of a character during 
// the processing of the string.
//

#define DEFAULT_gruFONT	"-*-helvetica-medium-r-normal-*-*-100-"

class gruText3D
{
public:

	///////////////////////
	// DNOTE: Static initialization. Must be called before first instance of 
	// gruText3D is created.
	static void Initialize();

	gruText3D();
	gruText3D(const QString&, const QString& f = DEFAULT_gruFONT);

	gruText3D(const gruText3D&);
	~gruText3D();

	gruText3D& operator=(const gruText3D&);
	bool operator==(const gruText3D&) const;
	bool operator!=(const gruText3D&) const;

	void SetFont(const QString& f);
	void SetString(const QString& s) { str = s; fWidth = fAscent = 0.f; }
	void Draw(gdrRenderer&, bool showFill = true, bool bUseModelScale = false);

	///////////////////
	// The following returns the corner of the extent rectangle of the
	// text in the local (modeling) coords. It will be in the XY plane.
	// Returns the reference height of the font in pixels (which may
	// be different than the height of the bounding box).
	void QueryExtent(g3dPoint& min, g3dPoint& max);
	const QString& QueryString() const { return str; }

	///////////////////
	// Positioning Utilities - WARNING: currently inefficient
	g3dXForm Position(const g3dPoint& wcpos, float wcsize);
	g3dXForm CenterAtOrigin(float size);

	///////////////////
	// Other Queries
	const QString& GetFont() const { return font; }

private:

	QString	str; // 0, 0; 8, 1
	QString font; // 16, 2; 24, 3
	uint fontID; // 32, 8
	fspFontServer& fspFS; // 40, 5
	float fWidth; // 48, 12
	float fHeight; // 52, 13
	float fAscent; // 56, 14
	float fDescent; // 60, 15
};

#endif // #ifdef gruText3D_h