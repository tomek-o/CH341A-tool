//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "FormHx711.h"
#include "Hx711.h"
#include "TabManager.h"
#include "common/BtnController.h"
#include "Settings.h"
#include <stdlib.h>
#include <math.h>
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmHx711 *frmHx711;

REGISTER_TOOL(TfrmHx711, frmHx711, 1u << ToolGroupSensors)
//---------------------------------------------------------------------------

namespace
{
enum { CAL_SAMPLES = 10 };			// samples averaged for tare and calibration

double ToDouble(const AnsiString &s, double def)
{
	if (s.Trim().IsEmpty())
		return def;
	return atof(s.Trim().c_str());
}

AnsiString FromDouble(double v)
{
	return AnsiString().sprintf("%.9g", v);
}
}

//---------------------------------------------------------------------------

__fastcall TfrmHx711::TfrmHx711(TComponent* Owner)
	: TForm(Owner),
	tare(0),
	scale(1),
	calibrated(false),
	loading(false),
	lastMean(0),
	haveMean(false)
{
	LoadSettings();
	Refresh();
}
//---------------------------------------------------------------------------

void TfrmHx711::ApplySet(const Hx711Set &c)
{
	tare = c.tare;
	scale = c.scale;
	calibrated = c.calibrated;
	edUnit->Text = c.unit;
	cbGain->ItemIndex = c.gain;
	chbInvert->Checked = c.invert;
	window.clear();
	haveMean = false;
}
//---------------------------------------------------------------------------

void TfrmHx711::FillSetList(void)
{
	const int selected = cbSet->ItemIndex;
	cbSet->Items->Clear();
	for (int i = 0; i < Hx711Conf::SETS; i++)
	{
		const Hx711Set &s = appSettings.hx711.sets[i];
		AnsiString text;
		text.sprintf("%d: ", i + 1);
		if (s.used)
			text += s.name.IsEmpty() ? AnsiString("(no name)") : s.name;
		else
			text += "(empty)";
		cbSet->Items->Add(text);
	}
	cbSet->ItemIndex = selected < 0 ? 0 : selected;
}
//---------------------------------------------------------------------------

void TfrmHx711::LoadSettings(void)
{
	loading = true;
	const Hx711Conf &c = appSettings.hx711;
	ApplySet(c.current);
	edKnown->Text = c.knownWeight;
	cbDecimals->ItemIndex = c.decimals;
	cbAverage->ItemIndex = c.average;
	chbAutoRead->Checked = c.autoRead;
	FillSetList();
	cbSet->ItemIndex = c.selectedSet;
	edSetName->Text = c.sets[cbSet->ItemIndex].name;
	tmrAutoRead->Enabled = chbAutoRead->Checked;
	loading = false;
}
//---------------------------------------------------------------------------

/** Copies the state to the main settings (written to the file when the application closes) */
void TfrmHx711::SaveSettings(void)
{
	if (loading)
		return;
	Hx711Conf &c = appSettings.hx711;
	CurrentToSet(c.current);
	c.knownWeight = edKnown->Text;
	c.decimals = cbDecimals->ItemIndex;
	c.average = cbAverage->ItemIndex;
	c.autoRead = chbAutoRead->Checked;
	c.selectedSet = cbSet->ItemIndex < 0 ? 0 : cbSet->ItemIndex;
}
//---------------------------------------------------------------------------

void TfrmHx711::CurrentToSet(Hx711Set &s) const
{
	s.tare = tare;
	s.scale = scale;
	s.calibrated = calibrated;
	s.unit = edUnit->Text;
	s.gain = cbGain->ItemIndex < 0 ? 0 : cbGain->ItemIndex;
	s.invert = chbInvert->Checked;
}
//---------------------------------------------------------------------------

void __fastcall TfrmHx711::btnStoreSetClick(TObject *Sender)
{
	const int i = cbSet->ItemIndex;
	if (i < 0)
		return;
	Hx711Set &s = appSettings.hx711.sets[i];
	CurrentToSet(s);
	s.name = edSetName->Text.Trim();
	s.used = true;
	FillSetList();
	SaveSettings();
	lblStatus->Caption = AnsiString().sprintf("Stored as set %d", i + 1);
}
//---------------------------------------------------------------------------

void __fastcall TfrmHx711::btnLoadSetClick(TObject *Sender)
{
	const int i = cbSet->ItemIndex;
	if (i < 0)
		return;
	const Hx711Set &s = appSettings.hx711.sets[i];
	if (!s.used)
	{
		lblStatus->Caption = AnsiString().sprintf("Set %d is empty", i + 1);
		return;
	}
	loading = true;
	ApplySet(s);
	loading = false;
	SaveSettings();
	lblStatus->Caption = AnsiString().sprintf("Loaded set %d", i + 1);
	Refresh();
}
//---------------------------------------------------------------------------

void __fastcall TfrmHx711::cbSetChange(TObject *Sender)
{
	const int i = cbSet->ItemIndex;
	if (i >= 0)
		edSetName->Text = appSettings.hx711.sets[i].name;
	SaveSettings();
}
//---------------------------------------------------------------------------

unsigned int TfrmHx711::AverageCount(void) const
{
	static const unsigned int counts[] = { 1, 2, 4, 8, 16, 32 };
	int i = cbAverage->ItemIndex;
	if (i < 0 || i > 5)
		i = 2;
	return counts[i];
}
//---------------------------------------------------------------------------

