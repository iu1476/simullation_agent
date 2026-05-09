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

#ifndef QTN_FASTINFOSET_STREAM_WRITER_H
#define QTN_FASTINFOSET_STREAM_WRITER_H

#include <QXmlStreamAttribute>
#include <QXmlStreamAttributes>
#include "QtnFastInfosetStreamReader.h"

QTITAN_BEGIN_NAMESPACE

class FastInfosetStreamWriterPrivate;

class QTITAN_FSI_EXPORT FastInfosetStreamWriter: public IXmlStreamWriter
{
    Q_OBJECT
public:
    explicit FastInfosetStreamWriter(QObject* parent = Q_NULL);
    explicit FastInfosetStreamWriter(const QString& fileName, QObject* parent = Q_NULL);
    explicit FastInfosetStreamWriter(QIODevice* device, QObject* parent = Q_NULL);
    virtual ~FastInfosetStreamWriter();
    void setDevice(QIODevice *device) override;
    QIODevice* device() const override;
    void setAutoFormatting(bool) override;
    bool autoFormatting() const override;
    void setAutoFormattingIndent(int spacesOrTabs) override;
    int autoFormattingIndent() const override;
    void setEncoding(const QString& encoding);
    const QString& encoding() const;
    void writeStartDocument() override;
    void writeStartDocument(const QString& version) override;
    void writeStartDocument(const QString& version, bool standalone) override;
    void writeStartElement(const QString& qualifiedName) override;
    void writeStartElement(const QString& namespaceUri, const QString& name) override;

    void writeStartElement(const QString& prefix, const QString &namespaceUri, const QString& name);
    
    void writeEndDocument() override;
    void writeEndElement() override;
    void writeAttribute(const QString& qualifiedName, const QString& value) override;
    void writeAttribute(const QString& namespaceUri, const QString& name, const QString& value) override;
    void writeAttributeValue(const QString& qualifiedName, const QVariant& value) override;
    void writeAttributeValue(const QString& namespaceUri, const QString& name, const QVariant& value) override;

    void writeEncodedAttribute(const QString &qualifiedName, const QVariant &value, FastInfoset::EncodingAlgorithmId id);
    void writeEncodedAttribute(const QString& prefix, const QString& namespaceUri, const QString& name, const QVariant& value, FastInfoset::EncodingAlgorithmId id);
    void writeEncodedAttribute(const QString &namespaceUri, const QString &name, const QVariant& value, FastInfoset::EncodingAlgorithmId id);
 
    void writeAttribute(const QXmlStreamAttribute& attribute) override;
    void writeAttributes(const QXmlStreamAttributes& attributes) override;

    void writeCDATA(const QString& text) override;

    void writeCharacters(const QString& text) override;
    void writeEncodedCharacters(const QString& text, FastInfoset::EncodingAlgorithmId id);
 
    void writeBase64(const QByteArray& value);
    void writeComment(const QString& text) override;
    void writeDTD(const QString& name, const QString& systemId, const QString& publicId) override;

    void writeTextElement(const QString& qualifiedName, const QString& text) override;
    void writeTextElement(const QString& namespaceUri, const QString& name, const QString& text) override;

    void writeEmptyElement(const QString& qualifiedName) override;
    void writeEmptyElement(const QString& namespaceUri, const QString &name) override;
    void writeEmptyElement(const QString& prefix, const QString& namespaceUri, const QString& name);

    void writeEntityReference(const QString& name) override;

    void writeNamespace(const QString &namespaceUri, const QString &prefix = QString()) override;
    void writeDefaultNamespace(const QString &namespaceUri) override;
    void writeProcessingInstruction(const QString &target, const QString &data = QString()) override;
    void writeCurrentToken(const FastInfosetStreamReader& reader);
    void writeCurrentToken(const QXmlStreamReader& reader) override;
    bool hasError() const override;
    QString errorString() const;
    FastInfoset::ErrorCode error() const;
protected:
private:
    FastInfosetStreamWriterPrivate* d;
};

QTITAN_END_NAMESPACE

#endif //QTN_FASTINFOSET_STREAM_WRITER_H

