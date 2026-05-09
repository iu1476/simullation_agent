/* -*- mode: c++ -*- */
#ifndef visKCutDict_h
#define visKCutDict_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//

#include <bmgCut.h>

#include <cowMap.h>
#include <cowListString.h>

//
// SECTION: Forward Declarations
//

// Dictionary type defs
typedef bmgCut* bmgCutP;
COWMAP_ITER_DECL(QString, bmgCutP, visKCutMap);

//
// SECTION: Class definition
//

class visKCutDict
{
public:

	// Add Cut
	bmgCut* Add(const QString& cutName,
		bmgCut* cut);

	// Get a cut by index
	bmgCut* Retrieve(const QString& cutName);
	const bmgCut* ConstRetrieve(const QString& cutName) const;

	// Get a cut name
	QString GetName(const bmgCut* cut) const;
	//
	// Update the cut
	bool Update(const QString& cutName,
		bmgCut* cut);

	// Delete a cut
	bool Delete(const QString& cutName);

	// Rename a cut
	void Rename(const QString& oldCutName, const QString& newCutName);

	// Check for membership of cut
	bool IsMember(const QString& cutName) const { return map.IsMember(cutName); }

	bool Contains(const cowListString&) const;

	// Return characteristics of dictionary
	uint Size() const;
	cowListString Keys();

	visKCutDict();
	~visKCutDict();

private:
	visKCutMap map;

};

#endif // #ifdef visKCutDict_h