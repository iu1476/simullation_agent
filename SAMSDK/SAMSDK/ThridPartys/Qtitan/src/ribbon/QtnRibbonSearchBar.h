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
#ifndef QTN_RIBBONSEARCHBAR_H
#define QTN_RIBBONSEARCHBAR_H

#include <QLineEdit>

#include "QtnRibbonBar.h"

QTITAN_BEGIN_NAMESPACE

class RibbonSearchBarPrivate;
class QTITAN_EXPORT RibbonSearchBar : public QLineEdit
{
    Q_OBJECT
public:
    RibbonSearchBar(RibbonBar* ribbonBar);
    ~RibbonSearchBar() override;
    QSize minimumSizeHint() const override;
    void setCompact(bool compact);
    const QIcon& icon() const;
    bool isHelpEnabled() const;
    void setHelpEnabled(bool enabled);
    const QList<QAction*>& suggestedActions() const;
    void addSuggestedAction(QAction* action);
    void removeSuggestedAction(QAction* action);
    int maxSearchItemCount() const;
    void setMaxSearchItemCount(int count);
protected Q_SLOTS:
    void animationFinished();
    void animationValueChanged(const QVariant&);
    void helpClicked();
public Q_SLOTS:
    void showPopup(const QString& text);
    void closePopup();
Q_SIGNALS:
    void showHelp(const QString& help);
protected:
    void mousePressEvent(QMouseEvent* event) override;
    void keyPressEvent(QKeyEvent*) override;
    void paintEvent(QPaintEvent* event) override;
    void focusInEvent(QFocusEvent* event) override;
    void focusOutEvent(QFocusEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
private:
    QTN_DECLARE_PRIVATE(RibbonSearchBar)
    Q_DISABLE_COPY(RibbonSearchBar)
};

QTITAN_END_NAMESPACE

#endif //QTN_RIBBONSEARCHBAR_H


