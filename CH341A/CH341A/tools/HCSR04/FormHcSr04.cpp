//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "FormHcSr04.h"
#include "HcSr04.h"
#include "TabManager.h"
#include "common/BtnController.h"
#include "Settings.h"
#include <stdlib.h>
#include <math.h>
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmHcSr04 *frmHcSr04;

REGISTER_TOOL(TfrmHcSr04, frmHcSr04, 1u << ToolGroupSensors)
//---------------------------------------------------------------------------

namespace
{
enum { CAL_MEASUREMENTS = 10 };		// measurements averaged for calibration
enum { PAUSE_MS = 60 };				// between measurements: let old echoes die out

const unsigned int delays[] = { 10, 20, 30, 40, 50, 63 };	// = cbDelay items

double ToDouble(const AnsiString &s, double def)
{
	if (s.Trim().IsEmpty())
		return def;
	return atof(s.Trim().c_str());
}
}

//---------------------------------------------------------------------------

__fastcall TfrmHcSr04::TfrmHcSr04(TComponent* Owner)
	: TForm(Owner),
	periodOffsetUs(HcSr04::DEFAULT_OFFSET_US),
	calibrated(false),
	loading(false),
	lastSamples(0),
	haveValue(false)
{
	LoadSettings();
	Refresh();
}
//---------------------------------------------------------------------------

void TfrmHcSr04::LoadSettings(void)
{
	loading = true;
	const HcSr04Conf &c = appSettings.hcsr04;
	cbDelay->ItemIndex = 3;
	for (unsigned int i = 0; i < sizeof(delays) / sizeof(delays[0]); i++)
	{
		if (delays[i] == static_cast<unsigned int>(c.delayUs))
			cbDelay->ItemIndex = i;
	}
	periodOffsetUs = c.periodOffsetUs;
	calibrated = c.calibrated;
	edKnown->Text = c.knownDistance;
	cbAverage->ItemIndex = c.average;
	loading = false;
}
//---------------------------------------------------------------------------

/** Copies the state to the main settings (written to the file when the application closes) */
void TfrmHcSr04::SaveSettings(void)
{
	if (loading)
		return;
	HcSr04Conf &c = appSettings.hcsr04;
	c.delayUs = DelayUs();
	c.periodOffsetUs = periodOffsetUs;
	c.calibrated = calibrated;
	c.knownDistance = edKnown->Text;
	c.average = cbAverage->ItemIndex < 0 ? 2 : cbAverage->ItemIndex;
}
//---------------------------------------------------------------------------

unsigned int TfrmHcSr04::DelayUs(void) const
{
	int i = cbDelay->ItemIndex;
	if (i < 0 || i >= static_cast<int>(sizeof(delays) / sizeof(delays[0])))
		i = 3;
	return delays[i];
}
//---------------------------------------------------------------------------

double TfrmHcSr04::PeriodUs(void) const
{
	return DelayUs() + periodOffsetUs;
}
//---------------------------------------------------------------------------

unsigned int TfrmHcSr04::AverageCount(void) const
{
	static const unsigned int counts[] = { 1, 2, 4, 8, 16 };
	int i = cbAverage->ItemIndex;
	if (i < 0 || i > 4)
		i = 2;
	return counts[i];
}
//---------------------------------------------------------------------------

bool TfrmHcSr04::MeasureOne(unsigned int &samples)
{
	const int status = HcSr04::Measure(DelayUs(), samples);
	if (status != HcSr04::OK)
	{
		lblStatus->Caption = HcSr04::ErrorText(status);
		return false;
	}
	return true;
}
//---------------------------------------------------------------------------

bool TfrmHcSr04::MeasureMean(unsigned int count, double &mean)
{
	double sum = 0;
	for (unsigned int i = 0; i < count; i++)
	{
		if (i > 0)
			Sleep(PAUSE_MS);
		unsigned int samples;
		if (!MeasureOne(samples))
			return false;
		sum += samples;
	}
	mean = sum / count;
	return true;
}
//---------------------------------------------------------------------------

