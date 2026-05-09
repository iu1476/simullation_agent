/*   -*- mode: c++ -*-   */
#ifndef inpFakePartSetVisitor_h
#define inpFakePartSetVisitor_h

///////////////////////////////////////////////////////////////////////////////
//
// Class: inpFakePartSetVisitor
//
// Description: 
//

// Includes

// Forward declarations
class inpModelParameters;

// Begin local includes

#include <inpSetFixupVisitor.h>

// Class definition

class inpFakePartSetVisitor : public inpSetFixupVisitor
{
public:

	inpFakePartSetVisitor(const inpMIdMap& nodeMap, const inpMIdMap& elemMap,
		bool partNamesHaveBeenInstanced,
		const inpModelParameters&);
	inpFakePartSetVisitor(const inpMIdMap& nodeMap, const inpMIdMap& elemMap,
		const inpMSetMap& elsets, const inpMSetMap& nsets,
		bool partNamesHaveBeenInstanced,
		const inpModelParameters&);
	virtual ~inpFakePartSetVisitor();

protected:

	// Don't fixup part or instance sets
	virtual QString FixupIdOrSet(const inpKeyword&,
		const QString& data,
		const inpMSetMap&,
		const inpMIdMap&,
		const QString& assemblyName,
		const QString& instanceName,
		const QString& partName,
		inpSetType = NONE);
	bool IsPartInstanceSet(const inpMSetMap& sets,
		const QString& setName) const;
	QString GetPartName(const inpMSetMap& sets,
		const QString& setName) const;
	QString PrependPartNameToData(const QString& partName,
		const QString& data) const;

private:
	bool partNamesHaveBeenInstanced;
};

#endif /* inpVisitor_h */