bool TfrmHx711::ReadOne(double &raw, unsigned int timeoutMs)
{
	Hx711::Gain gain = Hx711::GAIN_A128;
	switch (cbGain->ItemIndex)
	{
	case 1: gain = Hx711::GAIN_B32; break;
	case 2: gain = Hx711::GAIN_A64; break;
	}
	int32_t value = 0;
	const int status = Hx711::Read(gain, value, timeoutMs);
	if (status != Hx711::OK)
	{
		lblStatus->Caption = Hx711::ErrorText(status);
		return false;
	}
	raw = static_cast<double>(value);
	if (chbInvert->Checked)
		raw = -raw;
	return true;
}
//---------------------------------------------------------------------------

bool TfrmHx711::ReadMean(unsigned int count, double &mean)
{
	double sum = 0;
	ReadOne(sum);	// drop the first sample: after a gain change it is still from the previous setting
	sum = 0;
	for (unsigned int i = 0; i < count; i++)
	{
		double raw;
		if (!ReadOne(raw))
			return false;
		sum += raw;
	}
	mean = sum / count;
	return true;
}
//---------------------------------------------------------------------------

void TfrmHx711::Refresh(void)
{
	const AnsiString unit = edUnit->Text;
	// fixed width font, fixed field widths: values stay in the same columns
	//   raw:       -123456 counts
	//   weight:     1234.5 g
	const int decimals = cbDecimals->ItemIndex < 0 ? 1 : cbDecimals->ItemIndex;
	AnsiString rawText, weightText;
	if (!haveMean)
	{
		rawText.sprintf("raw:    %9s counts", "---");
		weightText.sprintf("weight: %9s", "---");
	}
	else
	{
		rawText.sprintf("raw:    %9.0f counts", lastMean);
		if (calibrated)
		{
			double w = (lastMean - tare) * scale;
			if (fabs(w) < 0.5 * pow(10.0, -decimals))
				w = 0;	// no "-0.0"
			weightText.sprintf("weight: %9.*f %s", decimals, w, unit.c_str());
		}
		else
			weightText.sprintf("weight: %9s", "n/a");
	}
	lblWeight->Caption = rawText + "\r\n" + weightText;

	AnsiString info;
	info.sprintf("tare: %.1f counts   scale: ", tare);
	if (calibrated)
		info += FromDouble(scale) + " " + unit + "/count";
	else
		info += "not calibrated";
	lblInfo->Caption = info;
}
//---------------------------------------------------------------------------

void __fastcall TfrmHx711::btnTareClick(TObject *Sender)
{
	BtnController btnCtrl(btnTare);
	double mean;
	if (!ReadMean(CAL_SAMPLES, mean))
		return;
	tare = mean;
	window.clear();
	lastMean = mean;
	haveMean = true;
	SaveSettings();
	lblStatus->Caption = "Tare set";
	Refresh();
}
//---------------------------------------------------------------------------

void __fastcall TfrmHx711::btnCalibrateClick(TObject *Sender)
{
	BtnController btnCtrl(btnCalibrate);
	const double known = ToDouble(edKnown->Text, 0);
	if (known <= 0)
	{
		lblStatus->Caption = "Enter the known weight (greater than 0) first";
		return;
	}
	double mean;
	if (!ReadMean(CAL_SAMPLES, mean))
		return;
	const double counts = mean - tare;
	if (fabs(counts) < 100)
	{
		lblStatus->Caption = "Too little change from the tare: put the known weight on the scale (and tare the empty scale first)";
		return;
	}
	scale = known / counts;
	calibrated = true;
	window.clear();
	lastMean = mean;
	haveMean = true;
	SaveSettings();
	lblStatus->Caption = "Calibrated: " + FromDouble(scale) + " " + edUnit->Text + "/count";
	Refresh();
}
//---------------------------------------------------------------------------

void __fastcall TfrmHx711::btnResetCalClick(TObject *Sender)
{
	scale = 1;
	tare = 0;
	calibrated = false;
	window.clear();
	haveMean = false;
	SaveSettings();
	lblStatus->Caption = "Tare and calibration cleared";
	Refresh();
}
//---------------------------------------------------------------------------

void __fastcall TfrmHx711::SettingChanged(TObject *Sender)
{
	if (loading)
		return;
	if (Sender == cbGain || Sender == chbInvert)
	{
		// different channel / gain / sign: old readings, tare and scale do not apply
		window.clear();
		haveMean = false;
		lblStatus->Caption = "Gain / polarity changed: tare and calibrate again";
	}
	while (window.size() > AverageCount())
		window.pop_front();
	SaveSettings();
	Refresh();
}
//---------------------------------------------------------------------------

void __fastcall TfrmHx711::btnReadClick(TObject *Sender)
{
	BtnController btnCtrl(btnRead);
	// single reading: fresh average of the selected number of samples
	double mean;
	if (!ReadMean(AverageCount(), mean))
		return;
	window.clear();
	lastMean = mean;
	haveMean = true;
	lblStatus->Caption = "OK";
	Refresh();
}
//---------------------------------------------------------------------------

void __fastcall TfrmHx711::tmrAutoReadTimer(TObject *Sender)
{
	if (!Showing)
		return;
	tmrAutoRead->Enabled = false;
	double raw;
	if (ReadOne(raw, 300))	// short timeout: the user interface is blocked meanwhile
	{
		window.push_back(raw);
		const unsigned int n = AverageCount();
		while (window.size() > n)
			window.pop_front();
		double sum = 0;
		for (size_t i = 0; i < window.size(); i++)
			sum += window[i];
		lastMean = sum / static_cast<double>(window.size());
		haveMean = true;
		lblStatus->Caption = "OK";
		Refresh();
	}
	if (chbAutoRead->Checked)
		tmrAutoRead->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TfrmHx711::chbAutoReadClick(TObject *Sender)
{
	tmrAutoRead->Enabled = chbAutoRead->Checked;
	SaveSettings();
}
//---------------------------------------------------------------------------
