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
#ifndef QTN_NAVIGATIONFRAME_H
#define QTN_NAVIGATIONFRAME_H

#include "QtnNavigationMenu.h"
#include "QtitanDef.h"

QTITAN_BEGIN_NAMESPACE

class QTITAN_EXPORT NavigationFrame : public QWidget
{
    Q_OBJECT
public:
    NavigationFrame(QWidget* parent);
    virtual ~NavigationFrame();
public:
    void clear();
    bool canBack() const;
    void back();
    bool canForward() const;
    void forward();
    void navigateTo(QWidget* page, Qtitan::TransitionMode transition = Qtitan::DrillIn);
    void navigateTo(QWidget* page, const QString& title, const QIcon& icon = QIcon(),
        Qtitan::TransitionMode transition = Qtitan::DrillIn);
    QWidget* page() const;
    QString title() const;
    QIcon icon() const;
    int historySize() const;
    void setHistorySize(int size);
    void removePage(QWidget* page);
Q_SIGNALS:
    void aboutToBeNavigated(QWidget* page, bool& cancel);
    void navigated(QWidget* page);
protected:
    virtual void updateLayout();
    void startAnimation(Qtitan::TransitionMode transition);
    void resizeEvent(QResizeEvent *event) override;
    void paintEvent(QPaintEvent* event) override;
private slots:
    void moveFinished();
    void opacityFinished();
    void moveValueChanged(const QVariant& value);
    void opacityValueChanged(const QVariant& value);
protected slots:
    virtual void pageDestroyed(QObject* obj);
protected:
    virtual bool navigateInternal(QWidget* page, const QString& title, const QIcon& icon, Qtitan::TransitionMode transition);
    void removePageInternal(QWidget* page, bool destroyed);
    void addToHistory(QWidget* page, const QString& title, const QIcon& icon, Qtitan::TransitionMode transition);
    void removeFromHistory(int index);
    Qtitan::TransitionMode pageTransition() const;
    int getHistoryIndex(QWidget* page) const;
    virtual QRect getPageRect() const;
    struct HistoryItem
    {
        QWidget* page;
        QString title;
        QIcon icon;
        Qtitan::TransitionMode transition;
    };
    QVector<HistoryItem> m_history;
    int m_historyIndex;
    int m_historySize;
    QVariantAnimation* m_moveAnimation;
    QVariantAnimation* m_opacityAnimation;
    NavigationOpacityWidget* m_opacityWidget;
    bool m_backAnimation;
};

QTITAN_END_NAMESPACE

#endif //QTN_NAVIGATIONFRAME_H

