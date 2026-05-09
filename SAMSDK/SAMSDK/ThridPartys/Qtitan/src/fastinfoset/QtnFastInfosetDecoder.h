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

#ifndef QTN_FASTINFOSET_PARSER_H
#define QTN_FASTINFOSET_PARSER_H

#include <QMap>

#include "QtnFastInfosetVocabulary.h"
#include "QtnFastInfosetAlgorithms.h"

QTITAN_BEGIN_NAMESPACE

enum StringDecodeKind {
        StringDecodeString = 0,
        StringDecodeIndex = 1,
        StringDecodeEncodingAlgorithm = 2,
        StringDecodeEmpty = 3
};

class AttributeVerifier
{
public:
    struct Entry
    {
        Entry() 
            : iteration(0), value(0), hashNext(0), poolNext(0) {}
        int iteration;
        int value;        
        Entry* hashNext;        
        Entry* poolNext;
    };    
    AttributeVerifier();
    ~AttributeVerifier();
    void clear(bool destroy = false);
    void reset();
    void increase(int capacity);
    void check(int hash, int value);
    static int getMapSize();
    bool next();
private:
    int m_current;
    QVector<Entry *> m_map;
    Entry* m_poolHead;
    Entry* m_poolCurrent;
    Entry* m_poolTail;
};

