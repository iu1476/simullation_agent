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

#ifndef FASINFOSET_STREAM_READER_PRIVATE_H
#define FASINFOSET_STREAM_READER_PRIVATE_H

#include "QtnFastInfosetUtils.h"
#include "QtnFastInfosetDecoder.h"
#include "QtnFastInfosetStreamReader.h"

QTITAN_BEGIN_NAMESPACE

class Attributes;
class FastInfosetStreamReaderPrivate: public FastInfosetDecoder
{
public:
    enum ReaderState
    {
        READ_INIT = -1,
        READ_START_DOCUMENT = 0,
        READ_START_ELEMENT_TERMINATE = 1,
        READ_SINGLE_TERMINATE_ELEMENT_WITH_NAMESPACES = 2,
        READ_DOUBLE_TERMINATE_ELEMENT = 3,
        READ_END_DOCUMENT = 4
    };

    friend class FastInfosetStreamReader;
    FastInfosetStreamReaderPrivate(QIODevice* device, bool deviceInternal);
    virtual ~FastInfosetStreamReaderPrivate();
    void reset();
    int depth() const;
    void resetError();
    bool next();
private:
    void processUtf8CharacterString(quint8 b);
    void processUtf16CharacterString(quint8 b);
    void popStack();
    void convertBase64AlorithmDataToCharacters(QVariant& value);
    void base64Decode(QVariant& value, quint8* data, int offset, int length);
    bool isBase64Follows();
    void checkTextState();
public:
    QString getElementText();
    QXmlStreamReader::TokenType nextTag();
    QXmlStreamReader::TokenType nextTag(bool currentTagRead);
    bool hasNext() const;
    const QString& getNamespaceUri(const QString& prefix);
    bool isWhiteSpace();
    bool isCDATA();
    int getAttributeCount() const;
    const QString& getAttributeNamespace(int index);
    const QString& getAttributeLocalName(int index);
    const QString& getAttributePrefix(int index);
    const QString& getAttributeType(int index);
    const QString& getAttributeValue(const QString& namespaceURI, const QString& localName);
    const QString& getAttributeValue(int index);
    int getNamespaceCount() const;
    const QString& getNamespacePrefix(int index);
    const QString& getNamespaceUri(int index);
    QXmlStreamReader::TokenType tokenType() const;
    const QString& getText();
    const QString& name() const;
    const QString& localName() const;
    const QString& namespaceUri() const;
    const QString& prefix() const;
    const QString& version() const;
    bool isStandalone() const;
    const QString& encoding() const;
    const QString& processingInstructionTarget() const;
    const QString& processingInstructionData() const;
    const QString& getComment() const;
    const QString& getAttributeNameString(int index) const;
    const QString& getTextAlgorithmURI() const;
    int getTextAlgorithmIndex() const;
    int getTextAlgorithmSize();
    int getTextAlgorithmBytes(int sourceStart, quint8* target, int targetStart, int length);
    int peekNext();
    const QString& getNamespaceDecl(const QString& prefix) const;
    const QString& getPrefixFromNamespace(const QString& ns) const;
    void getPrefixsFromNamespace(const QString& ns, QVector<QString>& list) const;
    const QString& getURI(const QString& prefix) const;
protected:
    void processDII();
    void processDIIOptionalProperties(quint8 b);
    void resizeNamespaceAIIs();
    void processEIIWithNamespaces(bool hasAttributes);
    void processEII(const FastInfosetQName* name, bool hasAttributes);
    void processAIIs();
    const FastInfosetQName* processEIIIndexMedium(quint8 b);
    const FastInfosetQName* processEIIIndexLarge(quint8 b);
    const FastInfosetQName* processLiteralQualifiedName(int state);
    void processCommentII();
    void processProcessingII();
    void processUnexpandedEntityReference(quint8 b);
    void processCIIEncodingAlgorithm(bool addToTable);
    void processAIIEncodingAlgorithm(const FastInfosetQName* name, bool addToTable);
    void convertEncodingAlgorithmDataToCharacters();
private:
    bool m_documentTypeDeclarationOccured;
    quint8 m_base64TaleBytes[3];
    int m_base64TaleLength;
    ReaderState m_readerState;
    QXmlStreamReader::TokenType m_tokenType;
    struct ElementStackItem
    {
        ElementStackItem() : qname(0), namespaceAIIsStart(0), namespaceAIIsEnd(0) {}
        const FastInfosetQName* qname;
        int namespaceAIIsStart;
        int namespaceAIIsEnd;
    };
    QVector<ElementStackItem> m_stack;
    int m_stackCount;    
    QVector<QString> m_namespaceAIIsPrefix;
    QVector<QString> m_namespaceAIIsNamespaceName;
    QVector<int> m_namespaceAIIsPrefixIndex;
    int m_namespaceAIIsIndex;
    int m_currentNamespaceAIIsStart;
    int m_currentNamespaceAIIsEnd;
    const FastInfosetQName* m_qualifiedName;
    Attributes* m_attributes;
    bool m_clearAttributes;
    QString m_characters;
    QString m_algorithmString;
    QString m_algorithmURI;
    FastInfoset::EncodingAlgorithmId m_algorithmId;
    quint8* m_algorithmBufferPtr;
    int m_algorithmBufferSize;
    QString m_encoding;
    bool m_standalone;
    QString m_version;
    QString m_dtdSystemId;
    QString m_dtdPublicId;
    QString m_piTarget;
    QString m_piData;
    QString m_comment;
    QString m_errorString;
    FastInfoset::ErrorCode m_errorCode;
    bool m_cdata;
};

class Attributes
{
private:
    static const int DEFAULT_CAPACITY = 8;
    int m_attributeCount;
    QVector<const FastInfosetQName *> m_names;
    QVector<QString> m_values;
public:
    Attributes();
    int getLength() const;
    const QString& getLocalName(int index) const;
    const QString& getQualifiedName(int index) const;
    const QString& getPrefix(int index) const;
    const QString& getType(int index) const;
    const QString& getType(const QString& qName) const;
    const QString& getURI(int index) const;
    const QString& getValue(int index) const;
    int getIndex(const QString& qName) const;
    const QString& getValue(const QString& qName) const;
    int getIndex(const QString& uri, const QString& localName) const;
    const QString& getType(const QString& uri, const QString& localName) const;
    const QString& getValue(const QString& uri, const QString& localName) const;
    void clear();
    void addAttribute(const FastInfosetQName* name, const QString& value);
    const FastInfosetQName* getQualifiedName(int index);
private:
    void resize();
};


QTITAN_END_NAMESPACE

#endif //FASINFOSET_STREAM_READER_PRIVATE_H
