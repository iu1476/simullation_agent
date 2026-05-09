#ifndef odmCategory_h
#define odmCategory_h

//
// SECTION: System includes
//

//
// Begin Local includes
//
#include <odmCategoryKey.h>
#include <odmCategoryRef.h>
#include <utlBtreeInt2String.h>
#include <utlBtreeInt2Ptr.h>
#include <utlBtreeInt2BitVect.h>
#include <cowListString.h>

//
// SECTION: Forward declarations
//
class odmCategoryRef;
class omuPrimTuple;
class bmeMesh;
class bmeFEMElemList;
class rgnCRegion;

//
// SECTION: Class definition
//

class odmCategory
{
	friend class odmCategoryRef;

public:
	/// Constructors
	odmCategory(int id, const odmCategoryKey& key) 
		:	m_id(id), 
			m_key(key), 
			m_loc2SectPtMap(),
			m_region(), 
			m_curElemList(0), 
			m_curMeshIdx(-1),
			m_refCount(0),
			m_meshId2ClassIdsMap(0)
	{

	}

	odmCategory() 
		:	m_id(0), 
			m_key(),
			m_loc2SectPtMap(),
			m_region(), 
			m_curElemList(0), 
			m_curMeshIdx(-1),
			m_refCount(0),
			m_meshId2ClassIdsMap(0)
	{

	}

	/// category id
	int Id() const { return m_id; }

	/// Returns number of pts
	int numSectionPoints() const { return m_loc2SectPtMap.Size(); }

	/// Returns number of pts
	const utlBtreeInt2String& locationSectPtMap() const { return m_loc2SectPtMap; }

	/// Returns key
	const odmCategoryKey& key() const { return m_key; }

	/// Get the CategoryLabel
	const QString& label() const { return m_key.categoryLabel(); }

	/// add region associated with the category
	void addRegion(
		const bmeFEMElemList& sectRgn,
		int meshIdx,
		int*& c2c_loc_ptr
	);

	const bmeFEMElemList* getRegion(int meshId) const;
	const utlBtreeInt2Ptr& getRegion() const { return m_region; }

	/// Fill the labels of all section points - ordered by sectionpoints
	void buildSectionLbls(int*&);
	void sectionPointLabels(cowListString& labels) const;

	void fillClass2CatJagArray(utlBtreeInt2Ptr&);
	void fillPly2LocJagArray(int*& locArray, int*& jagArray);

	/// Does the category allow for simultaneous Top & Bottom access
	bool allowTopAndBottom() const;

	/// Print Category
	void print(QString&) const;

	/// Increment reference counter
	int increment() const
	{
		m_refCount++; return m_refCount;
	}

	/// Decrement reference counter
	int decrement() const
	{
		m_refCount--; return m_refCount;
	}

	/// get reference counter
	int refCount() const
	{
		return m_refCount;
	}

private:
	/// Assignment operator
	odmCategory& operator=(const odmCategory& rhs);
	/// Copy constructor
	odmCategory(const odmCategory& copy);

	/// Equality operator
	bool operator==(const odmCategory&) const;
	/// Inequality operator
	bool operator!=(const odmCategory&) const;

	/// Destructor
	~odmCategory();

	void setPlyLocations(int*& arrayIds);

	int m_id; // 0, 0
	odmCategoryKey m_key; // 8
	utlBtreeInt2String m_loc2SectPtMap; // 96

	utlBtreeInt2Ptr m_region; // 128
	bmeFEMElemList* m_curElemList; // 152, 19
	int m_curMeshIdx; // 160, 40
	mutable int m_refCount; // 164, 41

	utlBtreeInt2BitVect* m_meshId2ClassIdsMap; // 168, 21 temp storage
};


#endif // #ifndef odmCategory_h