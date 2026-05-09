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
#ifndef QTN_RIBBONCONTROLS_H
#define QTN_RIBBONCONTROLS_H

#include <QWidget>
#include <QResizeEvent>
#include <QStyleOption>
#include <QLabel>
#include <QToolButton>
#include <QWidgetAction>
#include <QMenu>

#include "QtitanDef.h"

QTITAN_BEGIN_NAMESPACE

class RibbonControl;
class RibbonControlSizeDefinitionPrivate;
class QTITAN_EXPORT RibbonControlSizeDefinition : public QObject
{
    Q_OBJECT
public:
    enum GroupSize
    {
        GroupLarge = 0x01,
        GroupMedium = 0x02,
        GroupSmall = 0x04,
        GroupPopup = 0x08,
        GroupSimplified = 0x10,
        GroupSimplifiedOverflow = 0x20
    };
    Q_DECLARE_FLAGS(GroupSizes, GroupSize)

    enum ControlImageSize 
    {
        ImageNone,
        ImageLarge,
        ImageSmall
    };

public:
    explicit RibbonControlSizeDefinition(RibbonControl* parent, GroupSize size);
    virtual ~RibbonControlSizeDefinition();
public:
    ControlImageSize imageSize() const;
    void setImageSize(ControlImageSize size);

    bool isLabelVisible() const;
    void setLabelVisible(bool visible);

    bool isPopup() const;
    void setPopup(bool popup);

    int visualIndex() const;
    void setVisualIndex(int index);

    bool wordWrap() const;
    void setWordWrap(bool on);

    bool showSeparator() const;
    void setShowSeparator(bool showSeparator);

    bool isVisible() const;
    void setVisible(bool visible);

    bool isEnabled() const;
    void setEnabled(bool enabled);

    bool isStretchable() const;
    void setStretchable(bool stretchable);

    int minimumItemCount() const;
    void setMinimumItemCount(int count);

    int maximumItemCount() const;
    void setMaximumItemCount(int count);

private:
    QTN_DECLARE_PRIVATE(RibbonControlSizeDefinition)
    Q_DISABLE_COPY(RibbonControlSizeDefinition)
};

class RibbonGroup;
class RibbonControlPrivate;
/* RibbonControl */
class QTITAN_EXPORT RibbonControl : public QWidget
{
    Q_OBJECT
public:
    explicit RibbonControl(RibbonGroup* parent = Q_NULL);
    virtual ~RibbonControl();
public:
    RibbonGroup* parentGroup() const;
    QAction* defaultAction() const;
    void setDefaultAction(QAction* action);

    virtual bool adjustCurrentSize(bool expand);
    virtual void sizeChanged(RibbonControlSizeDefinition::GroupSize size);

    virtual void actionChanged();
    virtual void updateLayout();

    RibbonControlSizeDefinition::GroupSize currentSize() const;
    RibbonControlSizeDefinition* sizeDefinition(RibbonControlSizeDefinition::GroupSize size) const;
protected:
    virtual void paintEvent(QPaintEvent* event) override;
    virtual void setDirty();
public:
    static QSize getBoundedSizeHint(const QWidget* widget);
private:
    friend class RibbonGroup;
    friend class RibbonBarPrivate;
    QTN_DECLARE_PRIVATE(RibbonControl)
    Q_DISABLE_COPY(RibbonControl)
};

class RibbonWidgetControlPrivate;
/* RibbonWidgetControl */
class QTITAN_EXPORT RibbonWidgetControl : public RibbonControl
{
    Q_OBJECT
public:
    explicit RibbonWidgetControl(RibbonGroup* parent, bool ignoreActionSettings);
    virtual ~RibbonWidgetControl();
public:
    int margin() const;
    void setMargin(int margin);
    void setMargins(int left, int top, int right, int bottom);
public:
    virtual void sizeChanged(RibbonControlSizeDefinition::GroupSize size) override;
    virtual QSize sizeHint() const override;
protected:
    QWidget* contentWidget() const;
    void setContentWidget(QWidget* widget);
protected:
    virtual void childEvent(QChildEvent* event) override;
    virtual void paintEvent(QPaintEvent* event) override;
    virtual void resizeEvent(QResizeEvent* event) override;
private:
    friend class RibbonGroup;
    friend class RibbonGroupPrivate;
    QTN_DECLARE_PRIVATE(RibbonWidgetControl)
    Q_DISABLE_COPY(RibbonWidgetControl)
};