class FastInfosetDecoder
{
protected:
    FastInfosetDecoder(QIODevice* device, bool deviceExternal);
    virtual ~FastInfosetDecoder();
    virtual void setBufferSize(int bufferSize);
    virtual int getBufferSize() const;
    virtual void setRegisteredEncodingAlgorithms(const EncodingAlgorithmMap& algorithms);
    virtual const EncodingAlgorithmMap& getRegisteredEncodingAlgorithms() const;
    QIODevice* device() const { return m_device;  }
    void reset();
    void setVocabulary(VectorVocabulary* v);    
    void decodeDII();    
    void decodeAdditionalData();    
    void decodeExternalVocabulary();
    void decodeExternalVocabularyURI();
    void decodeStringVectorTableUtf8(FastInfosetStringVector* v);
    void decodePrefixVectorTable(FastInfosetPrefixVector* v);
    void decodeStringBufferTable(FastInfosetStringBuffer* buffer);
    void decodeStringVectorTable(FastInfosetStringVector* v);
    void decodeQualifiedNameTable(QualifiedNameVector* v, bool isAttr);
    int decodeNumberOfItemsOfSequence();
    void decodeNotations();
    void decodeUnparsedEntities();
    QString decodeEncoding();
    QString decodeVersion();
    const FastInfosetQName* decodeEIIIndexMedium();
    const FastInfosetQName* decodeEIIIndexLarge();    
    int decodeNonIdentifyingStringOnFirstBit();
    void decodeOctetsOnFifthBitOfNonIdentifyingStringOnFirstBit(int b);
    void decodeOctetsOnSeventhBitOfNonIdentifyingStringOnThirdBit(int b);
    QString decodeIdentifyingNonEmptyStringOnFirstBit(FastInfosetStringVector* table);
    QString decodeIdentifyingNonEmptyStringOnFirstBitAsPrefix(bool namespaceNamePresent);
    QString decodeIdentifyingNonEmptyStringIndexOnFirstBitAsPrefix(bool namespaceNamePresent);
    QString decodeIdentifyingNonEmptyStringOnFirstBitAsNamespaceName(bool prefixPresent);
    QString decodeIdentifyingNonEmptyStringIndexOnFirstBitAsNamespaceName(bool prefixPresent);
    bool compareCharsWithCharBufferFromEndToStart(const QChar* c);
    QString decodeNonEmptyOctetStringOnSecondBitAsUtf8String();
    void decodeNonEmptyOctetStringOnSecondBitAsUtf8CharArray();
    void decodeNonEmptyOctetStringLengthOnSecondBit();
    int decodeIntegerIndexOnSecondBit();
    void decodeHeader();
    void decodeRestrictedAlphabetAsCharBuffer();
    QString decodeRestrictedAlphabetAsString();
    QString decodeRAOctetsAsString(const QString& restrictedAlphabet);
    void decodeFourBitAlphabetOctetsAsCharBuffer(const QString& restrictedAlphabet);
    void decodeAlphabetOctetsAsCharBuffer(const QString& restrictedAlphabet);
    void resetBits();
    int readBits(int bits);
    void decodeUtf8StringAsCharBuffer();
    void decodeUtf8StringAsCharBuffer(QChar* ch, int offset);
    QString decodeUtf8StringAsString();
    void decodeUtf16StringAsCharBuffer();
    QString decodeUtf16StringAsString();
    void readOctetBufferChunk(int chunkSize);
    void decodeUtf8StringIntoCharBuffer();
    void decodeUtf8StringIntoCharBuffer(QChar* ch, int offset);
    void decodeTwoToFourByteUtf8Character(quint8 b1, int end);
    void decodeTwoToFourByteUtf8Character(QChar* ch, quint8 b1, int end);
    void decodeUtf8NCNameIntoCharBuffer();
    void decodeUtf8NCNameStartTwoToFourByteCharacters(quint8 b1, int end);
    void decodeUtf8NCNameTwoToFourByteCharacters(quint8 b1, int end);
    QChar decodeUtf8ThreeByteChar(int end, quint8 b1);
    quint32 decodeUtf8FourByteChar(int end, quint8 b1);
    void decodeUtf16StringIntoCharBuffer();
    quint8 read();
    int peek();
    int peek2();
    bool isFastInfosetDocument();
    bool arrayEquals(const quint8* b1, int offset, const QChar* b2, int length);
    static bool isFastInfosetDocument(QIODevice* device);
protected:
    int m_namespaceNameIndex;
    int m_bitsLeftInOctet;
    QChar m_utf8_highSurrogate;
    QChar m_utf8_lowSurrogate;
    QIODevice* m_device;
    bool m_deviceInternal;
    QMap<QString, VectorVocabulary *> m_externalVocabularies;
    bool m_vIsInternal;            
    EncodingAlgorithmMap m_registeredEncodingAlgorithms;    
    VectorVocabulary* m_vocabulary;
    FastInfosetPrefixVector* m_prefixTable;
    QualifiedNameVector* m_elementNameTable;
    QualifiedNameVector* m_attributeNameTable;
    FastInfosetStringBuffer* m_characterContentChunkTable;
    FastInfosetStringVector* m_attributeValueTable;
    int m_b;
    bool m_terminate;
    bool m_doubleTerminate;
    bool m_addToTable;
    int m_integer;
    int m_identifier;
    int m_bufferSize;
    quint8* m_octetBufferPtr;
    int m_octetBufferSize;
    int m_octetBufferStart;
    int m_octetBufferOffset;
    int m_octetBufferChunkSize;
    int m_octetBufferEnd;
    QString m_charBuffer;
    int m_charBufferLength;
    AttributeVerifier* m_attrVerifier;
    int m_prefixIndex;
};

namespace DecoderStateTables
{
    // EII child states
    enum EII_ENUM
    {
        EII_NO_AIIS_INDEX_SMALL         = 0,
        EII_AIIS_INDEX_SMALL            = 1,
        EII_INDEX_MEDIUM                = 2,
        EII_INDEX_LARGE                 = 3,
        EII_NAMESPACES                  = 4,
        EII_LITERAL                     = 5,
        CII_UTF8_SMALL_LENGTH           = 6,
        CII_UTF8_MEDIUM_LENGTH          = 7,
        CII_UTF8_LARGE_LENGTH           = 8,
        CII_UTF16_SMALL_LENGTH          = 9,
        CII_UTF16_MEDIUM_LENGTH         = 10,
        CII_UTF16_LARGE_LENGTH          = 11,
        CII_RA                          = 12,
        CII_EA                          = 13,
        CII_INDEX_SMALL                 = 14,
        CII_INDEX_MEDIUM                = 15,
        CII_INDEX_LARGE                 = 16,
        CII_INDEX_LARGE_LARGE           = 17,    
        COMMENT_II                      = 18,
        PROCESSING_INSTRUCTION_II       = 19,
        DOCUMENT_TYPE_DECLARATION_II    = 20,
        UNEXPANDED_ENTITY_REFERENCE_II  = 21,
        TERMINATOR_SINGLE               = 22,
        TERMINATOR_DOUBLE               = 23
    };

