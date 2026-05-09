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

#ifndef QTN_FASTINFOSET_STREAM_WRITER_PRIVATE_H
#define QTN_FASTINFOSET_STREAM_WRITER_PRIVATE_H

#include "QtnFastInfosetUtils.h"
#include "QtnFastInfosetEncoder.h"
#include "QtnFastInfosetStreamWriter.h"

QTITAN_BEGIN_NAMESPACE

class FastInfosetWriterNamespaceContext;
class FastInfosetStreamWriterPrivate: public FastInfosetEncoder
{
public:
    friend class FastInfosetStreamWriter;
    FastInfosetStreamWriterPrivate(QIODevice* device, bool deviceInternal);
    virtual ~FastInfosetStreamWriterPrivate();
    void writeStartDocument();
    void close();
    void writeStartDocument(const QString& version);
    void writeStartDocument(const QString& encoding, const QString& version);
    void writeEndDocument();
    void writeStartElement(const QString& namespaceURI, const QString& name);
    void writeStartElement(const QString& prefix, const QString& name, const QString& namespaceURI);
    void writeEmptyElement(const QString& namespaceURI, const QString& name);
    void writeEmptyElement(const QString& prefix, const QString& name, const QString& namespaceURI);
    void writeEndElement();
    void writeAttribute(const QString& namespaceURI, const QString& name, const QVariant& value, FastInfoset::EncodingAlgorithmId id);
    void writeAttribute(const QString& prefix, const QString& namespaceURI, const QString& name, const QVariant& value, FastInfoset::EncodingAlgorithmId id);
    void writeNamespace(const QString &namespaceUri, const QString &prefix);
    void writeDefaultNamespace(const QString& namespaceUri);
    void writeComment(const QString& data);
    void writeProcessingInstruction(const QString& target);
    void writeProcessingInstruction(const QString& target, const QString& data);
    void writeCData(const QString& text);
    void writeDTD(const QString& name, const QString& publicId, const QString& systemId);
    void writeEntityRef(const QString& name);
    void writeDataValue(const QVariant& value, FastInfoset::EncodingAlgorithmId id, bool isAttribute);
    const QString& getPrefix(const QString& uri);
    void setPrefix(const QString& prefix, const QString& uri);
    void setDefaultNamespace(const QString& uri);
    int depth();
    const QString& getNamespaceURI(const QString& prefix);
    void getPrefixes(const QString& namespaceURI, QVector<QString>& list);
    void writeBase64(const quint8* b, int start, int len);
protected:
    void encodeTerminationAndCurrentElement(bool terminateAfter);
private:
    QString m_currentLocalName;
    QString m_currentUri;
    QString m_currentPrefix;
    bool m_inStartElement;
    bool m_isEmptyElement;
    struct AttrData
    {
        QString prefix;
        QString name;
        QString ns;
        QVariant value;
        FastInfoset::EncodingAlgorithmId algorithm;
    };
    struct NamespaceData
    {
        QString prefix;
        QString uri;
    };
    QVector<AttrData> m_attributes;
    QVector<NamespaceData> m_namespaces;

    QVector<bool> m_nsSupportContextStack;
    int m_stackCount;
    FastInfosetWriterNamespaceContext* m_nsContext;
    QString m_errorString;
    FastInfoset::ErrorCode m_errorCode;
};

class FastInfosetWriterNamespaceContext
{
private:
    QVector<QString> m_prefixes;
    QVector<QString> m_namespaceURIs;
    int m_namespacePosition;
    QVector<int> m_contexts;
    int m_contextPosition;    
    int m_currentContext;
public:
    FastInfosetWriterNamespaceContext();
    const QString& getNamespaceURI(const QString& prefix) const;
    const QString& getPrefix(const QString& namespaceURI) const;
    const QString& getNonDefaultPrefix(const QString& namespaceURI) const;
    void getPrefixes(const QString& namespaceURI, QVector<QString>& list) const;
    const QString& getPrefix(int index);
    const QString& getNamespaceURI(int index);
    int getCurrentContextStartIndex();
    int getCurrentContextEndIndex();
    bool isCurrentContextEmpty();
    void declarePrefix(const QString& prefix, const QString& namespaceURI);
    void resizeNamespaces();
    void pushContext();
    void resizeContexts();
    void popContext();
    void reset();
};

QTITAN_END_NAMESPACE

#endif //QTN_FASTINFOSET_STREAM_WRITER_PRIVATE_H



