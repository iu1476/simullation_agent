/****************************************************************************
**
** Qtitan Library by Developer Machines (Office Style implementation for Qt.C++)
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
#ifndef ORIENT_FLATTENSTYLE_H
#define ORIENT_FLATTENSTYLE_H

#include <QPalette>

#include "QtnOfficeStyle.h"
#include "QtitanDef.h"

QTITAN_BEGIN_NAMESPACE

class OrientFlattenStylePrivate;
class QTITAN_EXPORT OrientFlattenStyle : public OfficeStyle
{
	Q_OBJECT
	Q_ENUMS(Theme)
	Q_PROPERTY(Theme theme READ theme WRITE setTheme)

public:
	enum Theme
	{
		Blue,
		White,
		DarkGray,
		Black,
	};
public:
	OrientFlattenStyle();
	virtual ~OrientFlattenStyle();
public:
	OrientFlattenStyle::Theme theme() const;
	void setTheme(OrientFlattenStyle::Theme theme);
public:
	virtual QRect subControlRect(QStyle::ComplexControl cc, const QStyleOptionComplex* opt, SubControl sc, const QWidget* w = QWIDGET_NULL) const;
	virtual QPixmap standardPixmap(QStyle::StandardPixmap sp, const QStyleOption* opt = QSTYLEOPTION_NULL, const QWidget* widget = QWIDGET_NULL) const;
	virtual QIcon standardIcon(QStyle::StandardPixmap standardIcon, const QStyleOption* opt = QSTYLEOPTION_NULL, const QWidget* widget = QWIDGET_NULL) const;
	virtual int styleHint(QStyle::StyleHint sh, const QStyleOption* opt = QSTYLEOPTION_NULL, const QWidget* w = QWIDGET_NULL, QStyleHintReturn* shret = Q_NULL) const;
	virtual QSize sizeFromContents(ContentsType ct, const QStyleOption* opt, const QSize& contentsSize, const QWidget* widget = QWIDGET_NULL) const;
private:
	QTN_DECLARE_EX_PRIVATE(OrientFlattenStyle)
	Q_DISABLE_COPY(OrientFlattenStyle)
};

QTITAN_END_NAMESPACE

#endif //ORIENT_FLATTENSTYLE_H

