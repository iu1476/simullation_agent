#ifndef clsAttributeMetadata_h
#define clsAttributeMetadata_h

// Begin local includes

#include <typTypeTag.h>

#include <QString>
#include <clsAttributeType.h>
#include <clsFieldHandle.h>
#include <clsCollectionType.h>

// End local includes

class clsAttributeMetadata
{
public:
    clsAttributeMetadata(const clsFieldHandle& fieldHandle,
        clsAttributeType type,
        typTypeTag cid = typNONE,
        clsCollectionType colType = cls_ColNotACollectionT)
        : m_FieldHandle(fieldHandle),
        m_Type(type),
        m_ClassID(cid),
        m_ColType(colType)
    { }

    // Accessors
    inline const QString& Name(void) const { return m_FieldHandle.Name(); };
    inline clsAttributeType Type(void) const { return m_Type; };
    inline typTypeTag ClassID(void) const { return m_ClassID; };
    inline int FieldID(void) const { return m_FieldHandle.ID(); };
    inline clsCollectionType CollectionType() const { return m_ColType; };

private:
    // Data members
    clsFieldHandle m_FieldHandle;
    clsAttributeType m_Type; // 24, 6
    typTypeTag m_ClassID; // 28, 7
    clsCollectionType m_ColType; // 32, 8
};

#endif