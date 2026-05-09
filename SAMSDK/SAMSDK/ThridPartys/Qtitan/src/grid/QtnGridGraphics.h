/****************************************************************************
**
** Qtitan Library by Developer Machines (DataGrid component for Qt.C++)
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

#ifndef QTN_GRID_GRAPHICS_H
#define QTN_GRID_GRAPHICS_H

#include <QSet>
#include <QBasicTimer> 
#include <QTime>
#include <QWidget>
#include <QStyle>
#include <QStyleOption>
#include <QPainter>
#include <QScrollBar>
#include <QMouseEvent>
#include <QGestureEvent>
#include <QGraphicsEffect>
#include <QTextDocument>
#include <QMimeData>

#if (QT_VERSION >= QT_VERSION_CHECK(5, 0, 0))
#include <QWindow>
#endif

#include "QtnGridDef.h"

QTITAN_BEGIN_NAMESPACE

class GraphicControl;
class GraphicPrimitive;
class ScrollableGraphicPrimitive;
class EmbedGraphicPrimitive;
class GridGraphicMask;
class Effects;

class QTITAN_EXPORT GridDragDropObject : public QObject
{
    Q_OBJECT
public:
    enum DragDropState
    {
        dragNone,
        dragPreparing,
        dragActive
    };
    friend class GraphicControl;
    GridDragDropObject(GraphicPrimitive* source);
    ~GridDragDropObject() override;
    bool getImmediateStart();
    void setImmediateStart(bool immediateStart);
    const QCursor& cursor() const;
    void setCursor(const QCursor& cursor);
    void setDefaultCursor();
    const QCursor& acceptedCursor() const;
    void setAcceptedCursor(const QCursor& cursor);
    void setDefaultAcceptedCursor();
    GridDragDropObject::DragDropState state() const;
    virtual bool initialize();
    virtual void beginEvent();
    virtual void moveEvent(const QPoint& pos);
    virtual void acceptEvent();
    virtual void endEvent();
    virtual void paintEvent(QPainter& painter);
    GraphicPrimitive* source() const;
    GraphicPrimitive* target() const;
    virtual bool isAccepted() const;
protected:
    void setTarget(GraphicPrimitive* target);
    void updateCursor(bool overrideCursor = true);
private:
    GridDragDropObject::DragDropState m_state;
    GraphicPrimitive* m_source;
    GraphicPrimitive* m_target;
    bool m_immediateStart;
    QCursor m_cursor;
    QCursor m_acceptedCursor;
};

class QTITAN_EXPORT GridNativeDragObject : public GridDragDropObject
{
    Q_OBJECT
public:
    GridNativeDragObject(GraphicControl* _control, GraphicPrimitive* source);
    QMimeData* mimeData() const;
    void setMimeData(QMimeData* data);
    Qt::DropActions supportedDropActions() const;
    void setSupportedDropActions(Qt::DropActions actions);
    Qt::DropAction defaultDropAction() const;
    void setDefaultDropAction(Qt::DropAction action);
    QObject* sourceObject() const;
    void setSourceObject(QObject* object);
    GraphicControl* control() const;
    void stopDragDrop();
private:
    GraphicControl* m_control;
    QMimeData* m_data;
    Qt::DropAction m_defaultDropAction;
    Qt::DropActions m_supportedDropActions;
    QObject* m_sourceObject;
};

class QTITAN_EXPORT GraphicControl: public QWidget
{
Q_OBJECT
public:
    friend class GraphicPrimitive;
    friend class ScrollableGraphicPrimitive;
    friend class GraphicPrimitiveScrollBar;
    friend class EmbedGraphicPrimitive;
    friend class GridNativeDragObject;
    GraphicControl(QWidget* parent);
    ~GraphicControl() override;
    GridDragDropObject* getDragDropObject() const;
    GridDragDropObject::DragDropState dragDropState() const;
    void updateLayout();
    GraphicPrimitive* rootPrimitive() const;
    void setFocusGP(GraphicPrimitive* gp, Qt::FocusReason reason = Qt::OtherFocusReason);
    GraphicPrimitive* focusedGP() const { return m_focusedGP; }
    void setPressedGP(GraphicPrimitive* gp);
    GraphicPrimitive* activeGP() const { return m_activeGP; }
    GraphicPrimitive* overGP() const { return m_overGP; }
    GraphicPrimitive* pressedGP() const { return m_pressedGP; }
    GraphicPrimitive* hitTest(const QPoint& point);
    void mouseOverUpdate(const QPoint& pos, bool forcePressGP);
    void geometryChanged();
    QVariant inputMethodQuery(Qt::InputMethodQuery) const override;
protected:
    void inputMethodEvent(QInputMethodEvent *) override;
    void paintEvent(QPaintEvent *) override;
    void resizeEvent(QResizeEvent *) override;
    void mouseMoveEvent(QMouseEvent *) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void mouseDoubleClickEvent(QMouseEvent *) override;
    void focusInEvent(QFocusEvent *) override;
    void focusOutEvent(QFocusEvent *) override;
    void hideEvent(QHideEvent *) override;
#if (QT_VERSION >= QT_VERSION_CHECK(6, 0, 0))
    void enterEvent(QEnterEvent* event) override;
#else
    void enterEvent(QEvent* event) override;
#endif
    void leaveEvent(QEvent *) override;
    void wheelEvent(QWheelEvent *) override;
    bool event(QEvent *) override;
    void keyPressEvent(QKeyEvent *) override;
    void keyReleaseEvent(QKeyEvent *) override;
    void dragEnterEvent(QDragEnterEvent *) override;
    void dragMoveEvent(QDragMoveEvent *) override;
    void dragLeaveEvent(QDragLeaveEvent *) override;
    void dropEvent(QDropEvent *) override;
    void contextMenuEvent(QContextMenuEvent* event) override;
protected:
    virtual bool gestureEvent(QGestureEvent* event); //No Qt overriding
    virtual void moveDragDropObject(const QPoint& pos, GridDragDropObject* object);
    virtual GridNativeDragObject* createNativeDragDropObject(const QPoint& pos);
    void deleteDragDropObject();
    Effects* effects() const;
    virtual bool isPaintLocked() const;
protected:
    void setRoot(GraphicPrimitive* root);        
    void setActiveGP(GraphicPrimitive* gp);
    void widgetFocusIn(QFocusEvent* e);
    void widgetFocusOut(QFocusEvent* e);

    GraphicPrimitive* m_overGP;
    GraphicPrimitive* m_pressedGP;
    GraphicPrimitive* m_activeGP;
    GraphicPrimitive* m_focusedGP;
    GraphicPrimitive* m_rootGP;
    GridDragDropObject* m_dragDropObject;
    bool m_nativeDragDrop;
private:
    void hideGPFocus(Qt::FocusReason reason);
    void doMouseMove(const QPoint& pos, QMouseEvent* e);
    void deleteGPNotify(GraphicPrimitive* gp);
    bool emulateMouseReleaseEvent(Qt::MouseButton button);
    QPoint m_dragStartPos;
    Effects* m_effects;
    QBasicTimer m_keyReleaseTimer;
#if (QT_VERSION >= QT_VERSION_CHECK(5, 0, 0))
    ulong m_mousePressTime;
    QPoint m_pressPos;
#endif
    QSet<EmbedGraphicPrimitive *> m_embedList;
private Q_SLOTS:
    void  slot_sceneChanged(const QList<QRectF> &region);
};

struct QtnPaintData
{
    GraphicPrimitive* gp;
    double opacity;
    int gx;
    int gy;
    QRegion clip;
};

class GridGraphicMask
{
public:
    GridGraphicMask(GraphicPrimitive* owner, const QRect& r);
    void clear() const;
    const QRect& rect() const;
    void setRect(const QRect& r);
protected:
private:
    GraphicPrimitive* m_owner;
    QRect m_rect;
};

class QTITAN_EXPORT GraphicPrimitive
{
public:
    struct FixedState
    {
        FixedState(bool fx, bool fy) { x = fx; y = fy; }
        bool x;
        bool y;
    };
    friend class GraphicControl;
    friend class ScrollableGraphicPrimitive;
    friend class GridGraphicMask;
    friend class GridDragDropObject;
    friend class TimeoutEffect;
    typedef QVector<GraphicPrimitive *> GraphicChildren;
    GraphicPrimitive(GraphicControl* control, GraphicPrimitive* parent = Q_NULL);
    GraphicPrimitive(GraphicPrimitive* parent);
    virtual ~GraphicPrimitive();
    GraphicControl* control() const;
    int id() const;
    void setId(int id);
    void setRect(const QRect& rect);
    void setLeft(int left);
    void setTop(int top);
    void setWidth(int width);
    void setHeight(int height);
    inline const QRect& rect() const { return m_rect; }
    inline int left() const { return m_rect.left(); }
    inline int right() const { return m_rect.right(); }
    inline int top() const { return m_rect.top(); }
    inline int bottom() const { return m_rect.bottom(); }
    inline int width() const { return m_rect.width(); }
    inline int height() const { return m_rect.height(); }
    inline QSize size() const { return m_rect.size(); }
    virtual QRect clipRect() const { return m_rect; }
    void setBorder(int width);
    void setBorder(int left, int right, int top, int bottom);
    void setBorderLeft(int left);
    virtual int borderLeft() const;
    void setBorderRight(int right);
    virtual int borderRight() const;
    void setBorderTop(int top);
    virtual int borderTop() const;
    void setBorderBottom(int bottom);
    virtual int borderBottom() const;
    QColor borderColor() const;
    void setBorderColor(const QColor & color);
    QBrush borderBrush() const;
    void setBorderBrush(const QBrush & brush);
    virtual const QPen& borderPen() const;
    void setBorderPen(const QPen& pen);
    bool isMouseOver() const;
    bool isMouseOverRecursive() const;
    inline bool isLeftButtonPressed() const { return m_isLeftButtonPressed; }
    inline bool isLeftButtonDblClicked() const { return m_isLeftButtonDblClicked; }
    bool visibility() const;
    void setVisibility(bool visible);
    void setOpacity(double value);
    double opacity() const;
    virtual QRect viewRect() const;
    bool isDragging() const;
    QRect boundedRect() const;
    virtual QCursor cursor() const;
    virtual bool hasCursor() const;
    void setCursor(const QCursor& cursor);

    void paint(QPainter* painter, int gx, int gy, int parentScrollX, int parentScrollY,
        double opacity, const QRegion& clipRegion);
    void print(QPainter& painter);
    GraphicPrimitive* parentGP() const;
    void setParentGP(GraphicPrimitive* parent);
    const GraphicChildren& childrenGP() const;
    QPoint mapViewportToSite(const QPoint& point) const;
    QPoint mapViewportFromSite(const QPoint& point) const;
    QPoint mapViewportToGlobal(const QPoint& point) const;
    QPoint mapViewportFromGlobal(const QPoint& point) const;
    QPoint mapToSite(const QPoint& point) const;
    QPoint mapFromSite(const QPoint& point) const;
    QPoint mapToGlobal(const QPoint& point) const;
    QPoint mapFromGlobal(const QPoint& point) const;
    GridGraphicMask& mask();
    bool transparent() const;
    void setTransparent(bool transparent);
    void raise();
    void lower();
    void update(const QRect& rect);
    void update();
    void repaint(const QRect& rect);
    void repaint();
    virtual void updateLayout();
    virtual bool scrollable() const;
    virtual bool embeded() const;
    bool childrenDrawable();
    void setChildrenDrawable(bool drawable);
    bool isUpdating() const;
    virtual QSize sizeHint() { return QSize(50, 10);  }
    bool visibleOnScreen() const;
    void setFocus();
    bool hasFocus() const;
    void setMasked(bool masked);
    bool isMasked() const;
protected:
    virtual void paintEvent(QPainter& painter);
    virtual void resizeEvent(const QRect& rect);
    virtual void wheelEvent(const QPoint& pos, QWheelEvent* e);
    /* focus events */
    virtual void focusInEvent(QFocusEvent* e);
    virtual void focusOutEvent(QFocusEvent* e);
    /* mouse events */
    virtual void mouseMoveEvent(const QPoint& pos, QMouseEvent* e);
    virtual void mousePressEvent(const QPoint& pos, QMouseEvent* e);
    virtual void mouseReleaseEvent(const QPoint& pos, QMouseEvent* e);
    virtual void mouseDoubleClickEvent(const QPoint& pos, QMouseEvent* e);
    virtual void mouseOverEvent(const QPoint& pos);
    virtual void mouseOutEvent();
    /* keyboard events */
    virtual void keyPressEvent(QKeyEvent* e);
    virtual void keyReleaseEvent(QKeyEvent* e);
    virtual void shortcutOverrideEvent(QKeyEvent* e);
    /* input method */
    virtual QVariant inputMethodQuery(Qt::InputMethodQuery) const;
    virtual void inputMethodEvent(QInputMethodEvent *);
    /* block events */
    virtual void windowBlockedEvent(QEvent* e);
    virtual void windowUnBlockedEvent(QEvent* e);
    /* drag and drop events and functions */
    virtual bool checkDragDropEvent(const QPoint& pos, GridDragDropObject* object);
    virtual void acceptDragDropEvent(const QPoint& pos, GridDragDropObject* object);
    virtual void endDragDropEvent();
    virtual void showContextMenuEvent(const QPoint& pos, QContextMenuEvent* e);
    virtual void toolTipEvent(const QPoint& pos, QHelpEvent* e);
    virtual void timeoutEvent();
