#ifndef rfmFieldMetadata_h
#define rfmFieldMetadata_h

// begin local includes
#include <QString>
#include <rfmType.h>
// end local includes
class rfmIO;
class rfmIOBuffer;

class rfmFieldMetadata
{
	friend class rfmTableMetadata;

public:
	rfmFieldMetadata(const rfmFieldMetadata& fieldDef);
	rfmFieldMetadata();

	~rfmFieldMetadata();

	virtual void Dump(rfmIOBuffer& dataStream) const;

	inline const QString& Name(void) const { return m_Name; };
	inline rfmType Type(void) const { return m_Type; };
	inline int Index(void) const { return m_Index; };
	inline int Present(void) const { return m_Present; };

	inline int operator==(const rfmFieldMetadata& rhs) const { return m_Type == rhs.m_Type && m_Name == rhs.m_Name; };
	inline int operator!=(const rfmFieldMetadata& rhs) const { return !operator==(rhs); };

private:
	rfmFieldMetadata(const QString& name, rfmType type, int index = -1);
	rfmFieldMetadata(rfmIOBuffer& dataStream);

	inline void SetIndex(int index) { m_Index = index; };
	inline void NotPresent(void) { m_Present = 0; };

	// data
	QString m_Name; // 8, 1; 16, 2
	rfmType m_Type; // 24, 6
	int m_Index; // 28, 7
	int m_Present; // 32, 8
};

#endif