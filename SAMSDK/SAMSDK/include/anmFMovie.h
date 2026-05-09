/* -*- mode: c++ -*- */
#ifndef anmFMovie_h
#define anmFMovie_h

//
// Includes
//

// begin local includes

#include <QString>
#include <cowListInt.h>
#include <medMovie.h>
#include <anmCSymConst.h>
#include <sesCPrintCmdKeyword.h>
#include <anmFMovieFileReader.h>

//
// Forward declarations
//

class anmFImage;
class anmFMovieFileWriter;

//
// Class definition
//

typedef anmFImage* anmFImagePtr;
COWLIST_ITER_DECL(anmFImagePtr, anmFImageList);


class anmFMovie : public medMovie
{
public:
	anmFMovie(const QString& newMovieName);

	anmFMovie(
		const QString& newMovieName,
		anmFMovieFileReader* newMovieReader,
		bool readAllFrames
	);

	~anmFMovie();

	const QString& GetName() const { return msName; }
	void Rename(const QString& newName) { msName = newName; }

	void GetFileName(QString& str) const
	{
		if (mpReader) str.append(mpReader->FileName());
	}

	sesCMovieFormatEnm GetFormat() { return meFormat; }
	bool SetFormat(sesCMovieFormatEnm, anmFMovieFileWriter*);

	bool AppendFrame(anmFImage* pFrame);

	int FrameNumb() { return mframeList.Length(); }

	anmFImage* GetMovieFrame(int frameNumb);

	//Set Current frame
	bool SetMovieFrame(int frameNumb);

	//Set Current frame using time value
	bool SetMovieFrame(float time);

	//Set Current frame using timeLine frame number value
	bool SetMovieTimeLineFrame(int frameNumb);

	//Get Current frame
	anmFImage* GetCurrentFrame();

	anmFImage* GetPreviewFrame(int frameNumb, anmFImage*, bool& isCached);

	void AppendMovieFrame(anmFImage* frame);

	void SaveMovie2File(anmFMovieFileWriter* newMovieWriter);

	int GetWidth() { return mnWidth; }
	int GetHeight() { return mnHeight; }
	int GetStartFrame() { return mnStartFrame; }
	int GetEndFrame() { return mnEndFrame; }
	float GetTimeLineStartTime() { return mfTLStartTime; }
	float GetTimeLineEndTime() { return mfTLEndTime; }
	float GetEffectiveTLEndTime();
	float GetEffectiveTLEndTime(int, int, float, float);
	int GetTimeLineStartFrame() { return mnTLStartFrame; }
	int GetTimeLineEndFrame() { return mnTLEndFrame; }
	int GetEffectiveTLEndFrame();
	int GetEffectiveTLEndFrame(int, int, int, int);
	float GetFrameRatio() { return mfFrameRatio; }
	float GetTimeRatio() { return mfTimeRatio; }
	int GetNumFrames() { return mframeList.Length(); }

	float GetMovieFrameRate();
	float GetDuration() { return mfDuration; }

	bool SetMovieDimensions(int width, int height);
	void SetPlayback(int nStartFrame, float fFrameRatio)
	{
		mnStartFrame = nStartFrame; mfFrameRatio = fFrameRatio;
	}

	void ReleaseUsedFrameMemory(int frameNumb);
	void ReleaseAllFrameMemory();

	void SetStartFrame(int start) { mnStartFrame = start > -1 ? start : 0; }
	void SetEndFrame(int end) { mnEndFrame = end; }

	void SetTimeLineStartFrame(int start) { mnTLStartFrame = start; }
	void SetTimeLineEndFrame(int end) { mnTLEndFrame = end; }

	void SetTimeLineStartTime(float start) { mfTLStartTime = start; }
	void SetTimeLineEndTime(float end) { mfTLEndTime = end; }

	float SetFrameRatio();
	float SetTimeRatio();

private:

	// private movie members...
	QString msName;
	sesCMovieFormatEnm meFormat;
	anmFImageList mframeList;
	cowListInt mcompletenessList;
	int mnTerminalFrame; // All frames past this point are the same.
	anmFImage* mpCacheFrame; // Hold last frame returned if not cached
	// MUST be allocated by mpReader!!!

	anmFMovieFileReader* mpReader;
	anmFMovieFileWriter* mpWriter;
	int mnWidth;
	int mnHeight;

	float mfDuration;

	// returnedFrame = (int) (mnStartFrame + (requestedFrame * mfFrameRatio) + 0.5f)
	int	mnStartFrame;
	int	mnEndFrame;
	int mnTLStartFrame;
	int mnTLEndFrame;
	float mfTLStartTime;
	float mfTLEndTime;

	float mfFrameRatio;
	float mfTimeRatio;
	//For memory management when size exceeds cache
	int mnPrevFrameNum;
	int mnCurFrameNum;

};

#endif // #ifdef anmFMovie_h