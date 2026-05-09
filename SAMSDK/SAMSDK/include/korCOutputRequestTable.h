// korCOutputRequestTable.h: interface for the korCOutputRequestTable class.
//
//////////////////////////////////////////////////////////////////////

#ifndef korCOutputRequestTable_h
#define korCOutputRequestTable_h

/* Begin local includes */
#include <omiBtree.h>
#include <korCOutputRequestSpec.h>
/* End local includes */

typedef korCOutputRequestSpec* korCOutputRequestSpecPtr;

// Note: Original implementation used cow_Map. Changed to omi_Btree
// because reference counting used by cow_Map causes problem with
// thread-based parallel in /Explicit
OMIBTREE_DECL(int, korCOutputRequestSpecPtr, OutputVariableIntMap);
OMIBTREE_DECL(QString, korCOutputRequestSpecPtr, OutputVariableStrMap);

struct VariableData;

class korCOutputRequestTable
{
public:
  virtual ~korCOutputRequestTable();

  // Checks the variable map

  virtual const korCOutputRequestSpec& LookupOutputVariable(const int &preID); 

  // Checks the component map.  If the component isn't found, it
  // builds a component variable spec from the parent variable's spec.

  virtual const korCOutputRequestSpec& LookupOutputComponent(const int &preID,
							      const int &parentID);

  // Searches over all variables

  virtual const korCOutputRequestSpec& LookupOutputVariable(const QString &label); 

  // Searches over all components.  Caution: some components may have the same
  // label (eg. ACYIELD).  If a non-zero parent id is also supplied, that helps narrow 
  // the field of candidates.  If we can't find a match, we call LookupComponentFromVariable.  

  virtual const korCOutputRequestSpec& LookupOutputComponent(const QString &label,
							      const int &parentid); 
  
  // This is most often used to add components for "dynamic" variables to the variable
  // tables, eg. NT, UVARM, SDV, etc.

  virtual void AddComponentToTable(const korCOutputRequestSpec &var);

  // For now, these are available so that one can instantiate an iterator 

  virtual const OutputVariableIntMap& GetTable(){return m_variableIdMap;}
  virtual const OutputVariableIntMap& GetComponentTable(){return m_componentIdMap;}

protected:
  korCOutputRequestTable();

  OutputVariableIntMap m_variableIdMap;
  OutputVariableIntMap m_componentIdMap;

  OutputVariableStrMap m_variableLabelMap;

  virtual void LoadTable(VariableData*,int nsize) = 0;

 private:

  // This method goes through all of the components for all of the variables
  // and looks for a label match.  If found, we build an id for the component
  // and then call LookupOutputComponent.  Note! we don't immediately assume
  // that the component doesn't exist in the component map.  This is critical
  // for supporting labels with spaces (eg. AC BUCK).  By supplying a parent
  // variable's id, the searching process is greatly diminished.

  const korCOutputRequestSpec& 
    LookupComponentFromVariable(const QString &label,
				const int &parentId);

  // Add a component to the component map given the parent variable's spec as 
  // a starting point.  Note! the component id better not aleady exist in the
  // component map (this method doesn't check for that). The best way to ensure
  // this is to only call this method from LookupOutputComponent(int&,int&)

  const korCOutputRequestSpec& 
	  AddComponentFromParent(const korCOutputRequestSpec &parent, 
			   int kcomponent, 
			   int iMask); 

};

#endif // !defined(korCOutputRequestTable_h)
