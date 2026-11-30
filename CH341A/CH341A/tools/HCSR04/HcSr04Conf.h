//---------------------------------------------------------------------------

#ifndef HcSr04ConfH
#define HcSr04ConfH
//---------------------------------------------------------------------------

#include <System.hpp>

namespace Json
{
	class Value;
}

/** HC-SR04 tool settings, stored in the main settings file (included from Settings.h) */
struct HcSr04Conf
{
	int delayUs;				///< delay per Echo sample, 1...63 us
	double periodOffsetUs;		///< sample period = delayUs + periodOffsetUs (set by calibration)
	bool calibrated;
	AnsiString knownDistance;	///< calibration distance field in cm (text as typed)
	int average;				///< index: 0...4 = 1, 2, 4, 8, 16 measurements

	// I2C mode window (RCWL-9300D and similar)
	int i2cAddress;				///< 7-bit, 0x57 by default
	int i2cWaitMs;				///< time between the start command and reading the result
	int i2cAverage;				///< index: 0...4 = 1, 2, 4, 8, 16 measurements
	bool i2cAutoRead;

	HcSr04Conf(void):
		delayUs(40),
		periodOffsetUs(1.5),
		calibrated(false),
		knownDistance("50"),
		average(2),
		i2cAddress(0x57),
		i2cWaitMs(120),
		i2cAverage(0),
		i2cAutoRead(false)
	{}

	void fromJson(const Json::Value &jv);
	void toJson(Json::Value &jv) const;
};

#endif
