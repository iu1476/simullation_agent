/****************************************************************************
**
** Qtitan Library by Developer Machines (Charts and Diagrams for Qt.C++)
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

#ifndef QTN_CHARTDEF_H
#define QTN_CHARTDEF_H

#include "QPoint"
#include "QtitanDef.h"

QTITAN_BEGIN_NAMESPACE

#define QTN_VERSION_CHART_STR QTN_QUOTE(QTN_VERSION_CHART)
extern QTITAN_EXPORT const char* getChartVersion();

    class Chart;
    class QTITAN_EXPORT ChartHitInfo
    {
    public:
        enum HitInfoTest
        {
            HitNone = 0x0,
            HitChartArea = 0x2,
            HitAxis = 0x4,
            HitAxisGridLine = 0x8,
            HitLegend = 0x10,
            HitLegendEntry = 0x20,
            HitTitle = 0x40,
            HitAxisName = 0x80,
            HitView = 0x100,
            HitDataPoint = 0x200,
            HitDataLabel = 0x400,
            HitAxisScrollBar = 0x800,
            HitAxisThumb = 0x1000,
            HitAxisResizeBand = 0x2000,
            HitObject = 0x4000,
            HitAllAxisElements = HitAxis | HitAxisScrollBar | HitAxisThumb | HitAxisResizeBand | HitAxisName,
            HitAllElements = 0xFFFF,
        };

        ChartHitInfo()
        {
            m_index1 = -1;
            m_index2 = -1;
            m_hitInfo = ChartHitInfo::HitNone;
            m_chartObject = Q_NULL;
            m_mouseButton = Qt::NoButton;
        }

        ChartHitInfo(const ChartHitInfo& other)
        {
            m_index1 = other.m_index1;
            m_index2 = other.m_index2;
            m_hitInfo = other.m_hitInfo;
            m_chartObject = other.m_chartObject;
            m_mouseButton = other.m_mouseButton;
        }

        ChartHitInfo& operator=( const ChartHitInfo& other)
        {
            m_index1 = other.m_index1;
            m_index2 = other.m_index2;
            m_hitInfo = other.m_hitInfo;
            m_chartObject = other.m_chartObject;
            m_mouseButton = other.m_mouseButton;
            return *this;
        }
        HitInfoTest hitInfo() const { return m_hitInfo; }
        Chart* chartObject() const { return m_chartObject; }
        const QPoint& hitPoint() const { return m_ptHit; }
        Qt::MouseButton mouseButton() const { return m_mouseButton; };
        uint axisID1() const { return m_index1; }
        uint axisID2() const { return m_index2; }
        uint index() const { return m_index1; }
        uint pointIndex() const { return m_index2; }
    protected:
        HitInfoTest m_hitInfo;
        uint m_index1;
        uint m_index2;
        Chart* m_chartObject;
        QPoint m_ptHit;
        Qt::MouseButton m_mouseButton;
        friend class ChartPrivate;
        friend class Chart2DViewAxisItem;
        friend class ChartBarSeriesPointItem;
        friend class Chart2DViewItem;
        friend class ChartPieSeriesItem;
        friend class ChartLegendItem;
        friend class ChartPointSeriesPointItem;
        friend class ChartTitleItem;
        friend class Chart2DItem;
    };

QTITAN_END_NAMESPACE

#endif // QTN_CHARTDEF_H


