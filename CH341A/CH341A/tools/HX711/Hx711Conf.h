//---------------------------------------------------------------------------

#ifndef Hx711ConfH
#define Hx711ConfH
//---------------------------------------------------------------------------

#include <System.hpp>

namespace Json
{
	class Value;
}

/** One stored calibration (for one load cell / mounting): everything that makes the readings meaningful */
struct Hx711Set
{
	bool used;				///< slot contains a stored calibration
	AnsiString name;
	double tare;			///< raw reading of the empty scale
	double scale;			///< units per count
	bool calibrated;
	AnsiString unit;
	int gain;				///< index: 0 = A/128, 1 = B/32, 2 = A/64
	bool invert;			///< signal polarity inverted

	Hx711Set(void):
		used(false),
		tare(0),
		scale(1),
		calibrated(false),
		unit("g"),
		gain(0),
		invert(false)
	{}

	void fromJson(const Json::Value &jv);
	void toJson(Json::Value &jv) const;
};

/** HX711 scale tool settings, stored in the main settings file (included from Settings.h) */
struct Hx711Conf
{
	enum { SETS = 5 };		///< number of calibration slots

	Hx711Set current;		///< state in use (tare, calibration, unit, gain, polarity)
	AnsiString knownWeight;	///< calibration weight field (text as typed)
	int decimals;			///< 0...3
	int average;			///< index: 0...5 = 1, 2, 4, 8, 16, 32 samples
	bool autoRead;

	Hx711Set sets[SETS];	///< stored calibrations
	int selectedSet;		///< slot selected in the window

	Hx711Conf(void):
		knownWeight("100"),
		decimals(1),
		average(2),
		autoRead(false),
		selectedSet(0)
	{}

	void fromJson(const Json::Value &jv);
	void toJson(Json::Value &jv) const;
};

#endif
