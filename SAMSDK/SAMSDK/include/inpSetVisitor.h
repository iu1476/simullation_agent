/*   -*- mode: c++ -*-   */
#ifndef inpSetVisitor_h
#define inpSetVisitor_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: inpsSetVisitor.h
//
// Description:  Generate set from keyword (if possible)
//

// Includes

// Forward declarations

class inpDataArray;

// Begin local includes

#include <inpMSet.h>
#include <inpMSetMap.h>
#include <inpVisitor.h>
#include <cowListInt.h>

// Class definition

class inpSetVisitor : public inpVisitor
{
public:

	inpSetVisitor();
	inpSetVisitor(const inpMSetMap& previouslyDefinedSets, const QString& instanceName);
	virtual ~inpSetVisitor();

	virtual QString KeywordName() const = 0;
	const inpMSetMap& ConstGetSetMap() const { return setMap; }

	virtual void DefaultAction(inpKeyword&);

	void SetValidInstanceNames(const cowListString& names) {
		validInstanceNames = names;
	}
	void SetImportedInstanceNames(const cowListString& names) {
		_importedInstanceNames = names;
	}
	void SetImportedSets(const inpMSetMap& sets) {
		_importedSets = sets;
	}

protected:

	// Methods

	void AddPartSet(const QString& setName, const inpMBaseSet&,
		bool overwrite = false);
	void AddAssySet(const QString& setName, const inpMBaseSet&,
		bool overwrite = false);
	void AddPartSet(const QString& setName, const inpMBaseSet&,
		inpMSetMap& targetSetMap, bool overwrite = false);
	void AddAssySet(const QString& setName, const inpMBaseSet&,
		inpMSetMap& targetSetMap, bool overwrite = false);

	inpMBaseSetCOW GenerateAssemblySet(const inpKeyword&,
		bool pickedSet = false,
		bool unsortedSet = false);
	inpMBaseSetCOW GenerateAssemblySetAccumulate(const QString& setName,
		const inpKeyword&,
		bool pickedSet = false,
		bool unsortedSet = false);
	inpMBaseSetCOW GenerateSet(const inpDataArray&,
		bool pickedSet = false,
		bool unsortedSet = false);
	inpMBaseSetCOW GenerateSetAccumulate(const QString& setName,
		const inpDataArray&,
		bool pickedSet = false,
		bool unsortedSet = false);

	inpMBaseSetCOW ReadAssemblyIdsAndSetNames(
		const inpMSetMap&,
		const inpKeyword&,
		bool pickedSet = false);
	inpMBaseSetCOW ReadUnsortedAssemblyIdsAndSetNames(
		const inpMSetMap&,
		const inpKeyword&,
		bool pickedSet = false);
	inpMBaseSetCOW ReadAssemblyIdsAndSetNamesAccumulate(
		const QString& setName,
		const inpMSetMap&,
		const inpKeyword&,
		bool pickedSet = false,
		bool unsortedSet = false);
	inpMBaseSetCOW ReadIdsAndSetNames(const inpKeyword&,
		bool pickedSet = false,
		bool isRestartJob = false);
	inpMBaseSetCOW ReadUnsortedIdsAndSetNames(const inpKeyword&,
		bool pickedSet = false,
		bool isRestartJob = false);
	inpMBaseSetCOW ReadIdsAndSetNamesAccumulate(const QString& setName,
		const inpKeyword&,
		bool pickedSet = false,
		bool unsortedSet = false,
		bool isRestartJob = false);
	void ProcessInstanceParameter(inpKeyword&);

	virtual bool IsValidInstanceName(const QString& name) const;

	// Members

	inpMSetMap setMap;
	inpMSetMap _importedSets;

	cowListString validInstanceNames;
	cowListString _importedInstanceNames;
};

#endif /* inpSetVisitor_h */