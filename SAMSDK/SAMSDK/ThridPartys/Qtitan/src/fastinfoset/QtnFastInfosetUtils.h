/****************************************************************************
**
** Qtitan Library by Developer Machines (FastInfoset component for Qt.C++)
** 
** Copyright (c) 2009-2022 Developer Machines (http://www.devmachines.com)
**           ALL RIGHTS RESERVED
** 
**  The entire contents of this file is protected by copyright law and
**  international treaties. Unauthorized reproduction, reverse-engineering
**  and distribution of all or any portion of the code contained in this
**  file is strictly prohibited and may result in severe civil and 
**  criminal penalties and will be prosecuted to the maximum extent 
**  possible under the law.
**
**  RESTRICTIONS
**
**  THE SOURCE CODE CONTAINED WITHIN THIS FILE AND ALL RELATED
**  FILES OR ANY PORTION OF ITS CONTENTS SHALL AT NO TIME BE
**  COPIED, TRANSFERRED, SOLD, DISTRIBUTED, OR OTHERWISE MADE
**  AVAILABLE TO OTHER INDIVIDUALS WITHOUT WRITTEN CONSENT
**  AND PERMISSION FROM DEVELOPER MACHINES
**
**  CONSULT THE END USER LICENSE AGREEMENT FOR INFORMATION ON
**  ADDITIONAL RESTRICTIONS.
**
****************************************************************************/

#ifndef QTN_FASTINFOSET_UTILS_H
#define QTN_FASTINFOSET_UTILS_H

#include <QVector>
#include <QHash>
#include "QtnFastInfosetConsts.h"

QTITAN_BEGIN_NAMESPACE

class FastInfosetAlgorithmBuffer
{
public:
    enum Kind
    {
        Boolean = 0,
        Long = 1,
        Short = 2,
        Int = 3,
        Byte = 4,
        Float = 5,
        Double = 6
    };

    FastInfosetAlgorithmBuffer(Kind k = Byte);
    FastInfosetAlgorithmBuffer(const FastInfosetAlgorithmBuffer& buffer);
    FastInfosetAlgorithmBuffer& operator=(const FastInfosetAlgorithmBuffer& buffer);

    virtual ~FastInfosetAlgorithmBuffer();
    quint8* bufferPtr() const;
    int bufferSize() const;
    bool boolChunk(int index) const;
    void setBoolChunk(int index, bool value);
    void addBoolChunk(bool value);
    qlonglong longChunk(int index) const;
    void setLongChunk(int index, qlonglong value);
    void addLongChunk(qlonglong value);
    qint16 shortChunk(int index) const;
    void setShortChunk(int index, qint16 value);
    void addShortChunk(qint16 value);
    qint32 intChunk(int index) const;
    void setIntChunk(int index, qint32 value);
    void addIntChunk(qint32 value);
    quint8 byteChunk(int index) const;
    void setByteChunk(int index, quint8 value);
    void addByteChunk(quint8 value);
    float floatChunk(int index) const;
    void setFloatChunk(int index, float value);
    void addFloatChunk(float value);
    double& doubleChunk(int index) const;
    void setDoubleChunk(int index, double value);
    void addDoubleChunk(double value);
    int length() const;
    void setLength(int newLen);
    void clear();
private:
    void addChunk(quint8* ptr);
    Kind m_k;
    int m_capacity;
    void* m_chunks;
    int m_chunkSize;
    int m_length;
};

class FastInfosetQName
{
public:
    FastInfosetQName();
    FastInfosetQName(const QString& p, const QString& n, const QString& lname, int ei);
    FastInfosetQName(const QString& p, const QString& n, const QString& lname, 
        int pIndex, int nIndex, int lnameIndex);
    const QString& prefix() const;
    const QString& namespaceURI() const;
    const QString& localName() const;
    const QString& name() const;        
    void createAttributeValues(int size);
    int encodeIndex() const;
    int decodePrefixIndex() const;
    int decodeNamespaceNameIndex() const;
    int decodeLocalNameIndex() const;
    int attributeId() const;
    int attributeHash() const;
private:
    QString m_namespaceUri;
    QString m_name;
    QString m_prefix;
    QString m_localName;

    int m_encodeIndex;
    int m_decodePrefixIndex;
    int m_decodeNamespaceNameIndex;
    int m_decodeLocalNameIndex;
    int m_attributeId;
    int m_attributeHash;
};