protected:
    void init(GraphicControl* control, GraphicPrimitive* parent);
    GraphicPrimitive* hitTest(const QPoint& point, int gx, int gy, int parentScrollX, int parentScrollY, const QRect& parentRect);
    bool checkClickEvent(QMouseEvent* e, bool dblClick = false, Qt::MouseButton button = Qt::LeftButton);
    QRect translateToSiteRect(const QRect& rect) const;
    QRect translateFromSiteRect(const QRect& rect) const;
    bool isLayoutChanged() const;
    void layoutChanged();
    static void paintData(QPainter* painter, const QtnPaintData& pdata, bool locked);
    virtual void paintBorder(QPainter& painter);
    virtual GridDragDropObject* createDragDropObject(const QPoint& pos);
    Effects* effects() const { return control()->effects(); }
    GraphicControl* m_control;
    int m_id;
    QRect m_rect;
    QPen m_borderPen;
    int m_borderLeft;
    int m_borderRight;
    int m_borderTop;
    int m_borderBottom;
private:
    void deleteChildren();
    GraphicPrimitive* m_parentGP;
    GraphicChildren m_childrenGP;
    bool m_visible;
    double m_opacity;
    QCursor m_cursor;
    bool m_isLeftButtonPressed;
    bool m_isLeftButtonDblClicked;
    GridGraphicMask m_graphicMask;
    bool m_transparent;
    bool m_layoutChanged;
    FixedState m_fixedState;
    bool m_masked;
    bool m_childrenDrawable;
    bool m_isUpdating;
    bool m_hasCursor;
