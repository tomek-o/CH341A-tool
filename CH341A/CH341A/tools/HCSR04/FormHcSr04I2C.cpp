//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "FormHcSr04I2C.h"
#include "CH341A.h"
#include "TabManager.h"
#include "Settings.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmHcSr04I2C *frmHcSr04I2C;

REGISTER_TOOL(TfrmHcSr04I2C, frmHcSr04I2C, 1u << ToolGroupSensors)
//---------------------------------------------------------------------------

namespace
{
const uint8_t CMD_START = 0x01;
const uint32_t MAX_VALID_UM = 6000000;	// beyond the sensor range: no echo

const unsigned int FIRST_ADDRESS = 0x08;	// = cbAddress item 0
const unsigned int LAST_ADDRESS = 0x77;

const unsigned int waits[] = { 100, 120, 150, 200 };	// = cbWait items
}

//---------------------------------------------------------------------------

__fastcall TfrmHcSr04I2C::TfrmHcSr04I2C(TComponent* Owner)
	: TForm(Owner),
	state(ST_IDLE),
	remaining(0),
	lastUm(0),
	haveValue(false),
	loading(false)
{
	for (unsigned int a = FIRST_ADDRESS; a <= LAST_ADDRESS; a++)
	{
		AnsiString text;
		text.sprintf("0x%02X (%3u)", a, a);
		cbAddress->Items->Add(text);
	}
	LoadSettings();
	if (chbAutoRead->Checked)
	{
		state = ST_START;
		btnRead->Enabled = false;
		tmrStep->Interval = 50;
		tmrStep->Enabled = true;
	}
	RefreshGui();
}
//---------------------------------------------------------------------------

void TfrmHcSr04I2C::LoadSettings(void)
{
	loading = true;
	const HcSr04Conf &c = appSettings.hcsr04;
	cbAddress->ItemIndex = c.i2cAddress - static_cast<int>(FIRST_ADDRESS);	// range checked in HcSr04Conf
	cbWait->ItemIndex = 1;
	for (unsigned int i = 0; i < sizeof(waits) / sizeof(waits[0]); i++)
	{
		if (waits[i] == static_cast<unsigned int>(c.i2cWaitMs))
			cbWait->ItemIndex = i;
	}
	cbAverage->ItemIndex = c.i2cAverage;
	chbAutoRead->Checked = c.i2cAutoRead;
	loading = false;
}
//---------------------------------------------------------------------------

/** Copies the state to the main settings (written to the file when the application closes) */
void TfrmHcSr04I2C::SaveSettings(void)
{
	if (loading)
		return;
	HcSr04Conf &c = appSettings.hcsr04;
	uint8_t address;
	if (Address(address))
		c.i2cAddress = address;
	c.i2cWaitMs = WaitMs();
	c.i2cAverage = cbAverage->ItemIndex < 0 ? 0 : cbAverage->ItemIndex;
	c.i2cAutoRead = chbAutoRead->Checked;
}
//---------------------------------------------------------------------------

bool TfrmHcSr04I2C::Address(uint8_t &address)
{
	const int i = cbAddress->ItemIndex;
	if (i < 0 || i > static_cast<int>(LAST_ADDRESS - FIRST_ADDRESS))
		return false;
	address = static_cast<uint8_t>(FIRST_ADDRESS + i);
	return true;
}
//---------------------------------------------------------------------------

unsigned int TfrmHcSr04I2C::WaitMs(void) const
{
	int i = cbWait->ItemIndex;
	if (i < 0 || i >= static_cast<int>(sizeof(waits) / sizeof(waits[0])))
		i = 1;
	return waits[i];
}
//---------------------------------------------------------------------------

unsigned int TfrmHcSr04I2C::AverageCount(void) const
{
	static const unsigned int counts[] = { 1, 2, 4, 8, 16 };
	int i = cbAverage->ItemIndex;
	if (i < 0 || i > 4)
		i = 0;
	return counts[i];
}
//---------------------------------------------------------------------------