class XMLChar
{
public:
    static void init();
    static bool isSurrogate(uint ucs4);
    static uint surrogateToUcs4(quint16 high, quint16 low);
    static quint16 highSurrogate(uint ucs4);
    static quint16 lowSurrogate(uint ucs4);
    static bool isHighSurrogate(quint16 c);
    static bool isLowSurrogate(quint16 c);
    static bool isValid(uint ucs4);
    static bool isInvalid(uint ucs4);
    static bool isContent(uint ucs4);
    static bool isMarkup(uint ucs4);
    static bool isSpace(uint ucs4);
    static bool isXML11Space(uint ucs4);
    static bool isNameStart(uint ucs4);
    static bool isName(uint ucs4);
    static bool isNCNameStart(uint ucs4);
    static bool isNCName(uint ucs4);
    static bool isPubid(uint ucs4);
};


class FastInfosetHash
{
public:
    FastInfosetHash(int capacity, float lfactor = FastInfosetHashDefaultLoadFactorConst);
    FastInfosetHash();
    int size() const;
public:
    virtual void clear() = 0;
    virtual void setFixedHash(FastInfosetHash* hash, bool clear) = 0;
public:    
    static int hashHash(int h);
    static int indexFor(int h, int length);
protected:
    int m_fixedSize;
    int m_size;
    int m_threshold; //The next size value at which to resize (capacity * load factor).
    float m_lfactor; //The load factor for the hash table.
    int m_capacity;
    class FastInfosetHashBucket
    {
    public:
        FastInfosetHashBucket()
            : hash(0), index(-1) { }
        FastInfosetHashBucket(int h, int i)
            : hash(h), index(i) { }
        int hash;
        int index;
    };
};

class FastInfosetStringHash: public FastInfosetHash
{
public:
    class FastInfosetStringHashBucket: public FastInfosetHashBucket
    {
    public:
        FastInfosetStringHashBucket()
            : next(0) {}
        FastInfosetStringHashBucket(const QString& k, int h, int v, FastInfosetStringHashBucket* n)
            : FastInfosetHashBucket(h, v), key(k), next(n) {}
        ~FastInfosetStringHashBucket()
        {
            delete next;
            next = 0;
        }
        QString key;
        FastInfosetStringHashBucket* next;
    };
protected:
    FastInfosetStringHash* m_fixedHash;    
    FastInfosetStringHashBucket* m_last;
    QVector<FastInfosetStringHashBucket *> m_table;
    int m_index;
    int m_characterCount;
public:
    FastInfosetStringHash(int capacity = FastInfosetHashDefaultCapacityConst, 
        float lfactor = FastInfosetHashDefaultLoadFactorConst);
    virtual ~FastInfosetStringHash();
    virtual void clear();
    virtual void setFixedHash(FastInfosetHash* hash, bool clear);
    void setFixedHash(FastInfosetStringHash* hash, bool _clear);    
    int getNextIndex();
    int getIndex() const;
    int loadIndex(const QString& key);
    void add(const QString& key);
    int get(const QString& key);
    int getCharacterCount() const;
    int get(const QString& key, int hash);
    void addHashBucket(const QString& key, int hash, int bucketIndex);
    void resize(int newCapacity);
    void transfer(QVector<FastInfosetStringHashBucket *>& newTable);
    bool equal(const QString& x, const QString& y);
};

class FastInfosetStringAnchorHash: public FastInfosetStringHash
{
private:
    FastInfosetStringHashBucket* m_anchor;
public:
    FastInfosetStringAnchorHash(const QString& anchor,
        int capacity = FastInfosetHashDefaultCapacityConst, float lfactor = FastInfosetHashDefaultLoadFactorConst);
    virtual ~FastInfosetStringAnchorHash();
    virtual void clear();
    virtual void setFixedHash(FastInfosetHash* hash, bool clear);
    void setFixedHash(FastInfosetStringAnchorHash* hash, bool _clear);
    void removeAnchorBucket();
};


class FastInfosetQNameHash: public FastInfosetHash
{
public:
    class QNameHashBucket
    {
    public:
        QNameHashBucket(const QString k, int h, QNameHashBucket* n)
            : key(k), hash(h), count(0), next(n)
        {
            names.resize(1);
        }

        ~QNameHashBucket()
        {
            for (int i = 0; i < count; ++i)
                delete names[i];
            delete next;
            next = 0;
        }
        
        void addName(const FastInfosetQName* name)
        {
            if (count < (int)names.size())
                names[count++] = name;
            else if (count == (int)names.size())
            {
                names.resize(count * 3 / 2 + 1);
                names[count++] = name;
            }
        }

