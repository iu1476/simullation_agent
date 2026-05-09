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

#ifndef QTN_FASTINFOSET_ENCODER_H
#define QTN_FASTINFOSET_ENCODER_H

#include "QtnFastInfosetConsts.h"
#include "QtnFastInfosetVocabulary.h"
#include "QtnFastInfosetAlgorithms.h"

QTITAN_BEGIN_NAMESPACE

class FastInfosetEncoder
{
public:
    friend class EncodingBufferOutputStream;
    inline QIODevice* device() const { return m_device; }
    //only UTF8 and UTF16BE encoding allowed
    void setEncoding(const QString& encoding);
    const QString& getEncoding() const;
    void setRegisteredEncodingAlgorithms(const EncodingAlgorithmMap& algorithms);
    const EncodingAlgorithmMap& getRegisteredEncodingAlgorithms() const;
    int getMinCharacterValueSize() const;
    void setMinCharacterValueSize(int size);
    int getMaxCharacterValueSize() const;
    void setMaxCharacterValueSize(int size);
    int getCharacterContentChunkMapMemoryLimit() const;
    void setCharacterContentChunkMapMemoryLimit(int size);
    int getMinAttributeValueSize() const;
    void setMinAttributeValueSize(int size);
    int getMaxAttributeValueSize() const;
    void setMaxAttributeValueSize(int size);
    void setAttributeValueMapMemoryLimit(int size);
    int getAttributeValueMapMemoryLimit() const;    
    void setVocabulary(HashVocabulary* vocabulary);
protected:
    FastInfosetEncoder(QIODevice* device, bool deviceInternal);
    virtual ~FastInfosetEncoder();
    bool isCharacterContentChunkLengthMatchesLimit(int length);
    bool canAddCharacterContentToTable(int length, WideCharBufferHash* map);
    bool isAttributeValueLengthMatchesLimit(int length);
    bool canAddAttributeToTable(int length);
    void reset();
    void encodeHeader(bool encodeXmlDecl);
    void encodeInitialVocabulary();
    void encodeDocumentTermination();
    void encodeElementTermination();
    void encodeTermination();
    void encodeNamespaceAttribute(const QString& prefix, const QString& uri);
    void encodeCharacters(const QChar* ch, int offset, int length);
    void encodeNumericFourBitCharacters(QChar* ch, int offset, int length, bool addToTable);
    void encodeDateTimeFourBitCharacters(QChar* ch, int offset, int length, bool addToTable);
    void encodeFourBitCharacters(int id, int* table, QChar* ch, int offset, int length, bool addToTable);
    void encodeAlphabetCharacters(const QString& alphabet, QChar* ch, int offset, int length, bool addToTable);
    void encodeProcessingInstruction(const QString& target, const QString& data);
    void encodeDocumentTypeDeclaration(const QString& systemId, const QString& publicId);
    void encodeComment(const QChar* ch, int offset, int length);
    void encodeCommentNoClone(QChar* ch, int offset, int length);
    void encodeElementQualifiedNameOnThirdBit(const QString& namespaceURI, 
                                                const QString& prefix, 
                                                const QString& localName);
    void encodeLiteralElementQualifiedNameOnThirdBit(const QString& namespaceURI, 
                                                        const QString& prefix,
                                                        const QString& localName,
                                                        FastInfosetQNameHash::QNameHashBucket* bucket);
    void encodeAttributeQualifiedNameOnSecondBit(const QString& namespaceURI, 
                                                    const QString& prefix,
                                                    const QString& localName);
    bool encodeLiteralAttributeQualifiedNameOnSecondBit(const QString& namespaceURI, 
                                                        const QString& prefix,
                                                        const QString& localName,
                                                        FastInfosetQNameHash::QNameHashBucket* bucket);
    void encodeNonIdentifyingStringOnFirstBit(const QString& s, 
                                                FastInfosetStringHash* map, 
                                                bool addToTable,
                                                bool mustBeAddedToTable);
    void encodeNonIdentifyingStringOnFirstBit(const QString& s,
                                                WideCharBufferHash* map,
                                                bool addToTable);
    void encodeNonIdentifyingStringOnFirstBit(const QChar* ch, int offset, int length, WideCharBufferHash* map,
            bool addToTable);
    void encodeNumericNonIdentifyingStringOnFirstBit(const QString& s, 
                                                        bool addToTable, bool mustBeAddedToTable);
    void encodeDateTimeNonIdentifyingStringOnFirstBit(const QString& s,
                                                        bool addToTable,
                                                        bool mustBeAddedToTable);
    void encodeNonIdentifyingStringOnFirstBit(int id, int* table, 
                                                const QString& s,
                                                bool addToTable,
                                                bool mustBeAddedToTable);
    void encodeNonIdentifyingStringOnFirstBit(const QString& URI, int id, const FastInfosetAlgorithmBuffer* buffer);
    void encodeAIIOctetAlgorithmData(int id, quint8* d, int offset, int length);
    void encodeAIIObjectAlgorithmData(int id, const FastInfosetAlgorithmBuffer* buffer, EncodingAlgorithm* ea);
    void encodeAIIBuiltInAlgorithmData(int id, const FastInfosetAlgorithmBuffer* buffer, int offset, int length);
    void encodeNonIdentifyingStringOnThirdBit(const QChar* ch, int offset, 
                                                int length,
                                                WideCharBufferHash* map, 
                                                bool addToTable);
    void encodeNonIdentifyingStringOnThirdBit(const QString& URI, int id, const FastInfosetAlgorithmBuffer* buffer);
    void encodeNonIdentifyingStringOnThirdBit(const QString& URI, int id, const quint8* d, int offset, int length);
    void encodeCIIOctetAlgorithmData(int id, const quint8* d, int offset, int length);
    void encodeCIIObjectAlgorithmData(int id, const FastInfosetAlgorithmBuffer* buffer, EncodingAlgorithm* ea);
    void encodeCIIBuiltInAlgorithmData(int id, const FastInfosetAlgorithmBuffer* buffer, int offset, int length);
    void encodeCIIBuiltInAlgorithmDataAsCDATA(const QChar* ch, int offset, int length);
    void encodeIdentifyingNonEmptyStringOnFirstBit(const QString& s, FastInfosetStringHash* map);
    void encodeNonEmptyOctetStringOnSecondBit(const QString& s);
    void encodeNonZeroOctetStringLengthOnSecondBit(int length);
    void encodeNonEmptyCharacterStringOnFifthBit(const QString& s);
    void encodeNonEmptyCharacterStringOnFifthBit(const QChar* ch, int offset, int length);
    void encodeNonZeroOctetStringLengthOnFifthBit(int length);
    void encodeNonEmptyCharacterStringOnSeventhBit(const QChar* ch, int offset, int length);
    void encodeNonEmptyFourBitCharacterStringOnSeventhBit(int* table, QChar* ch, int offset, int length);
    void encodeNonEmptyFourBitCharacterString(int* table, const QChar* ch, int offset,
                                                int octetPairLength, 
                                                int octetSingleLength);
    void encodeNonEmptyNBitCharacterStringOnSeventhBit(const QString& alphabet, QChar* ch, int offset, int length);
    void encodeNonZeroOctetStringLengthOnSenventhBit(int length);
    void encodeNonZeroIntegerOnSecondBitFirstBitOne(int i);
    void encodeNonZeroIntegerOnSecondBitFirstBitZero(int i);
    void encodeNonZeroIntegerOnThirdBit(int i);
    void encodeNonZeroIntegerOnFourthBit(int i);
    void encodeNonEmptyUTF8StringAsOctetString(int b, const QString& s, int constants[]);
    void encodeNonEmptyUTF8StringAsOctetString(int b, const QChar* ch, int offset, int length, int constants[]);
    void encodeNonZeroOctetStringLength(int b, int length, int constants[]);
    void encodeNonZeroInteger(int b, int i, int constants[]);
    void mark();
    void resetMark();
    void write(quint8 b);
    void write(const quint8* b, int length);
    void write(const quint8* b, int offset, int length);
protected:
    int encodeUTF8String(const QString& s);
    void ensureEncodingBufferSizeForUtf8String(int length);
    int encodeUTF8String(const QChar* ch, int offset, int length);
    void encodeCharacterAsUtf8FourByte(int c, const QChar* ch, int chpos, int chend, int bpos);
    int encodeUtf16String(const QString& s);
    void ensureEncodingBufferSizeForUtf16String(int length);
    int encodeUtf16String(const QChar* ch, int offset, int length);
    static QString getPrefixFromQualifiedName(const QString& qName);
private:
    void resetBits();
    void writeBits(int bits, int v);
    void ensureSize(int length);
    void resize(int length);
    void flush();
    int* m_NumericCharsTable;
    int* m_DataTimeCharsTable;
    int maxCharacter(const QString& alphabet);    
    bool m_isUTF8;
    int m_nonIdentifyingStringOnThirdBitCES;
    int m_nonIdentifyingStringOnFirstBitCES;
    EncodingAlgorithmMap m_registeredEncodingAlgorithms;
    int m_bitsLeftInOctet;
    quint8* m_encodingBufferPtr;
    int m_encodingBufferSize;
    int m_encodingBufferIndex;
protected:
    HashVocabulary* m_vocabulary;
    bool m_terminate;
    unsigned char m_b;
    QIODevice* m_device;
    bool m_deviceInternal;
    QVector<quint8> m_buffer;
    int m_bufferOffset;
    int m_markIndex;
    int m_minAttributeValueSize;
    int m_maxAttributeValueSize;
    int m_attributeValueMapTotalCharactersConstraint;
    int m_minCharacterValueSize;
    int m_maxCharacterValueSize;
    int characterContentChunkMapTotalCharactersConstraint;
    
};

QTITAN_END_NAMESPACE


#endif //QTN_FASTINFOSET_ENCODER_H
