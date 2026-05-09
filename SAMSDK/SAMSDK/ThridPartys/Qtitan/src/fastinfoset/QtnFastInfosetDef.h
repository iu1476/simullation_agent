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

#ifndef QTN_FASTINFOSET_DEF_H
#define QTN_FASTINFOSET_DEF_H

#include <QString>
#include "QtitanDef.h"

#if 0
#define DEBUG_MEMORY_ENABLED
#endif

QTITAN_BEGIN_NAMESPACE

namespace FastInfoset
{
    enum EncodingAlgorithmId
    {
        AlgorithmNotUse = -1,
        AlgorithmHexadecimal = 0,
        AlgorithmBase64 = 1,
        AlgorithmShort = 2,
        AlgorithmInt = 3,
        AlgorithmLong = 4,
        AlgorithmBoolean = 5,
        AlgorithmFloat = 6,
        AlgorithmDouble = 7,
        AlgorithmUUID = 8,
        AlgorithmCDATA = 9
    };

    enum ErrorCode
    {
        FSINoError = 0,
        FSIMiscError,
        FSIIllegalArgumentError,
        FSINotImplementedError,
        FSINotSupportedError,
        FSIIllegalStateError,
        FSIEncodingAlgorithmError
    };
};

#define QTN_VERSION_FASTINFOSET_STR QTN_QUOTE(QTN_VERSION_FASTINFOSET)

extern QTITAN_FSI_EXPORT const char* getFastInfosetVersion();

QTITAN_END_NAMESPACE


#endif //QTN_FASTINFOSET_DEF_H

