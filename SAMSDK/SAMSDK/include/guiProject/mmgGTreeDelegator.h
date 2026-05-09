/* -*- mode: c++ -*- */
#ifndef mmgGTreeDelegator_h
#define mmgGTreeDelegator_h

//
// Begin Local Includes
//
#include <QObject>
#include <cowMap.h>

//
// Forward Declarations
//

class mmgGTreeDelegator;
class mmgGTargetStackNode;
class QTreeWidget;
class QString;

typedef mmgGTreeDelegator* mmgGTreeDelegatorP;
COWMAP_DECL(QString, mmgGTreeDelegatorP, mmgGTreeDelegatorMap);

//
// Class definition
//
class mmgGTreeDelegator : public QObject
{
    Q_OBJECT

public slots:
    int onDefault(QObject*, uint, void*);

public:
    mmgGTreeDelegator(QTreeWidget* tree);
    ~mmgGTreeDelegator();

    QTreeWidget* GetTree() const;
    QObject* GetTarget() const;
    uint GetSelector() const;

    void Retarget(QObject* tgt, uint sel);
    void Restore();

protected:
    mmgGTreeDelegator();

private:

    QTreeWidget* m_tree;
    QObject* m_target;
    uint      m_selector;
    QObject* m_oldTreeTarget;
    uint      m_oldTreeSelector;
    mmgGTargetStackNode* m_targetStack;
};

#endif  // #ifdef mmgG_TreeDelegator_h