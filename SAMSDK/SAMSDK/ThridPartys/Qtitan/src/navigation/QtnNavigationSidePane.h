/****************************************************************************
**
** Qtitan Library by Developer Machines (Navigation UI for Qt.C++)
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
#ifndef QTN_NAVIGATIONHELP_H
#define QTN_NAVIGATIONHELP_H

#include "QtnNavigationBar.h"
#include "QtnNavigationMenu.h"

QTITAN_BEGIN_NAMESPACE

class NavigationCloseButton : public QAbstractButton
{
public:
    NavigationCloseButton(QWidget* parent);
    virtual QSize sizeHint() const;
protected:
    virtual void paintEvent(QPaintEvent *e);
};

class QTITAN_EXPORT NavigationSidePane : public NavigationPane
{
    Q_OBJECT
public:
    explicit NavigationSidePane(NavigationBar* navigationBar);
    virtual ~NavigationSidePane();
    virtual QSize sizeHint() const;
    void setWidget(QWidget* widget);
    QWidget* widget() const;
    const QString& caption() const;
    void setCaption(const QString& caption);
    Qt::Alignment alignment() const;
    void setAlignment(const Qt::Alignment& alignment);
protected:
    virtual void paintEvent(QPaintEvent *event);
    virtual void resizeEvent(QResizeEvent *event);

    virtual void startShowAnimation();
    virtual void startHideAnimation();
    virtual void moveAnimationFinished();

    virtual void updateLayout();
private:
    QRect getContainerRect();
    NavigationCloseButton* m_closeButton;
    QWidget* m_container;
    QWidget* m_widget;
    Qt::Alignment m_alignment;
private Q_SLOTS:
    void closeClicked(bool checked);
};

QTITAN_END_NAMESPACE

#endif //QTN_NAVIGATIONHELP_H


