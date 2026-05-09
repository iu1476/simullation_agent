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

#ifndef QTN_FASTINFOSET_EXCEPTION_H
#define QTN_FASTINFOSET_EXCEPTION_H

#include <QString>
#include <QException>
#include "QtnFastInfosetDef.h"

QTITAN_BEGIN_NAMESPACE

class FastInfosetException: public QException
{    
public:
    FastInfosetException(FastInfoset::ErrorCode code, const QString& message)
        : QException(),  m_code(code), m_message(message) {
    }
    FastInfosetException(const FastInfosetException& e)
        : QException(), m_code(e.code()), m_message(e.message()) {
    }
    FastInfoset::ErrorCode code() const {
        return m_code;
    }
    const QString& message() const {
        return m_message;
    }
    QException* clone() const override {
        return new FastInfosetException(code(), message());
    }
private:
    FastInfoset::ErrorCode m_code;
    QString m_message;
};

class FastInfosetMiscError: public FastInfosetException
{
public:
    FastInfosetMiscError(const QString& message)
        : FastInfosetException(FastInfoset::FSIMiscError, message)
    {
    }
    FastInfosetMiscError(const FastInfosetMiscError& e)
        : FastInfosetException(e)
    {
    }
};

class FastInfosetIllegalArgumentError: public FastInfosetException
{    
public:
    FastInfosetIllegalArgumentError(const QString& message)
        : FastInfosetException(FastInfoset::FSIIllegalArgumentError, message)
    {
    }
    FastInfosetIllegalArgumentError(const FastInfosetIllegalArgumentError& e)
        : FastInfosetException(e)
    {
    }
};

class FastInfosetNotImplementedError: public FastInfosetException
{    
public:
    FastInfosetNotImplementedError()
        : FastInfosetException(FastInfoset::FSINotImplementedError, QLatin1String("Operation is not implemented."))
    {
    }
    FastInfosetNotImplementedError(const FastInfosetNotImplementedError& e)
        : FastInfosetException(e)
    {
    }
};

class FastInfosetNotSupportedError: public FastInfosetException
{    
public:
    FastInfosetNotSupportedError(const QString& message)
        : FastInfosetException(FastInfoset::FSINotSupportedError, message)
    {
    }
    FastInfosetNotSupportedError(const FastInfosetNotSupportedError& e)
        : FastInfosetException(e)
    {
    }
};

class FastInfosetIllegalStateError: public FastInfosetException
{    
public:
    FastInfosetIllegalStateError(const QString& message)
        : FastInfosetException(FastInfoset::FSIIllegalStateError, message)
    {
    }
    FastInfosetIllegalStateError(const FastInfosetIllegalStateError& e)
        : FastInfosetException(e)
    {
    }
};

class FastInfosetEncodingAlgorithmError: public FastInfosetException
{    
public:
    FastInfosetEncodingAlgorithmError(const QString& message)
        : FastInfosetException(FastInfoset::FSIEncodingAlgorithmError, message)
    {
    }
    FastInfosetEncodingAlgorithmError(const FastInfosetEncodingAlgorithmError& e)
        : FastInfosetException(e)
    {
    }
};

QTITAN_END_NAMESPACE

#endif //QTN_FASTINFOSET_EXCEPTION_H
