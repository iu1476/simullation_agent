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

#ifndef QTN_FASTINFOSET_STREAM_READER_H
#define QTN_FASTINFOSET_STREAM_READER_H


#include <QIODevice>   
#include <QXmlStreamNamespaceDeclarations>
#include <QXmlStreamNotationDeclarations>
#include <QXmlStreamEntityDeclarations>

#include "QtnFastInfosetDef.h"
#include "QtnXML.h"

QTITAN_BEGIN_NAMESPACE

class FastInfosetStreamReaderPrivate;

class QTITAN_FSI_EXPORT FastInfosetStreamReader: public IXmlStreamReader
{
    Q_OBJECT
public:
    explicit FastInfosetStreamReader(QObject* parent = Q_NULL);
    explicit FastInfosetStreamReader(const QString& fileName, QObject* parent = Q_NULL);
    explicit FastInfosetStreamReader(QIODevice* device, QObject* parent = Q_NULL);
    virtual ~FastInfosetStreamReader();
    void setDevice(QIODevice *device) override;
    QIODevice *device() const override;
    void clear() override;
    void setNamespaceProcessing(bool) override;
    bool namespaceProcessing() const override;
    QXmlStreamReader::TokenType readNext() override;
    bool atEnd() const override;
    void skipCurrentElement() override;
    bool readNextStartElement() override;
    QXmlStreamReader::TokenType tokenType() const override;
    QString tokenString() const override;
    bool isStartDocument() const;
    bool isEndDocument() const;
    bool isStartElement() const;
    bool isEndElement() const;
    bool isCharacters() const;
    bool isComment() const;
    bool isDTD() const;
    bool isEntityReference() const;
    bool isProcessingInstruction() const;
    bool isWhitespace() const override;
    bool isCDATA() const override;
    bool isStandaloneDocument() const override;
    QStringSubset name() const override;
    QStringSubset namespaceUri() const override;
    QStringSubset qualifiedName() const override;
    QStringSubset prefix() const override;
    QStringSubset processingInstructionTarget() const override;
    QStringSubset processingInstructionData() const override;
    QStringSubset text() const override;
    QXmlStreamNamespaceDeclarations namespaceDeclarations() const override;
    QXmlStreamNotationDeclarations notationDeclarations() const override;
    QXmlStreamEntityDeclarations entityDeclarations() const override;
    QStringSubset documentVersion() const override;
    QStringSubset documentEncoding() const override;
    qint64 lineNumber() const override;
    qint64 columnNumber() const override;
    qint64 characterOffset() const override;
    QXmlStreamAttributes attributes() const override;
    QStringSubset dtdName() const override;
    QStringSubset dtdPublicId() const override;
    QStringSubset dtdSystemId() const override;
    int entityExpansionLimit() const override;
    void setEntityExpansionLimit(int limit) override;
    bool hasError() const override;
    QString errorString() const override;
    FastInfoset::ErrorCode error() const;
private:
    FastInfosetStreamReaderPrivate* d;
};

QTITAN_END_NAMESPACE

#endif //QTN_FASTINFOSET_STREAM_READER_H

