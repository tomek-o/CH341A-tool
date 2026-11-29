//---------------------------------------------------------------------------


#pragma hdrstop

#include "Hx711Conf.h"
#include <json/json.h>

//---------------------------------------------------------------------------

#pragma package(smart_init)

void Hx711Set::fromJson(const Json::Value &jv)
{
	if (jv.type() != Json::objectValue)
		return;
	jv.getBool("used", used);
	jv.getAString("name", name);
	jv.getDouble("tare", tare);
	jv.getDouble("scale", scale);
	jv.getBool("calibrated", calibrated);
	jv.getAString("unit", unit);
	jv.getInt("gain", gain);
	jv.getBool("invert", invert);

	if (scale == 0)
		calibrated = false;
	if (gain < 0 || gain > 2)
		gain = 0;
}

void Hx711Set::toJson(Json::Value &jv) const
{
	jv = Json::Value(Json::objectValue);
	jv["used"] = used;
	jv["name"] = name;
	jv["tare"] = tare;
	jv["scale"] = scale;
	jv["calibrated"] = calibrated;
	jv["unit"] = unit;
	jv["gain"] = gain;
	jv["invert"] = invert;
}

void Hx711Conf::fromJson(const Json::Value &jv)
{
	if (jv.type() != Json::objectValue)
		return;
	current.fromJson(jv["current"]);
	jv.getAString("knownWeight", knownWeight);
	jv.getInt("decimals", decimals);
	jv.getInt("average", average);
	jv.getBool("autoRead", autoRead);
	jv.getInt("selectedSet", selectedSet);

	const Json::Value &list = jv["sets"];
	if (list.type() == Json::arrayValue)
	{
		for (unsigned int i = 0; i < static_cast<unsigned int>(SETS) && i < list.size(); i++)
			sets[i].fromJson(list[i]);
	}

	if (decimals < 0 || decimals > 3)
		decimals = 1;
	if (average < 0 || average > 5)
		average = 2;
	if (selectedSet < 0 || selectedSet >= SETS)
		selectedSet = 0;
}

void Hx711Conf::toJson(Json::Value &jv) const
{
	jv = Json::Value(Json::objectValue);
	current.toJson(jv["current"]);
	jv["knownWeight"] = knownWeight;
	jv["decimals"] = decimals;
	jv["average"] = average;
	jv["autoRead"] = autoRead;
	jv["selectedSet"] = selectedSet;

	Json::Value list(Json::arrayValue);
	for (int i = 0; i < SETS; i++)
	{
		Json::Value item;
		sets[i].toJson(item);
		list.append(item);
	}
	jv["sets"] = list;
}
