/*   -*- mode: c++ -*-   */
#ifndef inpScopedNameSetVisitor_h
#define inpScopedNameSetVisitor_h

///////////////////////////////////////////////////////////////////////////////
//
// Class: inpScopedNameSetVisitor
//
// Description:  Remove assembly name from sets' fully-scoped names
//

// Includes

// Forward declarations
class inpModelParameters;

// Begin local includes

#include <inpSetFixupVisitor.h>

// Class definition

class inpScopedNameSetVisitor : public inpSetFixupVisitor
{
public:

	inpScopedNameSetVisitor(const inpMSetMap& nsets,
		const inpMSetMap& elsets,
		const inpMIdMap& nodeMap,
		const inpMIdMap& elemMap,
		const QString& theAssemblyName,
		const inpModelParameters&);
	virtual ~inpScopedNameSetVisitor();

protected:

	virtual void VisitElset(inpKeyword&);
	virtual void VisitNset(inpKeyword&);

	virtual QString FixupIdOrSet(const inpKeyword&,
		const QString& data,
		const inpMSetMap&,
		const inpMIdMap&,
		const QString& assemblyName,
		const QString& instanceName,
		const QString& partName,
		inpSetType);
	// Members

	QString assemblyName;
};

#endif /* inpVisitor_h */