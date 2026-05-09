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
#ifndef QTN_RIBBONGALLERYPRIVATE_H
#define QTN_RIBBONGALLERYPRIVATE_H

#include <QRect>
#include <QVector>
#include <QVariant>
#include <QVariantAnimation>
#include <QToolButton>
#include <QIcon>

#include "QtitanDef.h"
#include "QtnRibbonGallery.h"

class QPainter;
class QScrollBar;
class QAction;

class QMenu;
class QToolButton;

QTITAN_BEGIN_NAMESPACE

class WidgetItemData
{
public:
    inline WidgetItemData() : role(-1) {}
    inline WidgetItemData(int r, QVariant v) : role(r), value(v) {}
    int role;
    QVariant value;
    inline bool operator==(const WidgetItemData &other) { return role == other.role && value == other.value; }
};

class RibbonGalleryItem;
class RibbonGalleryItemPrivate: public QObject
{
public:
    QTN_DECLARE_PUBLIC(RibbonGalleryItem)
public:
    explicit RibbonGalleryItemPrivate();
public:
    void init();
public:
    int m_index;
    QString m_descriptionText;
    RibbonGalleryGroup* m_items;
    bool m_separator : 1;
    bool m_enabled   : 1;
    bool m_visible   : 1;

    QVector<WidgetItemData> m_values;
};

class RibbonGalleryGroup;
/* RibbonGalleryGroupPrivate */
class RibbonGalleryGroupPrivate : public QObject
{
public:
    QTN_DECLARE_PUBLIC(RibbonGalleryGroup)
public:
    explicit RibbonGalleryGroupPrivate();
    virtual ~RibbonGalleryGroupPrivate();
public:
    void init();
    void updateIndexes(int start /*= 0*/);
    void itemsChanged();
    void redrawWidget();
    void clear();
    void checkedUpdated(RibbonGallery* gallery);
    void selectedUpdated(RibbonGallery* gallery);
public:
    QSize m_defaultSize;
    QVector<RibbonGalleryItem*> m_items;
    QList<QWidget*> m_viewWidgets;
};


class RibbonGallery;

class RibbonGalleryButton : public QToolButton
{
    Q_OBJECT
public:
    RibbonGalleryButton(QWidget* parent) : QToolButton(parent) {}
protected:
    virtual void paintEvent(QPaintEvent* event);
private:
    Q_DISABLE_COPY(RibbonGalleryButton)
};


class OfficePopupMenu;
class RibbonGalleryPrivate : public QObject
{
public:
    Q_OBJECT
    QTN_DECLARE_PUBLIC(RibbonGallery)
public:
    struct ItemRect
    {
        RibbonGalleryItem* item;
        QRect rect;
        bool beginRow;
    };
    explicit RibbonGalleryPrivate();
    virtual ~RibbonGalleryPrivate();
public:
    void init();
    void layoutItems();
    void layoutScrollBar();
    void setScrollBarValue();
    void setScrollBarPolicy(Qt::ScrollBarPolicy policy);
    Qt::ScrollBarPolicy scrollBarPolicy() const;
    QAction* setPopupMenu(OfficePopupMenu* popup);

    void drawGalleryItems(QPainter* painter, const QRegion& clip);
    bool isItemChecked(RibbonGalleryItem* pItem) const;
    bool isScrollButtonEnabled(bool buttonUp);
    int scrollWidth() const;
    void startAnimation(int scrollPos);
    int getLabelHeight() const;
    inline static RibbonGalleryPrivate* _get(RibbonGallery* gallery) {
        return &gallery->qtn_d();
    }
    int borderWidth() const;
    int verticalOffsetInt() const;
public Q_SLOTS:
    void setScrollPos(int nScrollPos);
    void actionTriggered(int action);
    void pressedScrollUp();
    void pressedScrollDown();
    void scrollValueChanged(const QVariant& value);
protected:
    virtual bool event(QEvent* event);
    virtual bool eventFilter(QObject* object, QEvent* event);
private:
    QToolButton* m_buttonScrollUp;
    QToolButton* m_buttonScrollDown;
    QToolButton* m_buttonPopup;
    OfficePopupMenu* m_menuBar;
    QVector<ItemRect> m_arrRects;
    QSize m_itemSize;
    QMargins m_itemMargins;
    int m_labelHeight;
    bool m_showBorders    : 1;
    bool m_showLabels     : 1;
    bool m_transparent    : 1; 
    bool m_pressed        : 1;
    bool m_autoWidth      : 1;
    bool m_scrollAnimated : 1;
    int m_totalHeight;
    int m_selected;
    QPoint m_ptPressed;
    int m_minimumColumnCount;
    int m_maximumColumnCount;
    int m_currentColumnCount;
    int m_currentRowCount;
    QVariantAnimation m_scrollAnimation;
    RibbonGalleryItem* m_checkedItem;
    RibbonGalleryGroup* m_items;

    friend class RibbonGalleryGroupPrivate;
private:
    Q_DISABLE_COPY(RibbonGalleryPrivate)
};

QTITAN_END_NAMESPACE

#endif // QTN_RIBBONGALLERYPRIVATE_H
