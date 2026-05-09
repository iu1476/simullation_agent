/****************************************************************************
**
** Qtitan Library by Developer Machines (Microsoft-Ribbon implementation for Qt.C++)
** 
** Copyright (c) 2009-2022 Developer Machines (https://www.devmachines.com)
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
#ifndef QTN_RIBBONBUTTON_PRIVATE_H
#define QTN_RIBBONBUTTON_PRIVATE_H

#include <QStyle>
#include <QToolButton>
#include <QStringList>

#include "QtitanDef.h"
#include "QtnRibbonButton.h"

QTITAN_BEGIN_NAMESPACE

class RibbonButtonPrivate : public QObject
{
public:
    QTN_DECLARE_PUBLIC(RibbonButton)
public:
    RibbonButtonPrivate();
protected:
    void resetWordWrap();
    QSize sizeWordWrap();
    bool m_wordWrap;
    bool m_largeIcon;
    bool m_simplifiedMode;
    int m_wrapIndex;
    QSize m_sizeHint;
    QSize m_sizeWordWrap;
    Qt::ToolButtonStyle m_saveButtonStyle;
    Qt::ToolButtonStyle m_simplifiedButtonStyle;
    Qt::ArrowType m_saveArrowType;
    QVector<int> m_wordIndexes;
};

QTITAN_END_NAMESPACE

#endif // QTN_RIBBONBUTTON_PRIVATE_H


