#ifndef rfmRow_h
#define rfmRow_h

// begin local includes
#include <QString>
#include <rfmHandle.h>
#include <rfmMapName2FieldMetadata.h>
// end local includes

class rfmFieldHandle;
class rfmRowRepr;

class rfmRow
{
public:
	rfmRow() : m_Repr(0) {};
	rfmRow(const rfmRow& src);
	~rfmRow();

	rfmRow& operator=(const rfmRow& src);

	void Nullify();

	int FieldIsPresent(const rfmFieldHandle& fieldHandle) const;
	int DataIsPresent(const rfmFieldHandle& fieldHandle) const;

	int ReadFieldInt(const rfmFieldHandle& fieldHandle) const;
	float ReadFieldFloat(const rfmFieldHandle& fieldHandle) const;
	double ReadFieldDouble(const rfmFieldHandle& fieldHandle) const;
	rfmHandle ReadFieldHandle(const rfmFieldHandle& fieldHandle) const;
	QString ReadFieldString(const rfmFieldHandle& fieldHandle) const;

	void WriteFieldInt(const rfmFieldHandle& fieldHandle, int data);
	void WriteFieldFloat(const rfmFieldHandle& fieldHandle, float data);
	void WriteFieldDouble(const rfmFieldHandle& fieldHandle, double data);
	void WriteFieldHandle(const rfmFieldHandle& fieldHandle, rfmHandle data);
	void WriteFieldString(const rfmFieldHandle& fieldHandle, const QString& data);

	void NeuterFieldString(const rfmFieldHandle& fieldHandle, const QString& newString);

	void Erase(const rfmFieldHandle& fieldHandle);
	void Erase();

	int Location() const;

	void CopyField(const rfmRow& source, const rfmFieldHandle& fieldHandle);

	const rfmMapName2FieldMetadata& FieldMetadataMap() const;

	// ******************************************************************

	inline int ReadField(const rfmFieldHandle& fieldHandle, int* flag) const { return ReadFieldInt(fieldHandle); };
	inline float ReadField(const rfmFieldHandle& fieldHandle, float* flag) const { return ReadFieldFloat(fieldHandle); };
	inline double ReadField(const rfmFieldHandle& fieldHandle, double* flag) const { return ReadFieldDouble(fieldHandle); };
	inline QString ReadField(const rfmFieldHandle& fieldHandle, QString* flag) const { return ReadFieldString(fieldHandle); };

	inline void WriteField(const rfmFieldHandle& fieldHandle, int data) { WriteFieldInt(fieldHandle, data); };
	inline void WriteField(const rfmFieldHandle& fieldHandle, float data) { WriteFieldFloat(fieldHandle, data); };
	inline void WriteField(const rfmFieldHandle& fieldHandle, double data) { WriteFieldDouble(fieldHandle, data); };
	inline void WriteField(const rfmFieldHandle& fieldHandle, QString data) { WriteFieldString(fieldHandle, data); };

	operator bool() const { return m_Repr != 0; };

private:
	friend class rfmTableRepr;
	rfmRow(rfmRowRepr* repr);

	rfmRowRepr* m_Repr;
};

#endif