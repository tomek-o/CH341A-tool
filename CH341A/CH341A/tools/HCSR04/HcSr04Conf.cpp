//---------------------------------------------------------------------------


#pragma hdrstop

#include "HcSr04Conf.h"
#include <json/json.h>

//---------------------------------------------------------------------------

#pragma package(smart_init)

void HcSr04Conf::fromJson(const Json::Value &jv)
{
	if (jv.type() != Json::objectValue)
		return;
	jv.getInt("delayUs", delayUs);
	jv.getDouble("periodOffsetUs", periodOffsetUs);
	jv.getBool("calibrated", calibrated);
	jv.getAString("knownDistance", knownDistance);
	jv.getInt("average", average);
	jv.getInt("i2cAddress", i2cAddress);
	jv.getInt("i2cWaitMs", i2cWaitMs);
	jv.getInt("i2cAverage", i2cAverage);
	jv.getBool("i2cAutoRead", i2cAutoRead);

	if (delayUs < 1 || delayUs > 63)
		delayUs = 40;
	if (periodOffsetUs < -20 || periodOffsetUs > 50)
	{
		periodOffsetUs = 1.5;
		calibrated = false;
	}
	if (average < 0 || average > 4)
		average = 2;
	if (i2cAddress < 0x08 || i2cAddress > 0x77)
		i2cAddress = 0x57;
	if (i2cWaitMs < 20 || i2cWaitMs > 1000)
		i2cWaitMs = 120;
	if (i2cAverage < 0 || i2cAverage > 4)
		i2cAverage = 0;
}

void HcSr04Conf::toJson(Json::Value &jv) const
{
	jv = Json::Value(Json::objectValue);
	jv["delayUs"] = delayUs;
	jv["periodOffsetUs"] = periodOffsetUs;
	jv["calibrated"] = calibrated;
	jv["knownDistance"] = knownDistance;
	jv["average"] = average;
	jv["i2cAddress"] = i2cAddress;
	jv["i2cWaitMs"] = i2cWaitMs;
	jv["i2cAverage"] = i2cAverage;
	jv["i2cAutoRead"] = i2cAutoRead;
}
