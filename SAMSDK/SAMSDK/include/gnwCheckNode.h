/* -*- mode: c++ -*- */
#ifndef gnwCheckNode_h
#define gnwCheckNode_h

//
// SECTION: Global includes
//

//
// Begin local includes

//
#include <gnwAssembler.h>

#include <gnwSocket.h>
#include <gnwTypes.h>

#include <g3dColor.h>


//
// Forward declarations
//

//
// Class definition
//

class gnwCheckNode : public gnwAssembler
{
public:

	gnwCheckNode();
	~gnwCheckNode();

	//////////////////////////////

	enum gnwNextEnm 
	{
		gnw_PassThru = 0,
		gnw_Render
	};

	void Connect(const gnwNextEnm enm, gnwNode* node);

	//////////////////////////
	// Settings
	void SetNotSuppliedColor(const g3dColor& c) { notSuppliedColor = c; }
	void SetNonSensicalColor(const g3dColor& c) { nonSensicalColor = c; }
	void SetInsigRangeColor(const g3dColor& c) { insigRangeColor = c; }
	void SetInsigRange(bool val) { insigRange = val; }
	void SetCheckPin(const gnwPin pin, const gnwDataStreamEnum stream);


	//////////////////////////
	// Modes
	void Check(bool b = true) { check = b; }
	void Display(bool b = true) { display = b; }

	void Enable(const gnwPinSet& ps);
	gnwSocket Compact();
	void Flush();
	void Sync();

protected:

	void Process(gnwGRPrimitiveEnum);

private:

	gnwNode* passThruNext; // 8176, 2022
	gnwNode* renderNext; // 8184, 2023
	g3dColor notSuppliedColor; // 8192, 2048; 8196, 2049; 8200, 2050; 8204, 2051
	g3dColor nonSensicalColor; // 8208, 2052; 8212, 2053; 8216, 2054; 8220, 2055
	g3dColor insigRangeColor; // 8224, 2056; 8228, 2057; 8232, 2058; 8236, 2059

	gnwDataStreamEnum checkStream; // 8240, 2060
	gnwPin checkPin; // 8244, 2061

	bool check; // 8248
	bool display; // 8249
	bool notSupplied; // 8250
	bool nonSensical; // 8251
	bool insigRange; // 8252

	gnwPinSet psIn; // 8256
	gnwPinSet passThruPsOut; // 8476
	gnwPinSet renderPsOut; // 8696
	gnwSocket passThruSocket; // 8920
	gnwSocket renderSocket; // 9008

	///////////////////
	// Processing utils
	bool CheckVertex(int vertexIndex);
	void Draw(
		const gnwGRPrimitiveEnum primType,
		const int numVertex);
};

#endif // #ifdef gnwCheckNode_h