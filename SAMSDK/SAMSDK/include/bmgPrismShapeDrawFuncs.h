/* -*- mode: c++ -*- */
#ifndef bmgPrismShapeDrawFuncs_h
#define bmgPrismShapeDrawFuncs_h

//
// Begin local includes
//

//
// SECTION: Forward declarations
//
class bmgShape;


//
// SECTION: Class definition
//

class bmgPrismShapeDrawFuncs
{

public:
	bmgPrismShapeDrawFuncs();
	~bmgPrismShapeDrawFuncs();

	void SetShapeData(bmgShape& shape);
};


#endif // #ifndef bmgPrismShapeDrawFuncs_h