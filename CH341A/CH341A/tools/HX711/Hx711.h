//---------------------------------------------------------------------------

#ifndef Hx711H
#define Hx711H
//---------------------------------------------------------------------------

#include <stdint.h>

/** \file
	HX711 24-bit load cell ADC read with the CH341A UIO stream.

	Wiring: HX711 PD_SCK -> D3 (SPI CLK), HX711 DOUT -> D7 (SPI MISO).
	The HX711 is not SPI: PD_SCK is pulsed with stream OUT commands (D3 is an output, the other
	pins stay inputs) and DOUT is sampled with stream IN commands. PD_SCK must not stay high for
	more than 60 us (the HX711 powers down), a stream command takes only a few us, so every
	clock pulse is sent as one high / sample / low command triple inside one stream packet.
	A packet holds at most CH341A::UIO_MAX_COMMANDS command bytes, so the 24 data clocks plus
	1..3 gain clocks are sent in several packets; PD_SCK is low between them (not critical).
*/
class Hx711
{
public:
	enum Gain	///< = number of clock pulses after the 24 data bits (selects the channel and gain for the NEXT conversion)
	{
		GAIN_A128 = 1,
		GAIN_B32 = 2,
		GAIN_A64 = 3
	};
	enum ErrorCode
	{
		OK = 0,
		ERR_TRANSPORT = -1,
		ERR_NOT_READY = -2	///< DOUT stays high: no conversion (no power, wrong wiring, or powered down)
	};

	/** Waits (up to timeoutMs) for DOUT low, then reads one 24 bit sample as signed value.
		The \a gain applies to the next conversion, so the first sample after a gain change
		still comes from the previous setting. */
	static int Read(Gain gain, int32_t &value, unsigned int timeoutMs = 1000);

	static const char *ErrorText(int status);
};
//---------------------------------------------------------------------------
#endif
