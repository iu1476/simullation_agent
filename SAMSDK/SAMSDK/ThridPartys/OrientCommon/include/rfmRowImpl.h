#ifndef rfmRowImpl_h
#define rfmRowImpl_h

#include <QString>
#include <rfmMapName2FieldMetadata.h>
#include <rfmHandle.h>

class rfmFieldHandle;
class rfmTableRepr;

class rfmRowImpl
{
public:
	/*
	 * @brief Constructor
	 * @param repr table handle
	 * @param row_index row index in table
	 * @param buffer_size buffer size contains both fields and data masks
	 * @param num_bits num m_MaskArray used for data mask
	 */
	rfmRowImpl(rfmTableRepr& repr, int row_index, int buffer_size, int num_bits);
	virtual ~rfmRowImpl();

public:
	char* Buffer() const { return m_Buffer; }
	int BufferSize() const { return m_BufferSize; }

	void Pack();
	void Unpack();

	int GetPresenceBit(int bit) const;
	void SetPresenceBit(int bit);
	void ClearPresenceBit(int bit);

public:
	int IsDirty() const { return dirty; }
	void Clean() { dirty = 0; }
	void Dirty() { dirty = 1; }

public:
	int FieldIsPresent(const rfmFieldHandle& fieldHandle) const;
	int DataIsPresent(const rfmFieldHandle& fieldHandle) const;

	int ReadFieldInt(const rfmFieldHandle& fieldHandle);
	float ReadFieldFloat(const rfmFieldHandle& fieldHandle);
	double ReadFieldDouble(const rfmFieldHandle& fieldHandle);
	rfmHandle ReadFieldHandle(const rfmFieldHandle& fieldHandle);
	QString ReadFieldString(const rfmFieldHandle& fieldHandle);

	void WriteFieldInt(const rfmFieldHandle& fieldHandle, int data);
	void WriteFieldFloat(const rfmFieldHandle& fieldHandle, float data);
	void WriteFieldDouble(const rfmFieldHandle& fieldHandle, double data);
	void WriteFieldHandle(const rfmFieldHandle& fieldHandle, rfmHandle data);
	void WriteFieldString(const rfmFieldHandle& fieldHandle, const QString& data);

	void NeuterFieldString(const rfmFieldHandle& fieldHandle, const QString& newString);

	void Erase(const rfmFieldHandle& fieldHandle);
	void Erase();

	int Location() const;

	void CopyField(const rfmRowImpl* source, const rfmFieldHandle& fieldHandle);

	const rfmMapName2FieldMetadata& FieldMetadataMap() const;

public:
	int PrepReadField(const rfmFieldHandle& fieldHandle, rfmType type);
	int PrepWriteField(const rfmFieldHandle& fieldHandle, rfmType type);

private:
	rfmTableRepr& m_TableRepr;	// 0
	int* m_MaskArray; // 8, 1
	int m_NumBits; // 16, 4
	char* m_Buffer; // 24, 3
	int m_BufferSize; // 32, 8
	int m_RowIndex;	// 36, 9
	int dirty;	// 40, 10
};


#endif