    extern int DII[256];        
    extern const int DII_RANGES[29][2];

    extern int EII[256];
    extern const int EII_RANGES[49][2];

    // AII states
    enum AII_ENUM
    {
        AII_INDEX_SMALL                 = 0,
        AII_INDEX_MEDIUM                = 1,
        AII_INDEX_LARGE                 = 2,
        AII_LITERAL                     = 3,
        AII_TERMINATOR_SINGLE           = 4,
        AII_TERMINATOR_DOUBLE           = 5
    };

    extern int AII[256];
    extern const int AII_RANGES[11][2];
        

    // AII value states
    enum NISTRING_ENUM
    {
        NISTRING_UTF8_SMALL_LENGTH     = 0,
        NISTRING_UTF8_MEDIUM_LENGTH    = 1,
        NISTRING_UTF8_LARGE_LENGTH     = 2,
        NISTRING_UTF16_SMALL_LENGTH    = 3,
        NISTRING_UTF16_MEDIUM_LENGTH   = 4,
        NISTRING_UTF16_LARGE_LENGTH    = 5,
        NISTRING_RA                    = 6,
        NISTRING_EA                    = 7,
        NISTRING_INDEX_SMALL           = 8,
        NISTRING_INDEX_MEDIUM          = 9,
        NISTRING_INDEX_LARGE           = 10,
        NISTRING_EMPTY                 = 11
    };

    extern int NISTRING[256];
    extern const int NISTRING_RANGES[29][2];
        
    enum ISTRING_ENUM
    {
        ISTRING_SMALL_LENGTH        = 0,
        ISTRING_MEDIUM_LENGTH       = 1,
        ISTRING_LARGE_LENGTH        = 2,
        ISTRING_INDEX_SMALL         = 3,
        ISTRING_INDEX_MEDIUM        = 4,
        ISTRING_INDEX_LARGE         = 5,
        ISTRING_PREFIX_NAMESPACE_LENGTH_3   = 6,
        ISTRING_PREFIX_NAMESPACE_LENGTH_5   = 7,
        ISTRING_PREFIX_NAMESPACE_LENGTH_29  = 8,
        ISTRING_PREFIX_NAMESPACE_LENGTH_36  = 9,
        ISTRING_PREFIX_NAMESPACE_INDEX_ZERO = 10

    };

    extern int ISTRING[256];
    extern const int ISTRING_RANGES[9][2];
        
    extern int ISTRING_PREFIX_NAMESPACE[256];
    extern const int ISTRING_PREFIX_NAMESPACE_RANGES[18][2];

    // UTF-8 states
    enum UTF8_ENUM
    {
        UTF8_NCNAME_NCNAME         = 0,
        UTF8_NCNAME_NCNAME_CHAR    = 1,
        UTF8_TWO_BYTES             = 2,
        UTF8_THREE_BYTES           = 3,
        UTF8_FOUR_BYTES            = 4
    };

    extern int UTF8_NCNAME[256];
    extern const int UTF8_NCNAME_RANGES[16][2];
    extern const int UTF8_ONE_BYTE;
    extern int UTF8[256];        
    extern const int UTF8_RANGES[11][2];
};

QTITAN_END_NAMESPACE

#endif //QTN_FASTINFOSET_PARSER_H