        QString key;
        int hash;
        QVector<const FastInfosetQName *> names;
        int count;
        QNameHashBucket* next;
    };
public:    
    FastInfosetQNameHash(int capacity = FastInfosetHashDefaultCapacityConst,
        float lfactor = FastInfosetHashDefaultLoadFactorConst);
    virtual ~FastInfosetQNameHash();
    virtual void clear();
    virtual void setFixedHash(FastInfosetHash* hash, bool clear);
    void setFixedHash(FastInfosetQNameHash* hash, bool _clear);
    int getNextIndex();
    int getIndex() const;
    QNameHashBucket* queryBucket(const QString& key);
    QNameHashBucket* queryDynBucket(const QString& key);
    QNameHashBucket* getBucket(const QString& key, int hash);
    QNameHashBucket* addHashBucket(const QString& key, int hash, int bucketIndex);
    void resize(int newCapacity);
private:
    void transfer(QVector<QNameHashBucket *> newTable);
    bool equal(const QString& x, const QString& y);
private:
    QVector<QNameHashBucket *> m_table;
    FastInfosetQNameHash* m_fixedHash;   
    int m_index;
};



class WideCharBufferHash: public FastInfosetHash
{
public:
    class WideCharBufferHashBucket: public FastInfosetHashBucket
    {
    public:
        QChar* buffer;
        int size;
        WideCharBufferHashBucket* next;
        
        WideCharBufferHashBucket(const QChar* ptr, int offset, int len, int h, int i, WideCharBufferHashBucket* n)
            : FastInfosetHashBucket(h, i), size(len), next(n)
        {
            buffer = (QChar *)malloc(len * sizeof(QChar));
            memcpy(buffer, &ptr[offset], len * sizeof(QChar));
        }

        virtual ~WideCharBufferHashBucket()
        {
            free(buffer);
            buffer = 0;
            size = 0;
            delete next;
            next = 0;
        }
        
        bool equalsBuffer(const QChar* ptr, int offset, int len)
        {
            if (size == len)
            {
                int n = size;
                int i = 0;
                int j = offset;
                while (n-- != 0)
                {
                    if (buffer[i++] != ptr[j++])
                        return false;
                }
                return true;
            }
            return false;
        }
    };

public:
    WideCharBufferHash(int capacity = FastInfosetHashDefaultCapacityConst, float lfactor = FastInfosetHashDefaultLoadFactorConst);
    virtual ~WideCharBufferHash();
    virtual void clear();
    virtual void setFixedHash(FastInfosetHash* hash, bool clear);
    void setFixedHash(WideCharBufferHash* hash, bool _clear);
    int get(const QChar* ptr, int offset, int len);
    int loadIndex(const QChar* ptr, int offset, int len);
    int getCharacterCount() const;
    int get(const QChar* ptr, int offset, int len, int hash);
    void addHashBucket(const QChar* ptr, int offset, int len, int hash, int value, int bucketIndex);
    void resize(int newCapacity);
    void transfer(QVector<WideCharBufferHashBucket *>& newTable);
private:
    WideCharBufferHash* m_fixedHash;
    int m_characterCount;    
    QVector<WideCharBufferHashBucket *> m_table;
};

class FastInfosetVector
{
public:
    FastInfosetVector();
    int getSize() const;
    int getMaximumCapacity() const;
    void setMaximumCapacity(int capacity);
    virtual void setFixedVector(FastInfosetVector* array, bool clear) = 0;
    virtual void clear() = 0;
protected:
    int m_size;
    int m_fixedSize;
    int m_maximumCapacity;
};


class FastInfosetStringVector: public FastInfosetVector
{    
public:
    FastInfosetStringVector(int capacity = FastInfosetValueVectorDefaultCapacityConst,
        int maximumCapacity = FastInfosetValueVectorMaxCapacityConst, bool clear = false);
    virtual ~FastInfosetStringVector();
    virtual void clear();
    virtual void setFixedVector(FastInfosetVector* vector, bool clear);
    void setFixedVector(FastInfosetStringVector* vector, bool _clear);
    QVector<QString> getCompleteVector() const;
    const QString& get(int i) const;
    int add(const QString& s);
protected:
    void resize();
private:
    QVector<QString> m_vector;
    FastInfosetStringVector* m_fixedVector;
    bool m_clear;
};


