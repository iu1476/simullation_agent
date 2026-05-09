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

#ifndef QTITAN_RIBBON_DSGN_H
#define QTITAN_RIBBON_DSGN_H

#include <QMenu>

#include <QDesignerFormEditorPluginInterface>
#include <QtDesigner/QDesignerFormEditorInterface>

#if (QT_VERSION >= QT_VERSION_CHECK(5, 0, 0))
#include <QtUiPlugin/QDesignerCustomWidgetInterface>
// #include <QtDesigner/QDesignerFormEditorPluginInterface>
// #include <QtDesigner/QDesignerFormEditorInterface>
#else
#include <QDesignerCustomWidgetInterface>
#endif
#include "QtitanDef.h"

class QDesignerCustomWidgetCollectionInterface;
QTITAN_BEGIN_NAMESPACE

class DesignerRibbonPlugin: public QObject, public QDesignerCustomWidgetCollectionInterface, 
    public QDesignerFormEditorPluginInterface
{
    Q_OBJECT
#if (QT_VERSION >= 0x050000)
    Q_INTERFACES(QDesignerCustomWidgetCollectionInterface)
//    Q_INTERFACES(QDesignerFormEditorPluginInterface)
    Q_PLUGIN_METADATA(IID "org.devmachines.Qt.QDesignerCustomWidgetCollectionInterface")
#endif
    Q_INTERFACES(QDesignerFormEditorPluginInterface)
public:
    DesignerRibbonPlugin(QObject* parent = 0);
    QList<QDesignerCustomWidgetInterface*> customWidgets() const override;
public:
    bool isInitialized() const override;
    void initialize(QDesignerFormEditorInterface* core) override;
    QAction* action() const override;
    QDesignerFormEditorInterface* core() const override;
private:
    QMenu* createStyleMenu();
    QList<QDesignerCustomWidgetInterface *> m_extensions;
    QPointer<QDesignerFormEditorInterface> m_core;
    bool m_initialized = false;
    QAction* m_action = Q_NULL;
    QString m_defaultStyleName;
private Q_SLOTS:
    void styleChanged(QAction* action);
    void setStyleByName(const QString& styleName);
private:
    Q_DISABLE_COPY(DesignerRibbonPlugin)
};

QTITAN_END_NAMESPACE

#endif //QTITAN_RIBBON_DSGN_H