public:
    static void drawBorderPrimitive(QPainter& painter,
                                    QPen pen, 
                                    const QRect& rect,
                                    const QRect& clip,
                                    int borderLeft, int borderRight,
                                    int borderTop, int borderBottom);
};

class QTITAN_EXPORT ScrollableGraphicPrimitive : public GraphicPrimitive
{
public:
    enum ScrollOverflow
    {
        gsoNone,
        gsoVisible,
        gsoAuto
    };
    ScrollableGraphicPrimitive(GraphicPrimitive* parent);
    ScrollableGraphicPrimitive(GraphicControl* control);
    ~ScrollableGraphicPrimitive() override;
    QScrollBar* scrollVer2();
    QScrollBar* scrollHor2();
    virtual int scrollX() const;
    virtual int scrollY() const;
    void setScrollX(int x);
    void setScrollY(int y);
    inline ScrollOverflow overflowX() const { return m_overflowX; }
    inline ScrollOverflow overflowY() const { return m_overflowY; }
    void setOverflow(ScrollOverflow overflow);
    void setOverflowX(ScrollOverflow overflow);
    void setOverflowY(ScrollOverflow overflow);
    const QSize& viewSize() const;
    void setViewSize(const QSize& size);
    QRect viewRect() const override;
    QRect boundedRect() const;
    static void setFixedGPX(GraphicPrimitive* primitive, bool value);
    static void setFixedGPY(GraphicPrimitive* primitive, bool value);
    static bool isGPFixedX(const GraphicPrimitive* primitive);
    static bool isGPFixedY(const GraphicPrimitive* primitive);
    void updateLayout() override;
    bool scrollable() const override;
    virtual bool canScrollX() const;
    virtual bool canScrollY() const;
    virtual void updateScrollBars();
    QSize minBoundedSize();
    bool isUpdateOnScrolling() const;
    void setUpdateOnScrolling(bool updateOn);
    void setVerScrollBarVisible(bool visible);
    bool isVerScrollBarVisible() const;
    void setHorScrollBarVisible(bool visible);
    bool isHorScrollBarVisible() const;
protected:
    void setScrollBarsPosition();
    void initGP();
protected:
    void wheelEvent(const QPoint&, QWheelEvent *) override;
    virtual void scrollXEvent(int position);
    virtual void scrollYEvent(int position);
private:
    QScrollBar* m_scrollVer;
    QScrollBar* m_scrollHor;
    int m_scrollX;
    int m_scrollY;
    ScrollOverflow m_overflowX;
    ScrollOverflow m_overflowY;
    QSize m_viewSize;
    bool m_updateOnScrolling;
    bool m_verScrollBarVisible;
    bool m_horScrollBarVisible;
public:
    void scrollVerChanged(int value);
    void scrollHorChanged(int value);
    friend class GraphicControl;
};

