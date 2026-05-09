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
#ifndef QTN_NAVIGATIONTABBAR_H
#define QTN_NAVIGATIONTABBAR_H

#include "QtnAbstractTabBar.h"
#include <QtitanDef.h>

QTITAN_BEGIN_NAMESPACE

/* NavigationEdgeButton */
class NavigationEdgeButton : public QToolButton
{
public:
    enum TypeButton
    {
        None,
        Add,
        Expand,
        Collapse
    };
public:
    NavigationEdgeButton(AbstractTabBar* abstractTabBar, TypeButton type = None)
        : QToolButton(abstractTabBar)
        , m_abstractTabBar(abstractTabBar)
        , m_typeButton(type)
    {
//        setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
        m_addIcon = QIcon(SegoeMDL2Font::pixmap(SegoeMDL2Font::Add, QSize(22, 22)));
        m_thumbnailsHideIcon = QIcon(SegoeMDL2Font::pixmap(SegoeMDL2Font::ChevronUpMed, QSize(22, 22)));
        m_thumbnailsShowIcon = QIcon(SegoeMDL2Font::pixmap(SegoeMDL2Font::ChevronDownMed, QSize(22, 22)));
    }
    inline TypeButton typeButton() const { return m_typeButton; }
    inline void setTypeButton(TypeButton type)
    {
        if (m_typeButton != type)
        {
            m_typeButton = type;
            update();
        }
    }
public:
    QSize sizeHint() const override
    {
        Q_ASSERT(m_abstractTabBar != Q_NULL);
        QStyleOption opt; opt.initFrom(m_abstractTabBar);

        StyleOptionTab optTab;
        int vframe = style()->pixelMetric(QStyle::PM_TabBarTabVSpace, &optTab, m_abstractTabBar);
        const QFontMetrics fm = m_abstractTabBar->fontMetrics();
        int height = fm.height() + vframe;

        int scrollButtonWidth = style()->pixelMetric(QStyle::PM_TabBarScrollButtonWidth, &opt, m_abstractTabBar) * 2;
        int scrollButtonHeight = height;//scrollButtonWidth;
        return QSize(scrollButtonWidth, scrollButtonHeight);

    }
    virtual QSize minimumSizeHint() const
    { return sizeHint(); }
protected:
    virtual void paintEvent(QPaintEvent* event)
    {
        Q_UNUSED(event);
        QPainter p(this);
        QStyleOptionToolButton opt;
        initStyleOption(&opt);
        opt.palette.setBrush(QPalette::Button, opt.palette.base());

        opt.iconSize = QSize(22, 22);
        if (m_typeButton == Add)
            opt.icon = m_addIcon;
        else if (m_typeButton == NavigationEdgeButton::Collapse)
            opt.icon = m_thumbnailsHideIcon;
        else if (m_typeButton == NavigationEdgeButton::Expand)
            opt.icon = m_thumbnailsShowIcon;
        if (m_typeButton != None)
            style()->drawComplexControl(QStyle::CC_ToolButton, &opt, &p, this);
    }
protected:
    AbstractTabBar* m_abstractTabBar;
    TypeButton m_typeButton;
    QIcon m_addIcon;
    QIcon m_thumbnailsHideIcon;
    QIcon m_thumbnailsShowIcon;
};

class NavigationTabBar : public AbstractTabBar
{
    Q_OBJECT
public:
    explicit NavigationTabBar(QWidget* parent = Q_NULL);
    virtual ~NavigationTabBar();
    int getPageIndex(QWidget* page) const;
    void setAddPageButtonVisible(bool visible);
    bool isAddPageButtonVisible() const;
    void setExpandButtonVisible(bool visible);
    bool isExpandButtonVisible() const;
    bool isExpanded() const;
    void setExpanded(bool expanded);
    QSize sizeHint() const override;
Q_SIGNALS:
    void expanded(bool show);
    void pageRequested();
protected Q_SLOTS:
    void addPageButtonClicked();
    void expandButtonClicked();
protected:
    void initialize();
    AbstractTab* createTab(const QIcon& icon, const QString& text, QObject* object) override;
    void paintTabBarFrame(QPainter* painter, QStyleOptionTabBarBase* optTabBase) override;
protected:
    bool m_expanded;
private:
    NavigationEdgeButton* m_addButton;
    NavigationEdgeButton* m_expandButton;
private:
    friend class NavigationTab;
    Q_DISABLE_COPY(NavigationTabBar)
};

class NavigationTab : public AbstractTab
{
    Q_OBJECT
public:
    NavigationTab(NavigationTabBar* bar, const QIcon& icon, const QString& txt)
        : AbstractTab(bar, icon, txt) {}
    NavigationTabBar* tabBar() const;
    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;
    virtual void initBasicStyleOption(StyleOptionTab* option) const;
    const QPixmap& previewPixmap() const;
protected:
    void mousePressEvent(QMouseEvent* event) override;
private:
    QPixmap m_previewPixmap;
private:
    Q_DISABLE_COPY(NavigationTab)
};


QTITAN_END_NAMESPACE

#endif // QTN_NAVIGATIONTABBAR_H
