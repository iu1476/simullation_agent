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
#ifndef QTITAN_RIBBONCONTAINER_DSGN_H
#define QTITAN_RIBBONCONTAINER_DSGN_H

#include <QtDesigner/QExtensionFactory>
#include <QtDesigner/QDesignerContainerExtension>

#include "QtitanDef.h"

class QExtensionManager;

QTITAN_BEGIN_NAMESPACE

class RibbonBar;
class RibbonPage;

class DsgnRibbonBarContainer: public QObject, public QDesignerContainerExtension
{
    Q_OBJECT
    Q_INTERFACES(QDesignerContainerExtension)
public:
    DsgnRibbonBarContainer(RibbonBar* widget, QObject* parent);
    virtual ~DsgnRibbonBarContainer();
public:
    virtual int count() const;
    virtual QWidget *widget(int index) const;

    virtual int currentIndex() const;
    virtual void setCurrentIndex(int index);

    virtual bool canAddWidget() const;
    virtual void addWidget(QWidget* widget);
    virtual void insertWidget(int index, QWidget* widget);
    virtual bool canRemove(int index) const;
    virtual void remove(int index);
private:
    RibbonBar* m_pRibbon;
};

class DsgnRibbonBarContainerFactory: public QExtensionFactory
{
    Q_OBJECT
public:
    DsgnRibbonBarContainerFactory(QExtensionManager* parent = Q_NULL);
protected:
    QObject* createExtension(QObject* object, const QString& iid, QObject* parent) const;
};

QTITAN_END_NAMESPACE

#endif // QTITAN_RIBBONCONTAINER_DSGN_H
