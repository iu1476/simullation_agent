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

#ifndef QTN_GRID_FILTER_H
#define QTN_GRID_FILTER_H

#include <QVector>
#include <QSet>
#include <QVariant>
#include "QtnGridModelController.h"

#ifndef QTN_NOUSE_XML_MODULE
#include "QtnXML.h"
#endif
#include "QtnGridDef.h"

QTITAN_BEGIN_NAMESPACE

class GridFilterCondition;
class GridFilterValueCondition;
class GridFilterGroupCondition;
class GridFilter;
//class GridModelController;
//class GridPersistentRow;

class QTITAN_EXPORT GridFilterHistory: public QObject
{
    Q_OBJECT
public:
    explicit GridFilterHistory(GridFilter* filter);
    ~GridFilterHistory() override;
    GridFilter* filter() const;
    void addCondition(GridFilterGroupCondition* condition);
    GridFilterGroupCondition* getCondition(int index) const;
    void clear();
    int count() const;
    int currentIndex();
    void setCurrentIndex(int index);
#ifndef QTN_NOUSE_XML_MODULE
    bool saveToXML(IXmlStreamWriter* xmlwriter);
    bool loadFromXML(IXmlStreamReader* xmlreader);
#endif
Q_SIGNALS:
    void changed();
private:
    GridFilter* m_filter;
    QList<GridFilterGroupCondition *> m_conditions;
    int m_currentIndex;
};

class QTITAN_EXPORT GridFilter: public QObject
{
public:
    friend class GridFilterValueCondition;
    friend class GridFilterGroupCondition;
    friend class GridFilterHistory;
    friend class GridModelController;
    explicit GridFilter(GridModelController* controller);
    ~GridFilter() override;
    GridModelController* controller() const;
    GridFilterGroupCondition* condition() const;
    GridFilterHistory* history() const;
    void setHistoryEnabled(bool enabled);
    void setCondition(GridFilterGroupCondition* groupCondition, bool addToHistory = false);
    bool validateIndex(const QModelIndex& index);
    QString getName();
    void setName(const QString& name);
    bool isActive() const;
    void setActive(bool flag);
    void clear();
    QString getPresentation(GridFilterCondition* condition);
    int conditionCount();
    bool saveToFile(const QString& fileName);
    bool loadFromFile(const QString& fileName);
    bool saveToDevice(QIODevice* device);
    bool loadFromDevice(QIODevice* device);
#ifndef QTN_NOUSE_XML_MODULE
    bool saveToXML(IXmlStreamWriter* xmlwriter);
    bool loadFromXML(IXmlStreamReader* xmlreader);
#endif
    static void addFactory(const QString& name, GridFilterCondition* condition);
private:
#ifndef QTN_NOUSE_XML_MODULE
    bool saveDataToXML(IXmlStreamWriter* xmlwriter, bool saveHistory);
    bool loadDataFromXML(IXmlStreamReader* xmlreader);
#endif
    GridModelController* m_controller;
    GridFilterGroupCondition* m_condition;
    QString m_name;
    bool m_active;
    QSet<const GridFilterCondition *> m_brackets;
    GridFilterHistory* m_history;
    friend class GridFilterValueCondition;
    friend class GridViewBase;
};

class QTITAN_EXPORT GridFilterCondition
{
public:
    enum ValueOperator
    {
        FilterUndefined = -1,
        FilterEqual,
        FilterNotEqual,
        FilterLess,
        FilterLessEqual,
        FilterGreater,
        FilterGreaterEqual,
        FilterLike,
        FilterNotLike
    };

    enum GroupOperator
    {
        FilterGroupUndefined = -1,
        FilterOr,
        FilterAnd,
        FilterNot
    };

    explicit GridFilterCondition(GridFilter* filter = Q_NULL);
    virtual ~GridFilterCondition();
    GridFilterCondition(const GridFilterCondition &) { Q_ASSERT(false); }
    int typeId() const;
    GridFilter* filter() const;
    virtual void setFilter(GridFilter* filter);
    virtual bool isTrue(const QModelIndex& index) = 0;
    virtual GridFilterCondition* clone() const = 0;
    virtual QString createPresentation() const = 0;
    virtual int conditionCount() const = 0;
#ifndef QTN_NOUSE_XML_MODULE
    virtual bool saveToXML(IXmlStreamWriter *) { Q_ASSERT(false); return false; }
    virtual bool loadFromXML(IXmlStreamReader *) { Q_ASSERT(false); return false; }
#endif
protected:
    friend class GridFilter;
    GridFilter* m_filter;
    int m_typeId;
};

class QTITAN_EXPORT GridFilterValueCondition: public GridFilterCondition
{
public:
    typedef QSet<QVariant> ConditionValues;
    explicit GridFilterValueCondition(GridFilter* filter = Q_NULL);
    int modelColumn() const;
    void setModelColumn(int column);
    Qt::ItemDataRole modelRole() const;
    void setModelRole(Qt::ItemDataRole role);
    ValueOperator valueOperator() const;
    void setValueOperator(ValueOperator op);
    void addValue(const QVariant& v);
    void clearValues();
    const ConditionValues& values() const;
    bool isTrue(const QModelIndex& index) override;
    GridFilterCondition* clone() const override;
    QString createPresentation() const override;
    int conditionCount() const override;
#ifndef QTN_NOUSE_XML_MODULE
    bool saveToXML(IXmlStreamWriter* xmlwriter) override;
    bool loadFromXML(IXmlStreamReader* xmlreader) override;
#endif
    static QString xml_name;
private:
    int m_modelColumn;
    Qt::ItemDataRole m_role;
    ValueOperator m_op;
    ConditionValues m_values;
};

class QTITAN_EXPORT GridFilterGroupCondition: public GridFilterCondition
{
public:
    explicit GridFilterGroupCondition(GridFilter* filter = Q_NULL);
    ~GridFilterGroupCondition() override;
    void setFilter(GridFilter* filter) override;
    GroupOperator groupOperator() const;
    void setGroupOperator(GroupOperator op);
    GridFilterGroupCondition* addGroup(GroupOperator groupOperator = FilterAnd);
    GridFilterValueCondition* addValue(int modelColumn, Qt::ItemDataRole role,
                                        const QVariant& value, 
                                        ValueOperator valueOperator = FilterEqual);

    void addValue(GridFilterValueCondition* valueCondition);
    void addCondition(GridFilterCondition* condition);
    void removeCondition(int index);
    int count() const;
    GridFilterCondition* getCondition(int index) const;
    void clear();
    bool isTrue(const QModelIndex& index) override;
    GridFilterCondition* clone() const override;
    QString createPresentation() const override;
    int conditionCount() const override;
#ifndef QTN_NOUSE_XML_MODULE
    bool saveToXML(IXmlStreamWriter* xmlwriter)  override;
    bool loadFromXML(IXmlStreamReader* xmlreader) override;
#endif
    static QString xml_name;
private:
    struct Item
    {
        GridFilterCondition* c;
#if 0
        GroupOperator op; //Not used anymore
#endif
    };
    GroupOperator m_groupOperator;
    QList<GridFilterGroupCondition::Item> m_items;
};

#if 0
Q_DECLARE_METATYPE(GridFilterValueCondition)
Q_DECLARE_METATYPE(GridFilterGroupCondition)
#endif

QTITAN_END_NAMESPACE

#endif //QTN_GRID_FILTER_H
