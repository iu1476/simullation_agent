/* -*- mode: c++ -*- */
#ifndef mmgKStringMethodImpl_h
#define mmgKStringMethodImpl_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <modCStringMethodImpl.h>

//
// Forward Declarations
//
class modCStrategy;

//
// Class definition
//

class mmgKStringMethodImpl : public modCStringMethodImpl
{
public:
	// Constructors, Destructor
	mmgKStringMethodImpl(
		const QString& defaultValue,
		const QString& widgetAlias,
		int _low,
		int _high,
		bool _lowInclusive,
		bool _highInclusive,
		modCStrategy* strategy,
		const QString& methodName,
		int numPts = 1,
		bool emptyMb2ok = false,
		int numCol = 20,
		double fill = 0.0,
		int maxSz = -1
	);

	mmgKStringMethodImpl(
		const QString& defaultValue,
		const QString& widgetAlias,
		double _low,
		double _high,
		bool _lowInclusive,
		bool _highInclusive,
		modCStrategy* strategy,
		const QString& methodName,
		int numPts = 1,
		bool emptyMb2ok = false,
		int numCol = 20,
		double fill = 0.0,
		int maxSz = -1
	);

	mmgKStringMethodImpl(
		const QString& defaultValue,
		const QString& widgetAlias,
		modCStrategy* strategy,
		const QString& methodName,
		int numCol = 20,
		double fill = 0.0,
		int maxSz = -1
	);

	virtual void Execute();
	virtual void Cancel();
	virtual void Suspend();
	virtual void Resume();

	// CommitData is used to force the method impl to commit the data
	// an ExternalValueChanged will be triggered by this
	virtual void CommitData();
	//
	// External interface to the method implementation.
	//
	virtual void ExternalDone(const  modCStepStateInfo*);
	virtual void ExternalValueChanged(const  modCStepStateInfo*);
	virtual void ExternalDirectManipulation(
		const  mdmCMouseInfo*
	);

	virtual void ResetData(const QString&);

protected:
	modCStrategy* strategy; // 168, 21
	QString methodName; // 176, 22; 184, 23
	int numPoints; // 192, 48 used to hold number of point for keyinPoint
	int maxSize; // 196, 49
	double fillVal; // 200, 25
};


#endif  // #ifdef mmgKStringMethodImpl_h