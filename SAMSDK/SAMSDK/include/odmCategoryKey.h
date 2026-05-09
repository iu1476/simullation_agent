#ifndef odmCategoryKey_h
#define odmCategoryKey_h

// Begin Local includes
#include <kseCGeometryShellSection.h>
#include <utlBtreeString2Int.h>

//
// SECTION: Forward declarations
//
enum odmCategoryType
{
	odm_CATEGORY_SHELL = 0,
	odm_CATEGORY_SHELL_COMPOSITE = 1,
	odm_CATEGORY_SOLID_COMPOSITE = 2,
	odm_CATEGORY_MEMBRANE = 3,
	odm_CATEGORY_BEAM = 4,
	odm_CATEGORY_SURFACE = 5,
	odm_CATEGORY_NON_STRUCT = 6,
	odm_CATEGORY_UNKNOWN = 999
};

typedef kseCGeometryShellSection::IntegrationRuleEnm odmIntegrationRuleEnm;

class kseCSection;
class bmeElementClass;
class aioostream;

//
// SECTION: Class definition
//

class odmLayer
{
	friend aioostream& operator<<(aioostream&, const odmLayer&);

public:
	odmLayer() :
		m_startId(-1),
		m_numPoints(0),
		m_thickness(0.),
		m_plyId(-1)
	{}

	odmLayer& operator =(const odmLayer& copy)
	{
		m_startId = copy.m_startId;
		m_numPoints = copy.m_numPoints;
		m_thickness = copy.m_thickness;
		m_plyId = copy.m_plyId;
		return *this;
	}

	int compare(const odmLayer& rhs) const
	{
		int result = m_startId - rhs.m_startId;

		if (result)
			return result;

		result = m_numPoints - rhs.m_numPoints;
		if (result)
			return result;

		if (m_thickness > rhs.m_thickness)
			return 1;

		if (rhs.m_thickness > m_thickness)
			return -1;

		return m_plyId - rhs.m_plyId;
	}


	int m_startId; // 0
	int m_numPoints; // 4, 1
	double m_thickness; // 8, 1
	int m_plyId; // 16, 4

private:
	odmLayer(const odmLayer& copy);
};

class odmCategoryKey
{
	friend class odmCategory;
	friend aioostream& operator<<(aioostream&, const odmCategoryKey&);

public:

	/// Default Constructor
	odmCategoryKey(odmCategoryType type = odm_CATEGORY_UNKNOWN) :
		m_type(type), m_sectionDesc(), m_categoryLabel(), m_intRule(kseCGeometryShellSection::SIMPSON),
		m_numLayers(0), m_layers(0), m_sectPtLabels()
	{}

	/// Constructors for composites
	odmCategoryKey(const QString& sectName,
		const kseCSection& section,
		const bmeElementClass& cObj,
		utlBtreeString2Int& plyName2Id,
		int& plyId);

	/// Copy constructor
	odmCategoryKey(const odmCategoryKey& copy);

	/// Destructor
	~odmCategoryKey();

	/// Returns type
	odmCategoryType type() const { return m_type; }

	/// Returns the integrationRule 
	odmIntegrationRuleEnm integrationRule() const { return m_intRule; }

	/// Returns section name
	const QString& section() const { return m_sectionDesc; }

	/// Returns category label
	const QString& categoryLabel() const { return m_categoryLabel; }

	/// Returns number of layers
	int numLayers() const { return m_numLayers; }

	/// Returns the layer info
	const odmLayer* layers() const { return m_layers; }

	const cowListString& sectionPtLabels() const { return m_sectPtLabels; }

	/// Compare 2 keys 
	int compare(const odmCategoryKey& rhs) const;

	/// is equal operator
	bool operator==(const odmCategoryKey& rhs) const
	{
		return (compare(rhs) == 0);
	}
	/// not equal operator
	bool operator!=(const odmCategoryKey& rhs) const
	{
		return (compare(rhs) != 0);
	}
	/// Assignment operator
	odmCategoryKey& operator=(const odmCategoryKey& copy);



private:
	odmCategoryType m_type; // 0 type describing this category
	QString m_sectionDesc; // 8, 1; 16, 2section description - empty for a homogenous Shell - section type -rectangular.. for beams
	QString m_categoryLabel; // 24, 3; 32, 4
	odmIntegrationRuleEnm m_intRule; // 40, 10 SIMPSON or GAUSS
	int m_numLayers; // 44, 11number of layers
	odmLayer* m_layers; //  48, 6 number of section points per Layer
	cowListString m_sectPtLabels; // 56
};


template <class Key>
int BtreeCompare(const Key& key1, const Key& key2);


inline int BtreeCompare(const odmCategoryKey& key1, const odmCategoryKey& key2)
{
	return key2.compare(key1);
}

#endif // #ifndef odmCategoryKey_h