class PaintBuffer
{
public:
    PaintBuffer();
    void setSize(const QSize& size);
    QPainter& begin();
    void end();
    const QImage& buffer() const;
    bool empty() const;
    void reset();
private:
    QImage m_buffer;
    QPainter m_painter;
    bool m_empty;
};

class EmbededWidget;
class EmbedGraphicPrimitive: public GraphicPrimitive
{
public:
    friend class GraphicControl;
    EmbedGraphicPrimitive(GraphicPrimitive* parent);
    ~EmbedGraphicPrimitive() override;
    void setWidget(QWidget* widget);
    QWidget* widget() const;
    QSize sizeHint() override;
    bool embeded() const override;
    void activateScene();
    void deactivateScene();
    void setMargins(int left, int top, int right, int bottom);
    void updateWidgetGeometry();
protected:
    void paintEvent(QPainter& painter) override;
    void resizeEvent(const QRect& rect) override;
    /* mouse events */
    void mouseMoveEvent(const QPoint& pos, QMouseEvent* e) override;
    void mousePressEvent(const QPoint& pos, QMouseEvent* e) override;
    void mouseReleaseEvent(const QPoint& pos, QMouseEvent* e) override;
    void mouseDoubleClickEvent(const QPoint& pos, QMouseEvent* e) override;
    void mouseOverEvent(const QPoint& pos) override;
    void mouseOutEvent() override;
    void wheelEvent(const QPoint&, QWheelEvent *) override;
    /* keyboard events */
    void keyPressEvent(QKeyEvent* e) override;
    void keyReleaseEvent(QKeyEvent* e) override;
    void shortcutOverrideEvent(QKeyEvent* e) override;
    /* input method */
    QVariant inputMethodQuery(Qt::InputMethodQuery) const override;
    void inputMethodEvent(QInputMethodEvent *) override;
    /* focus events */
    void focusInEvent(QFocusEvent *) override;
    void focusOutEvent(QFocusEvent *) override;
    void showContextMenuEvent(const QPoint& pos, QContextMenuEvent* event) override;
    QCursor cursor() const override;
    bool hasCursor() const override;
    QRect getWidgetGeometry() const;
    void setInputMethodEnabled(bool enabled);
private:
    EmbededWidget* m_embededWidget;
    QMargins m_margins;
public:
    void sceneChanged(const QList<QRectF> &region);
};

