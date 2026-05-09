#ifndef odmFreeBodyKey_h
#define odmFreeBodyKey_h

//
// SECTION: System includes
//

//
// Begin Local includes
//
#include <odmKey.h>
#include <odmVariable.h>

//
// SECTION: Forward declarations
//
class odmFreeBodyKey;

//
// SECTION: Class definition
//


///////////////////////////////////////////////////////////////////////////////
class odmFreeBodyKeyRef : public odmKeyRef
{
public:
	odmFreeBodyKeyRef() {}

	/// Destructor
	virtual ~odmFreeBodyKeyRef();

	odmFreeBodyKeyRef(odmFreeBodyKey* rgn)
		: odmKeyRef(reinterpret_cast<odmKey*>(rgn)) {}

	odmFreeBodyKeyRef(const odmFreeBodyKeyRef& ref)
		: odmKeyRef(ref) {}

	const odmFreeBodyKey* ConstFreeBody() const
	{
		return reinterpret_cast<const odmFreeBodyKey*>(ConstKey());
	}

	odmFreeBodyKey* MutableFreeBody()
	{
		return reinterpret_cast<odmFreeBodyKey*>(MutableKey());
	}
};


class odmFreeBodyKey : public odmKey
{

public:
	/// Constructors
	odmFreeBodyKey();
	odmFreeBodyKey(const QString& fbdName,
		const odmVariableRef& defVar,
		float xscale, float yscale, float zscale);

	/// Destructor
	virtual ~odmFreeBodyKey();

	const QString& getName() const { return m_fbdName; }

	///Returns a description of the key as a QString
	virtual QString DescribeKey(int level, int shift) const;

public: // Not exported
	/// Copy constructor
	odmFreeBodyKey(const odmFreeBodyKey& copy);

	/// Assignment operator
	odmFreeBodyKey& operator=(const odmFreeBodyKey& rhs);

	bool operator==(const odmFreeBodyKey&) const;
	bool operator!=(const odmFreeBodyKey&) const;
	int operator-(const odmFreeBodyKey& rhs) const;
	int Compare(const odmKey& rhs) const;

protected:
	QString m_fbdName;
	odmVariableRef m_defVar;
	float m_xScale;
	float m_yScale;
	float m_zScale;
};

#endif // #ifndef odmFreeBodyKey_h