void TfrmHcSr04::Refresh(void)
{
	const double period = PeriodUs();
	if (!haveValue)
	{
		lblDistance->Caption = "distance:    --- cm";
	}
	else
	{
		const double cm = lastSamples * period / HcSr04::US_PER_CM;
		AnsiString text;
		text.sprintf("distance: %6.1f cm", cm);
		lblDistance->Caption = text;
	}

	AnsiString range;
	range.sprintf("range up to about %.0f cm, resolution %.2f cm",
		HcSr04::SampleCount() * period / HcSr04::US_PER_CM, period / HcSr04::US_PER_CM);
	lblRange->Caption = range;

	AnsiString info;
	info.sprintf("sample period: %.2f us (%s)", period, calibrated ? "calibrated" : "not calibrated, estimate");
	if (haveValue)
	{
		AnsiString echo;
		echo.sprintf("   echo: %.1f samples = %.0f us", lastSamples, lastSamples * period);
		info += echo;
	}
	lblInfo->Caption = info;
}
//---------------------------------------------------------------------------

void __fastcall TfrmHcSr04::btnReadClick(TObject *Sender)
{
	BtnController btnCtrl(btnRead);
	double mean;
	if (!MeasureMean(AverageCount(), mean))
		return;
	window.clear();
	lastSamples = mean;
	haveValue = true;
	lblStatus->Caption = "OK";
	Refresh();
}
//---------------------------------------------------------------------------

void __fastcall TfrmHcSr04::tmrAutoReadTimer(TObject *Sender)
{
	if (!Showing)
		return;
	tmrAutoRead->Enabled = false;
	unsigned int samples;
	if (MeasureOne(samples))
	{
		window.push_back(samples);
		const unsigned int n = AverageCount();
		while (window.size() > n)
			window.pop_front();
		double sum = 0;
		for (size_t i = 0; i < window.size(); i++)
			sum += window[i];
		lastSamples = sum / static_cast<double>(window.size());
		haveValue = true;
		lblStatus->Caption = "OK";
		Refresh();
	}
	if (chbAutoRead->Checked)
		tmrAutoRead->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TfrmHcSr04::chbAutoReadClick(TObject *Sender)
{
	window.clear();
	tmrAutoRead->Enabled = chbAutoRead->Checked;
	SaveSettings();
}
//---------------------------------------------------------------------------

void __fastcall TfrmHcSr04::btnCalibrateClick(TObject *Sender)
{
	BtnController btnCtrl(btnCalibrate);
	const double known = ToDouble(edKnown->Text, 0);
	if (known <= 0)
	{
		lblStatus->Caption = "Enter the distance to the target (cm, greater than 0) first";
		return;
	}
	double mean;
	if (!MeasureMean(CAL_MEASUREMENTS, mean))
		return;
	if (mean < 5)
	{
		lblStatus->Caption = "Echo too short for calibration: use a target further away";
		return;
	}
	const double period = known * HcSr04::US_PER_CM / mean;
	const double offset = period - DelayUs();
	if (offset < -0.5 * DelayUs() || offset > 50)
	{
		AnsiString text;
		text.sprintf("Calibration rejected: sample period would be %.2f us with %u us delay - check the distance and the target", period, DelayUs());
		lblStatus->Caption = text;
		return;
	}
	periodOffsetUs = offset;
	calibrated = true;
	window.clear();
	lastSamples = mean;
	haveValue = true;
	SaveSettings();
	AnsiString text;
	text.sprintf("Calibrated: sample period %.2f us (delay + %.2f us)", period, offset);
	lblStatus->Caption = text;
	Refresh();
}
//---------------------------------------------------------------------------

void __fastcall TfrmHcSr04::btnResetCalClick(TObject *Sender)
{
	periodOffsetUs = HcSr04::DEFAULT_OFFSET_US;
	calibrated = false;
	SaveSettings();
	lblStatus->Caption = "Calibration cleared";
	Refresh();
}
//---------------------------------------------------------------------------

void __fastcall TfrmHcSr04::SettingChanged(TObject *Sender)
{
	if (loading)
		return;
	if (Sender == cbDelay)
	{
		// the per-sample overhead (offset) is kept, the echo width in samples changes
		window.clear();
		haveValue = false;
		if (calibrated)
			lblStatus->Caption = "Sample delay changed: calibrate again for best accuracy";
	}
	while (window.size() > AverageCount())
		window.pop_front();
	SaveSettings();
	Refresh();
}
//---------------------------------------------------------------------------
