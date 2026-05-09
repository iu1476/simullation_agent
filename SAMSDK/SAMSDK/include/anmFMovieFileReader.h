/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: anmFMovieFileReader.h
// 
// Description:
//
//  This file contains the definition of the anmFMovieFileReader class.
//
// Author: Francisco Rosa
// 
// Creation date: July 02 1998
//


#ifndef anmFMovieFileReader_h
#define anmFMovieFileReader_h

//
// Includes
//

// begin local includes
#include <anmCEnums.h>

#include <QString>
#include <aioFILEfwd.h>

//
// Forward declarations
//

class anmFImage;
class anmFMovie;

//
// Class definition
//
class anmFMovieFileReader
{
public:
	anmFMovieFileReader();

	const QString& FileName() const { return fileName; }

	virtual ~anmFMovieFileReader();

	virtual anmFImage* ReadMovieFrame(int frameNumb, anmFMovie&, anmFImage* pFrameIn = 0) = 0;

	virtual bool LoadMovieFile(
		anmFMovie& movie,
		bool readAllFrames
	);

	virtual anmFMovieFileReader* CloneMovieFileReader(
		QString& newFileName) = 0;

	virtual bool IsFormat(
		QString& checkFileName) = 0;

	virtual anmCMovieCompletenessEnm FindFrameCompleteness(
		int frameNumb) = 0;

	float GetMovieFrameRate() { return movieFrameRate; }

	virtual int FrameOptions() = 0;

protected:

	short int Read_LSB_U16();

	int Read_LSB_U32();

	short int Read_MSB_U16();

	int Read_MSB_U32();

	// hidden methods...
	anmFMovieFileReader(QString& newFileName);

	virtual void ReadMovieInfo() = 0;

	// hidden movie members...
	QString  fileName;
	int movieWidth;
	int movieHeight;
	int totalFrameNumb;
	float movieFrameRate;
	FILE* readStream;
	anmFMovie* loadingMovie;

};

#endif  // #ifdef anmFMovieFileReader_h