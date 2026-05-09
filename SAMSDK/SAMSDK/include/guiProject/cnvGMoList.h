/* -*- mode: c++ -*- */
#ifndef cnvGMoList_h
#define cnvGMoList_h

#ifdef InterfacePragma
#pragma interface
#endif /*InterfacePragma*/

//
// Forward Declarations
//

class cnvGMoList;
class cnvGViewport;

//
// Includes
//

class cnvGMoList
{

public:

	// constructor/destructor
	cnvGMoList();

	~cnvGMoList();

	// posting manipulation methods

	void AddMO(cnvGViewport& mo);

	void RemoveMO(const cnvGViewport& mo);

	cnvGViewport* FindMO(int) const; //return mo given mo id

	cnvGViewport* GetNextMO(cnvGViewport* mo) const; //return next mo given mo *

	cnvGViewport* GetPrevMO(cnvGViewport* mo) const; //return previous mo given mo *

	int Depth()const; //returns number of mo's in list


	void Pop(); //remove Mo from begining of list


	cnvGViewport* Top()const; //return first mo in list

	void EmptyOut(); //remove all Mo's 


private:
	// explicitly not provided
	cnvGMoList(const cnvGMoList&);

	// explicitly not provided
	cnvGMoList& operator=(const cnvGMoList&);

	struct listNode
	{
		cnvGViewport* post; // 0, 0
		listNode* next; // 8, 1
		listNode* prev; // 16, 2
	};

private:
	
	listNode* top; // 0, 0
	listNode* bottom; // 8, 1
	int depth; // 16, 4

	// private utility method to find the node that contains specific MO
	//mo to be found returns ptr to node with mo 
	listNode* FindMO(const cnvGViewport&) const;

};

#endif /*cnvGMoList_h*/