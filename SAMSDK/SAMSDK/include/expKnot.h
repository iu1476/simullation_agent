/* -*- mode: c++ -*- */
#ifndef expKnot_h
#define expKnot_h

//
// Begin local includes
//
#include <expEnums.h>
#include <QString>

//
// SECTION: Forward declarations
//
class expGround;
class expLeaf;
class expLeafState;

//
// SECTION: Class definition
//

class expKnot
{
	friend class expExpTree;

public:
	virtual ~expKnot();

	bool operator==(const expKnot& rhs);
	bool operator!=(const expKnot& rhs);

	// Needed for copying of expression trees
	expKnot* Copy() const;

	expKnot* Next()   const { return next; }
	expKnot* Previous() const { return prev; }
	expActionEnm Action()  const { return action; }
	expLeaf* Leaf()   const { return right; }

	// Specify the next knot in the tree.
	void Connect(expKnot* next);

	// Remove this knot from the tree and reconnect.
	void Disconnect(expKnot* previous);

	// Process knot
	void Process(expLeafState* leafState);

	QString Print() const;

	void SetNextKnot(expKnot* newNext) { next = newNext; }
	void SetPreviousKnot(expKnot* newPrev) { prev = newPrev; }

	bool CheckNameValidity(const QString&) const;

	bool IsChangeable() const;
	bool IsDefault() const;
	bool HasDatumLeaf() const;
	bool HasRefPtLeaf() const;
	bool HasElemLeaf()const;
	bool HasGeomLeaf()const;
	bool Update(double current_timestamp, bool allow_update);
	bool UpdateForCsys(const QString& name);
	bool StatusChanged(double current_timestamp);

protected:
	expKnot(expKnot* prev,
		const expLeaf* right,
		expActionEnm action);

	// Used to initialize an expression tree. Sets the prev to Ground.
	expKnot(const expLeaf* right);

	expKnot* prev; // 0
	expKnot* next; // 8, 1
	expLeaf* right; // 16, 2

	expActionEnm action; // 24, 6

private:
	// Terminator for tree. Implementation is in expinitialize.
	static expGround* Ground();

	expKnot(const expKnot&);
	const expKnot& operator=(const expKnot& knot);
};

#endif // #ifndef expKnot_h