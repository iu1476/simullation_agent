
#ifndef asoKAssemblyColor_h
#define asoKAssemblyColor_h

// Begin local includes
#include <cowListString.h>
#include <omuAtom.h>
#include <smgAttributeColor.h>

//
// Class definition
//

class asoKAssemblyColor : public smgAttributeColor
{

public:

	// Constructor, Destructor
	asoKAssemblyColor();
	virtual ~asoKAssemblyColor();

	const omuAtom& Type() const;
	void GetNames(void *scene, cowListString&);
	void ProcessName(void *vscene, int colorId, const QString &name);

protected:


private:
	//Type information
	omuAtom typeAtom;

};

#endif  // #ifdef asoK_AssemblyColor_h


