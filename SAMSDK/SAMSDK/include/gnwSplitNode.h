/* -*- mode: c++ -*- */
#ifndef gnwSplitNode_h
#define gnwSplitNode_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <gnwNode.h>

//
// SECTION: Forward declarations
//

//
// SECTION: Class definition
//

class gnwSplitNode : public gnwNode
{
public:
	gnwSplitNode(const int numConn = 2);
	~gnwSplitNode();

	void Connect(const gnwIdx connIdx,
		const int ordinalValue,
		gnwNode* node);
	void ClearConnections();

	gnwNode* GetConnect(const gnwIdx connIdx) { return next[connIdx]; }

	void SetNumConnections(const int numConn = 2);
	void CleanUpConnections();

	void DropOrdinal(const bool b = true) { dropOrdinal = b; }

	void Enable(const gnwPinSet&);
	void Flush();
	void Sync();

	void Begin(gnwGRPrimitiveEnum);
	void End();

	void Ordinal(gnwPin, int);
	void Cardinal(gnwPin, uint);
	void Bool(gnwPin, bool);
	void Color(gnwPin, const g3dColor&);
	void Normal(gnwPin, const g3dVector&);
	void Scalar(gnwPin, float);
	void Vector(gnwPin, const g3dVector&);
	void Tensor(gnwPin, const g3dTensor&);

	void Vertex(const g3dPoint&);

protected:

private:
	gnwNode** next; // 8, 1
	int* ordinalValue; // 16, 2
	int numConnect; // 24, 6
	int connectIndex; // 28, 7
	bool dropOrdinal; // 32

	// Hide These
	gnwSplitNode(const gnwSplitNode&);
	gnwSplitNode& operator=(const gnwSplitNode&);
	int operator==(const gnwSplitNode&) const;
	int operator!=(const gnwSplitNode&) const;
};

#endif // #ifdef gnwSplitNode_h