#define PREFIX_MAP_SIZE 64
class FastInfosetPrefixVector: public FastInfosetVector
{
private:
    struct PrefixEntry
    {
        PrefixEntry* next;
        int prefixId;
        PrefixEntry() : next(0), prefixId(-1) {}
    };
    
    struct NamespaceEntry
    {
        NamespaceEntry* next;
        int declarationId;
        int namespaceIndex;
        QString prefix;
        QString namespaceName;
        int prefixEntryIndex;
        NamespaceEntry() : next(0), declarationId(-1), namespaceIndex(-1), prefixEntryIndex(-1) {}
    };
public:
    FastInfosetPrefixVector(int initialCapacity = FastInfosetValueVectorDefaultCapacityConst, int maxCapacity = FastInfosetValueVectorMaxCapacityConst);
    virtual ~FastInfosetPrefixVector();
    int scope(int index) const;
    void clearDeclarationIds();
    void pushScope(int prefixIndex, int namespaceIndex);
    void pushScopeWithPrefixEntry(const QString& prefix,
                                    const QString& namespaceName,
                                    int prefixIndex,
                                    int namespaceIndex);
    void popScope(int prefixIndex);
    void popScopeWithPrefixEntry(int prefixIndex);
    const QString& getNamespaceFromPrefix(const QString& prefix);
    const QString& getPrefixFromNamespace(const QString& namespaceName);
    void getPrefixsFromNamespace(const QString& namespaceName, QVector<QString>& list);
    const QString& get(int i) const;
    int add(const QString& s);
    virtual void clear();
    void clearAll(bool finalize = false);
protected:
    void resize();
private:
    void initializeEntries();
    void increaseNamespacePool(int capacity);
    void increasePrefixPool(int capacity);
    int countNamespacePool() const;
    int countPrefixPool() const;
    virtual void setFixedVector(FastInfosetVector* vector, bool clear);
    void setFixedVector(FastInfosetPrefixVector* vector, bool _clear);
    QVector<QString> getCompleteVector();
private:
    QVector<int> m_scope;
    QVector<QString> m_vector;
    QVector<NamespaceEntry *> m_namespacesScope;
    QVector<PrefixEntry *> m_prefixesScope;
    FastInfosetPrefixVector* m_fixedVector;
    PrefixEntry* m_prefixList;
    NamespaceEntry* m_namespaceList;
    int m_capacity;
public:
    int declarationId;
};

class QualifiedNameVector: public FastInfosetVector
{
public:        
    QualifiedNameVector(int capacity = FastInfosetValueVectorDefaultCapacityConst, 
        int maximumCapacity = FastInfosetValueVectorMaxCapacityConst);
    virtual ~QualifiedNameVector();
    virtual void clear();
    const QVector<const FastInfosetQName *>& vector() const;
    virtual void setFixedVector(FastInfosetVector* vector, bool clear);
    void setFixedVector(QualifiedNameVector* vector, bool _clear);
    QVector<const FastInfosetQName *> getCompleteVector(); 
    void add(const FastInfosetQName* qname);
    void resize();
private:
    QVector<const FastInfosetQName *> m_vector;
    QualifiedNameVector* m_fixedVector;
};


class FastInfosetStringBuffer: public FastInfosetVector
{
public:
    typedef QVector<QPair<int, int>> StringRefs;
    FastInfosetStringBuffer(int capacity = FastInfosetValueVectorDefaultCapacityConst, 
        int maximumCapacity = FastInfosetValueVectorMaxCapacityConst,
        int initialCharacterSize = 512, 
        int maximumCharacterSize = INT_MAX);
    virtual ~FastInfosetStringBuffer();
    virtual void clear();
    QString* buffer();
    int getBufferLength() const;
    virtual void setFixedVector(FastInfosetVector* vector, bool clear);
    void setFixedVector(FastInfosetStringBuffer* vector, bool _clear);
    QString getCompleteBuffer() const;
    StringRefs getCompleteRefs() const;
    QString getString(int i) const;
    void ensureSize(int l);
    void add(int l);
    void add(const QChar* c, int l);
protected:
    void resize();
    void resizeBuffer(int requestedSize);
private:
    int m_maxSize;
    StringRefs m_refs;
    QString m_buffer;
    int m_bufferLength;
    FastInfosetStringBuffer* m_fixedVector;
    int m_fixedBufferLength;
};

extern const QString& emptyXMLString();

QTITAN_END_NAMESPACE

#endif //QTN_FASTINFOSET_UTILS_H

