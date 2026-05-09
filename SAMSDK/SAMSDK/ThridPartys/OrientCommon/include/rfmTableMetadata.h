#ifndef rfmTableMetadata_h
#define rfmTableMetadata_h

/* Begin local includes  */
#include <QString>

#include <rfmType.h>
#include <rfmFieldHandle.h>

#include <rfmMapName2FieldMetadata.h>
/* end local includes  */
class rfmIOBuffer;

template <class A>
class omiBlockedArray;

class rfmTableMetadata
{
	friend class omiBlockedArray<rfmTableMetadata>;
public:
	rfmTableMetadata(const QString& name, int);
	rfmTableMetadata(rfmIOBuffer& mdStream, rfmMapName2FieldMetadata sourceFields, int versionNumber = 0);
	rfmTableMetadata(rfmIOBuffer& mdStream, int versionNumber = 0);

	rfmTableMetadata(const rfmTableMetadata& src);

	rfmTableMetadata(const rfmTableMetadata& src, int);

	~rfmTableMetadata();

	rfmTableMetadata& operator= (const rfmTableMetadata& src);

	int CopyAllowed(const rfmTableMetadata& src) const;
	void Dump(rfmIOBuffer& mdStream) const;

	inline const QString& Name(void) const { return m_Name; };

	int DefineIntField(const QString& name);
	int DefineHandleField(const QString& name);
	int DefineFloatField(const QString& name);
	int DefineDoubleField(const QString& name);
	int DefineStringField(const QString& name);

	inline rfmType Type(const QString& name) const { return m_Fields.ConstGet(name).Type(); };
	inline int Index(const QString& name) const { return m_Fields.ConstGet(name).Index(); };

	void Verify(const rfmFieldHandle& fieldHandle, rfmType type) const;

	inline const rfmMapName2FieldMetadata& GetFieldMap(void) const { return m_Fields; };
	const rfmFieldMetadata& GetFieldMD(const rfmFieldHandle& fieldHandle) const;
	int GetVersionNumber(void) const { return m_VersionNumber; };

private:
	void InsertField(const rfmFieldMetadata& fm);
	void CheckField(const rfmFieldMetadata& fieldMD) const;
	rfmTableMetadata();

	// data
	QString m_Name; // 
	int m_IndexCap; // 16, 4
	rfmMapName2FieldMetadata m_Fields; // 24, 
	const rfmFieldMetadata** m_FieldsByIndex; // 80, 10
	int m_VersionNumber; // 88, 22 
};

#endif