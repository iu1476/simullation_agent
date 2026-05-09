/*   -*- mode: c++ -*-   */
#ifndef korCNodalRequestTable_h
#define korCNodalRequestTable_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: korCNodalRequestTable.h
// 
// Description:  Class used to hold the valid odb output requests.  There 
//               should only be one instance of this class, so the singleton
//               pattern was used to make sure of it.
//

// Includes

// Begin local includes
#include <korCOutputRequestTable.h>
#include <omiSingleton.h>
// Forward declarations


// Class definition

class korCNodalRequestTable : public korCOutputRequestTable, public omiSingleton<korCNodalRequestTable>
{
	friend class omiSingleton<korCNodalRequestTable>;

public:

	~korCNodalRequestTable();

	virtual void AddFlexibleVarsToTable(const korCComponentKey& ckey,
		int istart,
		int iend,
		int iMask,
		int ilabelOffset = 0);

	virtual void LoadTable(VariableData*, int nsize);

private:

	korCNodalRequestTable();
};

#endif /* korCNodalRequestTable_h */