/** Sends the start command; the result is read by the timer after the measurement time */
void TfrmHcSr04I2C::Start(void)
{
	state = ST_IDLE;
	if (!ch341a.IsOpened())
	{
		lblStatus->Caption = "CH341 is not opened!";
		return;
	}
	uint8_t address;
	if (!Address(address))
	{
		lblStatus->Caption = "Select the I2C address";
		return;
	}
	if (ch341a.GetI2CSpeed() != CH341AConf::I2C_SPEED_20K)
	{
		lblStatus->Caption = "CH341 I2C speed must be configured as 20 kHz!";
		return;
	}	
#if 0
	// CH341StreamI2C (I2CWriteBytes) does not report a missing ACK: check the address first
    // ... but don't check address here - otherwise sensor returns 00 00 00
	if (ch341a.I2CCheckDev(address) != 0)
	{
		AnsiString text;
		text.sprintf("No ACK at 0x%02X: check I2C mode (M1/M2 pads), SDA/SCL wiring and pull-ups", address);
		lblStatus->Caption = text;
		return;
	}
#endif
	const uint8_t cmd = CMD_START;
	if (ch341a.I2CWriteBytes(address, &cmd, 1) != 0)
	{
		lblStatus->Caption = "I2C write failed";
		return;
	}
	state = ST_READ;
	tmrStep->Interval = WaitMs();
	tmrStep->Enabled = true;
}
//---------------------------------------------------------------------------

void TfrmHcSr04I2C::ReadResult(void)
{
	state = ST_IDLE;
	uint8_t address;
	if (!Address(address))
		return;
	uint8_t buf[3] = {0};
	if (ch341a.I2CReadBytes(address, buf, sizeof(buf)) != 0)
	{
		lblStatus->Caption = "I2C read failed";
		return;
	}
	const uint32_t um = (static_cast<uint32_t>(buf[0]) << 16) | (static_cast<uint32_t>(buf[1]) << 8) | buf[2];
	AnsiString info;
	info.sprintf("raw: %02X %02X %02X = %lu um", buf[0], buf[1], buf[2], static_cast<unsigned long>(um));
	lblInfo->Caption = info;
	if (um == 0xFFFFFFu)
	{
		// released bus: the sensor did not answer the read (busy or disconnected)
		lblStatus->Caption = "No answer to the read (FF FF FF): increase the measurement time or check the wiring";
		return;
	}
	if (um == 0 || um > MAX_VALID_UM)
	{
		lblStatus->Caption = "No valid echo (out of range or no target)";
		return;
	}
	window.push_back(um);
	while (window.size() > AverageCount())
		window.pop_front();
	double sum = 0;
	for (size_t i = 0; i < window.size(); i++)
		sum += window[i];
	lastUm = sum / static_cast<double>(window.size());
	haveValue = true;
	lblStatus->Caption = "OK";
	RefreshGui();
}
//---------------------------------------------------------------------------

/** Schedules the next measurement (continuous reading or averaged single reading) */
void TfrmHcSr04I2C::Next(void)
{
	if (remaining > 0)
		remaining--;
	if (chbAutoRead->Checked || remaining > 0)
	{
		state = ST_START;
		tmrStep->Interval = 20;
		tmrStep->Enabled = true;
	}
	else
	{
		btnRead->Enabled = true;
	}
}
//---------------------------------------------------------------------------

void TfrmHcSr04I2C::RefreshGui(void)
{
	if (!haveValue)
	{
		lblDistance->Caption = "distance:    --- cm";
		return;
	}
	AnsiString text;
	text.sprintf("distance: %6.1f cm", lastUm / 10000.0);
	lblDistance->Caption = text;
}
//---------------------------------------------------------------------------

void __fastcall TfrmHcSr04I2C::btnReadClick(TObject *Sender)
{
	if (state != ST_IDLE)
		return;
	window.clear();
	remaining = AverageCount();
	btnRead->Enabled = false;
	Start();
	if (state == ST_IDLE)
	{
		remaining = 0;
		btnRead->Enabled = true;
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmHcSr04I2C::tmrStepTimer(TObject *Sender)
{
	tmrStep->Enabled = false;
	switch (state)
	{
	case ST_START:
		Start();
		if (state == ST_IDLE)
		{
			// failed: keep retrying in continuous mode, give up on a single reading
			remaining = 0;
			if (chbAutoRead->Checked)
			{
				state = ST_START;
				tmrStep->Interval = 500;
				tmrStep->Enabled = true;
			}
			else
				btnRead->Enabled = true;
		}
		break;
	case ST_READ:
		ReadResult();
		Next();
		break;
	default:
		break;
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmHcSr04I2C::chbAutoReadClick(TObject *Sender)
{
	if (loading)
		return;
	SaveSettings();
	if (chbAutoRead->Checked && state == ST_IDLE)
	{
		window.clear();
		btnRead->Enabled = false;
		state = ST_START;
		tmrStep->Interval = 20;
		tmrStep->Enabled = true;
	}
	// when unchecked, the measurement in progress finishes and Next() stops
}
//---------------------------------------------------------------------------

void __fastcall TfrmHcSr04I2C::SettingChanged(TObject *Sender)
{
	if (loading)
		return;
	if (Sender == cbAddress)
		window.clear();
	while (window.size() > AverageCount())
		window.pop_front();
	SaveSettings();
}
//---------------------------------------------------------------------------