class RibbonColumnBreakControlPrivate;
class QTITAN_EXPORT RibbonColumnBreakControl : public RibbonWidgetControl
{
    Q_OBJECT
public:
    explicit RibbonColumnBreakControl(RibbonGroup* parent = Q_NULL);
    virtual ~RibbonColumnBreakControl();
public:
    Qt::Alignment alignmentText() const;
    void setAlignmentText(Qt::Alignment alignment);
public:
    virtual void sizeChanged(RibbonControlSizeDefinition::GroupSize size) override;
    virtual QSize sizeHint() const override;
protected:
    virtual void paintEvent(QPaintEvent* event) override;
private:
    QTN_DECLARE_PRIVATE(RibbonColumnBreakControl)
    Q_DISABLE_COPY(RibbonColumnBreakControl)
};

class QTITAN_EXPORT RibbonLabelControl : public RibbonWidgetControl
{
public: 
    explicit RibbonLabelControl(RibbonGroup* parent = Q_NULL);
    explicit RibbonLabelControl(const QString& text, RibbonGroup* parent = Q_NULL);
    virtual ~RibbonLabelControl();
public:
    QLabel* widget() const;
private:
    Q_DISABLE_COPY(RibbonLabelControl)
};

class RibbonToolBarControlPrivate;
/* RibbonToolBarControl */
class QTITAN_EXPORT RibbonToolBarControl : public RibbonControl
{
    Q_OBJECT
public:
    explicit RibbonToolBarControl(RibbonGroup* parent = Q_NULL);
    virtual ~RibbonToolBarControl();
public:
    void clear();
    QAction* addWidget(QWidget* widget);
    QAction* addWidget(const QIcon& icon, const QString& text, QWidget* widget);
    QAction* addMenu(const QIcon& icon, const QString& text, QMenu* menu, QToolButton::ToolButtonPopupMode mode = QToolButton::MenuButtonPopup);
    QAction* addAction(QAction* action, Qt::ToolButtonStyle style, QMenu* menu = Q_NULL, QToolButton::ToolButtonPopupMode mode = QToolButton::MenuButtonPopup);
    QAction* insertAction(QAction* before, QAction* action, Qt::ToolButtonStyle style, QMenu* menu = Q_NULL, QToolButton::ToolButtonPopupMode mode = QToolButton::MenuButtonPopup);
    QAction* addAction(const QString& text);
    QAction* addAction(const QIcon& icon, const QString& text);
    QAction* addAction(const QIcon& icon, const QString& text, Qt::ToolButtonStyle style, QMenu* menu = Q_NULL, QToolButton::ToolButtonPopupMode mode = QToolButton::MenuButtonPopup);
    QAction* addSeparator();
    QMenu* overflowMenu();
    bool isOverflowMenuIsEmpty() const;
    int margin() const;
    void setMargin(int margin);
    QWidget* widgetByAction(QAction* action);
    using QWidget::addAction;
    using QWidget::insertAction;
public:
    virtual void sizeChanged(RibbonControlSizeDefinition::GroupSize size) override;
    virtual bool adjustCurrentSize(bool expand) override;
    virtual void updateLayout() override;
    virtual QSize sizeHint() const override;
protected:
    int rowsCount();
    void setRowsCount(int count);
    virtual void setDirty() override;
protected:
    virtual void paintEvent(QPaintEvent* event) override;
    virtual void actionEvent(QActionEvent* event) override;
    virtual void changeEvent(QEvent* event) override;
private:
    QTN_DECLARE_PRIVATE(RibbonToolBarControl)
    Q_DISABLE_COPY(RibbonToolBarControl)
};

Q_DECLARE_OPERATORS_FOR_FLAGS(RibbonControlSizeDefinition::GroupSizes)


QTITAN_END_NAMESPACE


#endif // QTN_RIBBONCONTROLS_H