class GraphicPrimitiveScrollBar: public QScrollBar
{
    Q_OBJECT
public:
    friend class ScrollableGraphicPrimitive;
    GraphicPrimitiveScrollBar(Qt::Orientation, ScrollableGraphicPrimitive* primitive);
protected:
    void mouseMoveEvent(QMouseEvent *) override;
    void mousePressEvent(QMouseEvent *) override;
private:
    ScrollableGraphicPrimitive* m_primitive;
protected Q_SLOTS:
    void slot_valueChanged(int value);
};

extern void qtn_draw_text(QPainter& painter, const QString& text, const QRect& rect, int flags, bool transparent = true);
extern bool qtn_intersect_line(QLineF& line, const QRect& region);
extern void qtn_draw_line(QPainter& painter, const QLineF& line);
extern void qtn_draw_focus_frame(QPainter& painter, const QColor& color, const QRect& rect, QWidget* widget);
extern QColor qtn_qcolor_mix_rgb(const QColor& first, const QColor& second);
extern QColor qtn_qcolor_mix_cmy(const QColor& first, const QColor& second);

extern bool QTITAN_EXPORT qtn_qvariant_to_pixmap(const QVariant& v, QPixmap& pixmap);
extern QPixmap QTITAN_EXPORT qtn_variant_to_pixmap(const QVariant& v);
extern QVariant qtn_pixmap_to_qvariant(int typeId, const QPixmap& pixmap);

