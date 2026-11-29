//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Hx711.h"
#include "CH341A.h"
#include "Log.h"
#include <vector>
//---------------------------------------------------------------------------
#pragma package(smart_init)

namespace
{
// stream commands, see mCH341A_CMD_UIO_STM_* in CH341DLL.H
const uint8_t CMD_IN = 0x00;
const uint8_t CMD_DIR = 0x40;
const uint8_t CMD_OUT = 0x80;

const uint8_t SCK = 0x08;		// D3 = SPI CLK
const uint8_t DOUT_BIT = 0x80;	// D7 = SPI MISO, bit in the IN byte

int Stream(const std::vector<uint8_t> &cmd, unsigned int expectedIn, uint8_t *in)
{
	if (!ch341a.IsOpened())
		return Hx711::ERR_TRANSPORT;
	if (ch341a.UioStream(&cmd[0], static_cast<unsigned int>(cmd.size()), expectedIn, in) != 0)
		return Hx711::ERR_TRANSPORT;
	return Hx711::OK;
}

uint8_t lastIn = 0;		// last IN byte (for the diagnostic message)

/** Drives PD_SCK low (also wakes the HX711 up) and reads the pins: "high" = DOUT level */
int ReadyLevel(bool &high)
{
	std::vector<uint8_t> cmd;
	cmd.push_back(static_cast<uint8_t>(CMD_OUT | 0));
	cmd.push_back(static_cast<uint8_t>(CMD_DIR | SCK));
	cmd.push_back(CMD_IN);
	uint8_t in[CH341A::UIO_MAX_COMMANDS];
	const int status = Stream(cmd, 1, in);
	if (status == Hx711::OK)
	{
		lastIn = in[0];
		high = (in[0] & DOUT_BIT) != 0;
	}
	return status;
}

}

int Hx711::Read(Gain gain, int32_t &value, unsigned int timeoutMs)
{
	const DWORD start = GetTickCount();
	// DOUT goes low when a conversion is ready (10 or 80 samples per second, depending on the RATE pin)
	for (;;)
	{
		bool high = true;
		const int status = ReadyLevel(high);
		if (status != OK)
			return status;
		if (!high)
			break;
		if (GetTickCount() - start > timeoutMs)
		{
			// diagnostics: the same pins read with the ordinary GPIO input command
			uint32_t gpio = 0;
			if (ch341a.GetGpioInputs(gpio) != 0)
				gpio = 0xFFFFFFFFu;
			LOG("HX711: DOUT stays high, UIO stream IN = 0x%02X, CH341GetInput = 0x%08lX\n",
				static_cast<unsigned int>(lastIn), static_cast<unsigned long>(gpio));
			return ERR_NOT_READY;
		}
		Sleep(5);
	}

	const unsigned int total = 24 + static_cast<unsigned int>(gain);
	const unsigned int PULSES_PER_PACKET = 9;	// 3 commands each (SCK high, IN, SCK low)
	uint32_t raw = 0;
	unsigned int done = 0;
	while (done < total)
	{
		std::vector<uint8_t> cmd;
		unsigned int n = total - done;
		if (n > PULSES_PER_PACKET)
			n = PULSES_PER_PACKET;
		for (unsigned int i = 0; i < n; i++)
		{
			cmd.push_back(static_cast<uint8_t>(CMD_OUT | SCK));
			cmd.push_back(CMD_IN);
			cmd.push_back(static_cast<uint8_t>(CMD_OUT | 0));
		}
		uint8_t in[CH341A::UIO_MAX_COMMANDS];
		const int status = Stream(cmd, n, in);
		if (status != OK)
			return status;
		for (unsigned int i = 0; i < n; i++)
		{
			if (done + i < 24)
				raw = (raw << 1) | ((in[i] & DOUT_BIT) ? 1u : 0u);
		}
		done += n;
	}
	// 24 bit two's complement, MSB first: sign extend to 32 bits
	if (raw & 0x800000u)
		raw |= 0xFF000000u;
	value = static_cast<int32_t>(raw);
	return OK;
}

const char *Hx711::ErrorText(int status)
{
	switch (status)
	{
	case OK: return "OK";
	case ERR_TRANSPORT: return "CH341 is not opened or USB error";
	case ERR_NOT_READY: return "HX711 not ready: DOUT (D7 = MISO) stays high - check supply and wiring";
	}
	return "unknown error";
}
