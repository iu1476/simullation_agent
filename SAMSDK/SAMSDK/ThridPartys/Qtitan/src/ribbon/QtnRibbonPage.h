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
#ifndef QTN_RIBBONPAGE_H
#define QTN_RIBBONPAGE_H

#include <QWidget>
#include "QtnCommonStyle.h"
#include "QtnRibbonBar.h"
#include "QtitanDef.h"

QTITAN_BEGIN_NAMESPACE

class RibbonGroup;
class RibbonTab;
class RibbonPagePrivate;

class QTITAN_EXPORT RibbonPage : public QWidget
{
    Q_OBJECT
    Q_ENUMS(ContextColor)
    Q_PROPERTY(const QString& title READ title WRITE setTitle)
    Q_PROPERTY(const QString& contextTitle READ contextTitle WRITE setContextTitle)
    Q_PROPERTY(const QString& contextGroupName READ contextGroupName WRITE setContextGroupName)
    Q_PROPERTY(const QColor& contextColor READ contextColor WRITE setContextColor)
    Q_PROPERTY(int groupCount READ groupCount)
public:
    RibbonPage(QWidget* parent = Q_NULL);
#if 0
    RibbonPage(RibbonBar* ribbonBar, const QString& title);
#endif
    virtual ~RibbonPage();

	public slots:
	void addGroup(QWidget* widget);
public:
    RibbonBar* ribbonBar() const;
    bool isVisible() const;
    virtual void setVisible(bool visible);
    void addGroup(RibbonGroup* group);
    RibbonGroup* addGroup(const QString& title);
    RibbonGroup* addGroup(const QIcon& icon, const QString& title);
    void insertGroup(int index, RibbonGroup* group);
    RibbonGroup* insertGroup(int index, const QString& title);
    RibbonGroup* insertGroup(int index, const QIcon& icon, const QString& title);
    void removeGroup(RibbonGroup* group);
    void removeGroupByIndex(int index);
    void detachGroup(RibbonGroup* group);
    void detachGroupByIndex(int index);
    void clearGroups();
    QAction* defaultAction() const;
    int groupCount() const;
    RibbonGroup* group(int index) const;
    int groupIndex(RibbonGroup* group) const;
    const RibbonGroupList& groups() const;
    const QString& title() const;
    const QColor& contextColor() const;
    const QString& contextTitle() const;
    const QString& contextGroupName() const;
    void setContextColor(Qtitan::ContextColor color);
    void updateLayout();
public Q_SLOTS:
    void setTitle(const QString& title);
    void setContextColor(const QColor& color);
    void setContextTitle(const QString& title);
    void setContextGroupName(const QString& groupName);
Q_SIGNALS:
	void titleChanged(const QString& title);
	void addRibbonGroup(QWidget* group);		// 从ui文件载入RibbonGroup时发送信号，使界面设计器可对其管理
protected Q_SLOTS:
    void released();
    void actionTriggered(QAction* action);
public:
    virtual QSize sizeHint() const;
protected:
    virtual bool event(QEvent* event);
    virtual void paintEvent(QPaintEvent* event);
    virtual void changeEvent(QEvent* event);
    virtual void resizeEvent(QResizeEvent* event);
private:
    friend class RibbonBarPrivate;
    QTN_DECLARE_PRIVATE(RibbonPage)
    Q_DISABLE_COPY(RibbonPage)
};

QTITAN_END_NAMESPACE

#endif // QTN_RIBBONPAGE_H