extern QPixmap qtn_apply_effect_to_pixmap(const QPixmap& pixmap, QGraphicsEffect *effect, double opacity = 1.0);
extern void qtn_QTextDocument_draw(QPainter& painter, QTextDocument* document, const QPalette& palette, const QRect& rect);


class EffectAbstract
{
    friend class Effects;
public:
    EffectAbstract(GraphicPrimitive* gp);
    virtual ~EffectAbstract();
    int duration() const;
    virtual void startEffect(int duration);
    virtual void execute() = 0;
    bool isActive() const;
    double nextFactor();
protected:
    Effects* m_owner;
    GraphicPrimitive* m_gp;
    int m_duration;
    bool m_active;
    QTime m_time;
};

class SmoothEffect: public EffectAbstract
{
public:
    SmoothEffect(GraphicPrimitive* gp);
    ~SmoothEffect() override;
    void execute() override;
    void startEffect(int duration) override;
    void setPaintBuffer(const QImage& buffer);
    void setPaintBufferSize(int width, int height);
    QSize paintBufferSize() const;
    void paintToCurrent(QPainter* painter, double& currentOpacity);
    void paintTo(QPainter* painter);
    QImage& paintBuffer();
private:
    QSize m_bufferSize;
    QImage m_paintBuffer;
};

class TimeoutEffect: public EffectAbstract
{
public:
    TimeoutEffect(GraphicPrimitive* gp);
    void execute() override;
};

typedef QHash<GraphicPrimitive *, EffectAbstract *> EffectHash;

class Effects: public QObject
{
public:
    friend class SmoothEffect;
    Effects(QWidget* control);
    ~Effects() override;
    void run(SmoothEffect* effect);
    void stop(SmoothEffect* effect);
    void run(TimeoutEffect* effect);
    void stop(TimeoutEffect* effect);
    void timeout(GraphicPrimitive* gp, int delay);
    SmoothEffect* findEffect(GraphicPrimitive* gp);
    void stopAnyEffects(GraphicPrimitive* gp);
protected:
    bool event(QEvent* e) override;
    void update(bool smooth);
private:
    QWidget* m_control;
    EffectHash m_smoothHash;
    EffectHash m_timeoutHash;
    QBasicTimer m_timer;
    QRegion m_dirty;
};

class EffectSettings
{
public:
    EffectSettings();
    virtual ~EffectSettings();
    void setStyleOption(const QStyleOptionHeader& option);
    const QStyleOptionHeader& styleOption() const;
    QSize textureSize() const;
    void setTexture(const QImage& texture);
    const QImage& texture() const;
private:
    QStyleOptionHeader m_opt;
    QImage m_texture;
};

#ifdef Q_OS_MACOS
void set_widget_mac_hook(EmbedGraphicPrimitive* gp, QWidget* w);
void unset_widget_mac_hook(EmbedGraphicPrimitive* gp, QWidget* w);
#endif

class CustomShadowEffect : public QGraphicsEffect
{
    Q_OBJECT
public:
    explicit CustomShadowEffect(QObject *parent = 0);

    void draw(QPainter* painter) override;
    QRectF boundingRectFor(const QRectF& rect) const override;

    inline void setDistance(qreal distance) { _distance = distance; updateBoundingRect(); }
    inline qreal distance() const { return _distance; }

    inline void setBlurRadius(qreal blurRadius) { _blurRadius = blurRadius; updateBoundingRect(); }
    inline qreal blurRadius() const { return _blurRadius; }

    inline void setColor(const QColor& color) { _color = color; }
    inline QColor color() const { return _color; }

private:
    qreal  _distance;
    qreal  _blurRadius;
    QColor _color;
};

QTITAN_END_NAMESPACE

#endif //QTN_GRID_GRAPHICS_H


