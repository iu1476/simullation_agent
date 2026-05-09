/****************************************************************************
**
** Qtitan Library by Developer Machines (Components for Qt.C++)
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

#ifndef QTN_COLORBUTTON_H
#define QTN_COLORBUTTON_H

#include <QPushButton>
#include <QPaintEvent>
#include <QComboBox>

#include "QtitanDef.h"

QTITAN_BEGIN_NAMESPACE

class QTITAN_BASE_EXPORT ColorButton : public QAbstractButton
{
    Q_OBJECT
public:
    explicit ColorButton(const QColor& color = Qt::darkGray, QWidget* parent = Q_NULL);
public:
    QSize sizeHint() const override;
public:
    const QColor& color() const;
    const QBrush& brush() const;
    void setToolTip(const QString &tip);
public Q_SLOTS:
    virtual void setColor(const QColor& color);
    virtual void setBrush(const QBrush& QBrush);
Q_SIGNALS:
    void colorChanged(const QColor& color);
protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void paintEvent(QPaintEvent* event) override;
#ifdef QTN_QT6
    void enterEvent(QEnterEvent* event) override;
#else
    void enterEvent(QEvent* event) override;
#endif
    void leaveEvent(QEvent* event) override;
private:
    QBrush m_brush;
    bool m_sunken;
private:
    Q_DISABLE_COPY(ColorButton)
};

class QTITAN_BASE_EXPORT ColorPickerButton : public ColorButton
{
    Q_OBJECT
public:
    explicit ColorPickerButton(const QColor & color = Qt::darkGray, QWidget* parent = Q_NULL);
    void setColor(const QColor& color) override;
Q_SIGNALS:
    void colorSelected(const QColor& color);
public Q_SLOTS:
    void selectColor();
protected:
    void paintEvent(QPaintEvent *event) override;
private:
};

class QTITAN_BASE_EXPORT TextLinkButton : public QAbstractButton
{
    Q_OBJECT
public:
    TextLinkButton(QWidget* parent);
    virtual ~TextLinkButton();
    void setTextColor(const QColor& color);
    virtual QSize sizeHint() const;
    void setWebStyle(bool webStyle);
protected:
    QString paintText() const;
    virtual void paintEvent(QPaintEvent* event);
    virtual bool event(QEvent* e);
private:
    bool m_webStyle;
};

class QTITAN_BASE_EXPORT TextLinkComboBox : public QComboBox
{
    Q_OBJECT
public:
    TextLinkComboBox(QWidget* parent);
    virtual ~TextLinkComboBox();
    void setTextColor(const QColor& color);
    void setUseQuotes(bool quotes);
    virtual void showPopup();
    QString paintText() const;
    virtual QSize sizeHint() const;
protected:
    virtual void paintEvent(QPaintEvent *event);
private:
    bool m_useQuotes;
};

QTITAN_END_NAMESPACE

#endif //QTN_COLORBUTTON_H


