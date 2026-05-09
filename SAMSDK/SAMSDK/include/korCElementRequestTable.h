/*   -*- mode: c++ -*-   */
#ifndef korCElementRequestTable_h
#define korCElementRequestTable_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: korCElementRequestTable.h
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

class korCElementRequestTable : public korCOutputRequestTable, public omiSingleton<korCElementRequestTable>
{
	friend class omiSingleton<korCElementRequestTable>;

public:
	~korCElementRequestTable();

	void AddFlexibleVarsToTable(const korCComponentKey& ckey,
		int istart,
		int iend,
		int iMask,
		int ilabelOffset = 0);

	virtual void LoadTable(VariableData*, int nsize);

private:
	korCElementRequestTable();

};

#endif /* korCElementRequestTable_h */