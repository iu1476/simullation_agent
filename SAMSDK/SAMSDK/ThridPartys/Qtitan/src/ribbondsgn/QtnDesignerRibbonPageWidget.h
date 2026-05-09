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

#ifndef QTN_RIBBONPAGE_DSGN_H
#define QTN_RIBBONPAGE_DSGN_H

#include <qglobal.h>

#if (QT_VERSION >= QT_VERSION_CHECK(5, 0, 0))
#include <QtUiPlugin/QDesignerCustomWidgetInterface>
#else
#include <QDesignerCustomWidgetInterface>
#endif
#include <QtDesigner/QDesignerFormWindowInterface>
#include <QDesignerContainerExtension>
#include <QExtensionFactory>

#include "QtnRibbonPage.h"

#include "QtitanDef.h"

QTITAN_BEGIN_NAMESPACE

class DesignerRibbonPageWidget : public QObject, public QDesignerCustomWidgetInterface
{
    Q_OBJECT
#if (QT_VERSION >= 0x050000)
    Q_INTERFACES(QDesignerCustomWidgetInterface)
#endif
public:
    explicit DesignerRibbonPageWidget(QObject* parent = 0);
    virtual ~DesignerRibbonPageWidget();
public:
    bool isContainer() const;
    bool isInitialized() const;
    QIcon icon() const;
    QString domXml() const;
    QString group() const;
    QString includeFile() const;
    QString name() const;
    QString toolTip() const;
    QString whatsThis() const;
    QWidget* createWidget(QWidget* parent);
    void initialize(QDesignerFormEditorInterface* core);
private Q_SLOTS:
    void titleChanged(const QString& title);
private:
    bool m_initialized;
    QDesignerFormEditorInterface* m_core;
};

/* DsgnRibbonPageContainer */
class DsgnRibbonPageContainer : public QObject, public QDesignerContainerExtension
{
    Q_OBJECT
        Q_INTERFACES(QDesignerContainerExtension)
public:
    DsgnRibbonPageContainer(RibbonPage* widget, QObject* parent);
public:
    virtual int count() const;
    virtual QWidget* widget(int index) const;

    virtual int currentIndex() const;
    virtual void setCurrentIndex(int index);

    virtual bool canAddWidget() const;
    virtual void addWidget(QWidget* widget);
    virtual void insertWidget(int index, QWidget* widget);
    virtual bool canRemove(int index) const;
    virtual void remove(int index);
private:
    RibbonPage* m_ribbonPage;
};

/* DsgnRibbonPageContainerFactory */
class DsgnRibbonPageContainerFactory : public QExtensionFactory
{
    Q_OBJECT
public:
    explicit DsgnRibbonPageContainerFactory(QExtensionManager* parent);
protected:
    virtual QObject* createExtension(QObject* object, const QString& iid, QObject* parent) const;
};

class DesignerRibbonPage : public RibbonPage
{
public:
    DesignerRibbonPage(QWidget* parent = Q_NULL);
};

QTITAN_END_NAMESPACE

#endif //QTN_RIBBONPAGE_DSGN_H
