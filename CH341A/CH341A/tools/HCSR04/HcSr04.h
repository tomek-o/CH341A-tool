//---------------------------------------------------------------------------

#ifndef HcSr04H
#define HcSr04H
//---------------------------------------------------------------------------

#include <stdint.h>

/** \file
	HC-SR04 ultrasonic distance sensor (trigger/echo interface) read with the CH341A UIO stream.

	Wiring: HC-SR04 Trig <- D3 (SPI CLK), HC-SR04 Echo -> D7 (SPI MISO, input-only).
	The sensor needs 5 V: set the CH341A jumper to 5 V (or use a 1k/2k divider on Echo at 3.3 V).

	One measurement is a single CH341WriteRead call with UIO_MAX_PACKETS stream packets executed
	back to back by the CH341. The first packet raises Trig for 10 us, then every packet samples
	Echo SAMPLES_PER_PACKET times as [IN, delay] command pairs. The echo pulse width is the number
	of consecutive high samples times the sample period; the period is the delay plus the command
	execution time (and short pauses between USB packets), so it has to be calibrated against a
	known distance for accurate results.
*/
class HcSr04
{
public:
	enum
	{
		SAMPLES_PER_PACKET = 12,	///< [IN, delay] pairs per packet (24 commands + 5 trigger commands in the first one)
		MAX_DELAY_US = 63			///< longest single delay command
	};
	enum ErrorCode
	{
		OK = 0,
		ERR_TRANSPORT = -1,
		ERR_ECHO_HIGH = -2,		///< Echo already high when sampling starts (previous echo or stuck sensor)
		ERR_NO_ECHO = -3,		///< Echo never went high (no power, wrong wiring, 3.3 V supply)
		ERR_OUT_OF_RANGE = -4	///< Echo still high at the end of the capture
	};

	/** Number of Echo samples in one measurement */
	static unsigned int SampleCount(void);

	/** Triggers one measurement and returns the echo pulse width in samples.
		\param delayUs delay per sample, 1...MAX_DELAY_US
	*/
	static int Measure(unsigned int delayUs, unsigned int &echoSamples);

	/** Sample period estimate before calibration */
	static double DefaultPeriodUs(unsigned int delayUs) {
		return delayUs + DEFAULT_OFFSET_US;
	}
	static const double DEFAULT_OFFSET_US;	///< execution time of the IN + delay commands (estimate)
	static const double US_PER_CM;			///< echo time per cm of distance (sound goes there and back)

	static const char *ErrorText(int status);
};
//---------------------------------------------------------------------------
#endif
