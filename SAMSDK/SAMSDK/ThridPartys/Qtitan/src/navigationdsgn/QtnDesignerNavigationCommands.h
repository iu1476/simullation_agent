/****************************************************************************
**
** Qtitan Framework by Developer Machines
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
#ifndef QTN_NAVIGATIONCOMMANDS_DSGN_H
#define QTN_NAVIGATIONCOMMANDS_DSGN_H

#include <QPointer>
#include <QMainWindow>
#include <QUndoCommand>
#include <QDesignerFormWindowInterface>

#include <DevMachines/QtitanNavigationDesignUI>

QTITAN_BEGIN_NAMESPACE

extern const char* QtnNavigationDesignerMakeAsMenuBarCommand;

class NavigationUndoCommand : public QUndoCommand
{
public:
    NavigationUndoCommand(const QString& description, QDesignerFormWindowInterface* formWindow)
        : QUndoCommand(description)
        , m_formWindow(formWindow)
    {
        Q_ASSERT(formWindow != Q_NULL);
    }

public:
    QDesignerFormWindowInterface* formWindow() const { return m_formWindow; }
    QDesignerFormEditorInterface* core() const
    {
        if (QDesignerFormWindowInterface* fw = formWindow())
            return fw->core();
        return Q_NULL;
    }
private:
    QPointer<QDesignerFormWindowInterface> m_formWindow;
};

class NavigationBarCommand : public NavigationUndoCommand
{
public:
    NavigationBarCommand(const QString& description, QDesignerFormWindowInterface* formWindow);
public:
    NavigationBar* navigationBar() const { return m_navigationBar; }
protected:
    QPointer<NavigationBar> m_navigationBar;
};

class CreateNavigationBarCommand : public NavigationUndoCommand
{
public:
    explicit CreateNavigationBarCommand(QDesignerFormWindowInterface* formWindow);
public:
    void init(NavigationMainWindow* mainWindow);
    virtual void undo();
    virtual void redo();
private:
    void removeMenuBar();
    QPointer<NavigationMainWindow> m_mainWindow;
    QPointer<QWidget> m_navigationBar;
};

class NavigationBarMakeAsMenuBarCommand : public NavigationBarCommand
{
public:
    explicit NavigationBarMakeAsMenuBarCommand(QDesignerFormWindowInterface* formWindow);
    void init(NavigationBar* navigationBar);
    virtual void undo();
    virtual void redo();
private:
    NavigationMainWindow* findMainWindow();
    QPointer<QWidget> m_oldParent;
    QRect m_oldGeometry;
};


QTITAN_END_NAMESPACE

#endif // QTN_NAVIGATIONCOMMANDS_DSGN_H
