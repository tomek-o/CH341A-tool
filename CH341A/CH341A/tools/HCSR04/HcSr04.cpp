//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "HcSr04.h"
#include "CH341A.h"
#include "Log.h"
#include <vector>
//---------------------------------------------------------------------------
#pragma package(smart_init)

const double HcSr04::DEFAULT_OFFSET_US = 1.5;
const double HcSr04::US_PER_CM = 58.0;

namespace
{
// stream commands, see mCH341A_CMD_UIO_STM_* in CH341DLL.H
const uint8_t CMD_IN = 0x00;
const uint8_t CMD_DIR = 0x40;
const uint8_t CMD_OUT = 0x80;
const uint8_t CMD_US = 0xC0;

const uint8_t TRIG = 0x08;		// D3 = SPI CLK
const uint8_t ECHO_BIT = 0x80;	// D7 = SPI MISO, bit in the IN byte

const unsigned int TRIGGER_COMMANDS = 5;
}

unsigned int HcSr04::SampleCount(void)
{
	return CH341A::UIO_MAX_PACKETS * SAMPLES_PER_PACKET;
}

int HcSr04::Measure(unsigned int delayUs, unsigned int &echoSamples)
{
	echoSamples = 0;
	if (!ch341a.IsOpened())
		return ERR_TRANSPORT;
	if (delayUs < 1)
		delayUs = 1;
	if (delayUs > MAX_DELAY_US)
		delayUs = MAX_DELAY_US;

	enum { PACKETS = CH341A::UIO_MAX_PACKETS };
	uint8_t packets[PACKETS][CH341A::UIO_MAX_COMMANDS];
	const uint8_t *commands[PACKETS];
	unsigned int count[PACKETS];
	for (unsigned int p = 0; p < PACKETS; p++)
	{
		unsigned int n = 0;
		if (p == 0)
		{
			// D3 output (other pins stay inputs), 10 us trigger pulse
			packets[p][n++] = static_cast<uint8_t>(CMD_DIR | TRIG);
			packets[p][n++] = static_cast<uint8_t>(CMD_OUT | 0);
			packets[p][n++] = static_cast<uint8_t>(CMD_OUT | TRIG);
			packets[p][n++] = static_cast<uint8_t>(CMD_US | 10);
			packets[p][n++] = static_cast<uint8_t>(CMD_OUT | 0);
		}
		for (unsigned int i = 0; i < SAMPLES_PER_PACKET; i++)
		{
			packets[p][n++] = CMD_IN;
			packets[p][n++] = static_cast<uint8_t>(CMD_US | delayUs);
		}
		commands[p] = packets[p];
		count[p] = n;
	}

	std::vector<uint8_t> in(SampleCount());
	if (ch341a.UioStreamPackets(commands, count, PACKETS, SAMPLES_PER_PACKET, &in[0]) != 0)
		return ERR_TRANSPORT;

	const unsigned int total = static_cast<unsigned int>(in.size());
	if (in[0] & ECHO_BIT)
		return ERR_ECHO_HIGH;
	unsigned int start = 0;
	while (start < total && !(in[start] & ECHO_BIT))
		start++;
	if (start >= total)
		return ERR_NO_ECHO;
	unsigned int end = start;
	while (end < total && (in[end] & ECHO_BIT))
		end++;
	if (end >= total)
		return ERR_OUT_OF_RANGE;
	echoSamples = end - start;
	return OK;
}

const char *HcSr04::ErrorText(int status)
{
	switch (status)
	{
	case OK: return "OK";
	case ERR_TRANSPORT: return "CH341 is not opened or USB error";
	case ERR_ECHO_HIGH: return "Echo (D7 = MISO) already high at the trigger - previous echo still running or sensor stuck";
	case ERR_NO_ECHO: return "No echo: Echo (D7 = MISO) stays low - check 5 V supply and wiring (Trig = D3 / CLK)";
	case ERR_OUT_OF_RANGE: return "Out of range: no echo within the capture time (increase the sample delay)";
	}
	return "unknown error";
}
