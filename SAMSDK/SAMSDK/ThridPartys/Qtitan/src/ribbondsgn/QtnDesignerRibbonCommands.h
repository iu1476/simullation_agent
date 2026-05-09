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

#ifndef QTITAN_COMMAND_DSGN_H
#define QTITAN_COMMAND_DSGN_H

#include <QUndoCommand>
#include <QtCore/QPointer>

#include "QtitanDef.h"
#include "QtnRibbonPage.h"
#include "QtnRibbonGroup.h"
#include "QtnRibbonStatusBar.h"

class QMainWindow;
class QDesignerFormWindowInterface;
class QDesignerFormEditorInterface;

QTITAN_BEGIN_NAMESPACE

extern const char* QtnRibbonDesignerMakeAsMenuBarCommand;
extern const char* QtnRibbonDesignerMakeAsStatusBarCommand;

class RibbonUndoCommand : public QUndoCommand
{
public:
    RibbonUndoCommand(const QString& description, QDesignerFormWindowInterface* formWindow)
        : QUndoCommand(description)
        , m_formWindow(formWindow)
    {
        Q_ASSERT(formWindow != Q_NULL);
    }

public:
    QDesignerFormWindowInterface *formWindow() const { return m_formWindow; }
    QDesignerFormEditorInterface *core() const;

private:
    QPointer<QDesignerFormWindowInterface> m_formWindow;
};

class CreateRibbonBarCommand : public RibbonUndoCommand
{
public:
    explicit CreateRibbonBarCommand(QDesignerFormWindowInterface *formWindow);
public:
    void init(QMainWindow* mainWindow);
    virtual void undo();
    virtual void redo();
private:
    void removeMenuBar();
    QPointer<QMainWindow> m_mainWindow;
    QPointer<RibbonBar> m_ribbonBar;
};

class CreateRibbonStatusBarCommand : public RibbonUndoCommand
{
public:
    explicit CreateRibbonStatusBarCommand(QDesignerFormWindowInterface* formWindow);
public:
    void init(QMainWindow* mainWindow);
    virtual void undo();
    virtual void redo();
private:
    void removeStatusBar();
    QPointer<QMainWindow> m_mainWindow;
    QPointer<RibbonStatusBar> m_ribbonStatusBar;
};

/* RibbonCommand */
class RibbonBarCommand : public RibbonUndoCommand
{
public:
    RibbonBarCommand(const QString& description, QDesignerFormWindowInterface* formWindow);
public:
    RibbonBar* ribbonBar() const { return m_ribbonBar; }
protected:
    QPointer<RibbonBar> m_ribbonBar;
};

class MakeAsMenuBarCommand : public RibbonBarCommand
{
public:
    explicit MakeAsMenuBarCommand(QDesignerFormWindowInterface* formWindow);
    void init(RibbonBar* ribbonBar);
    virtual void undo();
    virtual void redo();
private:
    QMainWindow* findMainWindow();
    QPointer<QWidget> m_oldParent;
    QRect m_oldGeometry;
};

class MakeAsStatusBarCommand : public RibbonUndoCommand
{
public:
    explicit MakeAsStatusBarCommand(QDesignerFormWindowInterface* formWindow);
    void init(RibbonStatusBar* statusBar);
    virtual void undo();
    virtual void redo();
private:
    QMainWindow* findMainWindow();
    QPointer<RibbonStatusBar> m_statusBar;
    QPointer<QWidget> m_oldParent;
    QRect m_oldGeometry;
};


/* AddRibbonPageCommand */
class AddRibbonPageCommand : public RibbonBarCommand
{
public:
    explicit AddRibbonPageCommand(QDesignerFormWindowInterface* formWindow);

public:
    void init(RibbonBar* ribbonBar, RibbonPage* page = Q_NULL);

    virtual void undo();
    virtual void redo();
protected:
    QPointer<RibbonPage> m_page;
};

/* DeleteRibbonPageCommand */
class DeleteRibbonPageCommand : public RibbonBarCommand
{
public:
    explicit DeleteRibbonPageCommand(QDesignerFormWindowInterface *formWindow);
    virtual ~DeleteRibbonPageCommand();
public:
    void init(RibbonBar* ribbonBar, RibbonPage* page);
public:
    virtual void redo();
    virtual void undo();
protected:
    QPointer<RibbonPage> m_page;
    int m_pageIndex;
};

/* AddRibbonGroupCommand */
class AddRibbonGroupCommand: public RibbonUndoCommand
{
public:
    explicit AddRibbonGroupCommand(QDesignerFormWindowInterface* formWindow);
public:
    void init(RibbonPage* ribbonPage, RibbonGroup* group = Q_NULL);
    virtual void undo();
    virtual void redo();
private:
    RibbonPage* m_ribbonPage;
    RibbonGroup* m_ribbonGroup;
};

/* AddRibbonGroupCommand */
class DeleteRibbonGroupCommand : public RibbonUndoCommand
{
public:
    explicit DeleteRibbonGroupCommand(QDesignerFormWindowInterface* formWindow);
    virtual ~DeleteRibbonGroupCommand();
public:
    void init(RibbonPage* ribbonPage, RibbonGroup* ribbonGroup);
    virtual void undo();
    virtual void redo();
private:
    RibbonPage* m_ribbonPage;
    RibbonGroup* m_ribbonGroup;
    int m_indexGroup;
};

/* DeleteStyleCommand */
class DeleteStyleCommand : public QUndoCommand
{
public:
    DeleteStyleCommand(QDesignerFormWindowInterface* formWindow);
public:
    void init(QWidget* widget);

    virtual void redo();
    virtual void undo();

private:
    QPointer<QWidget> m_widget;
    QPointer<QWidget> m_parentWidget;
    QDesignerFormWindowInterface* m_formWindow;
};

QTITAN_END_NAMESPACE

#endif //QTITAN_COMMAND_DSGN_H
