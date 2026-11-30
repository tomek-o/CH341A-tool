//---------------------------------------------------------------------------

#ifndef FormHcSr04H
#define FormHcSr04H
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ExtCtrls.hpp>
#include <deque>
//---------------------------------------------------------------------------
/** HC-SR04 ultrasonic distance sensor with the trigger/echo interface (Trig = D3 / CLK,
	Echo = D7 / MISO), sampled with a CH341A UIO stream. The sample period is calibrated
	against a known distance; settings are kept in appSettings.hcsr04 (HcSr04Conf).
*/
class TfrmHcSr04 : public TForm
{
__published:	// IDE-managed Components
	TMemo *memInfo;
	TGroupBox *gbSettings;
	TLabel *lblDelay;
	TComboBox *cbDelay;
	TLabel *lblRange;
	TLabel *lblAverage;
	TComboBox *cbAverage;
	TButton *btnRead;
	TCheckBox *chbAutoRead;
	TLabel *lblDistance;
	TLabel *lblStatus;
	TLabel *lblInfo;
	TGroupBox *gbCalibration;
	TLabel *lblKnown;
	TEdit *edKnown;
	TButton *btnCalibrate;
	TButton *btnResetCal;
	TTimer *tmrAutoRead;
	void __fastcall btnReadClick(TObject *Sender);
	void __fastcall chbAutoReadClick(TObject *Sender);
	void __fastcall tmrAutoReadTimer(TObject *Sender);
	void __fastcall btnCalibrateClick(TObject *Sender);
	void __fastcall btnResetCalClick(TObject *Sender);
	void __fastcall SettingChanged(TObject *Sender);
private:	// User declarations
	std::deque<unsigned int> window;	///< last echo widths in samples (averaging window)
	double periodOffsetUs;
	bool calibrated;
	bool loading;
	double lastSamples;					///< mean echo width in samples
	bool haveValue;

	unsigned int DelayUs(void) const;
	double PeriodUs(void) const;
	unsigned int AverageCount(void) const;
	/** One measurement in samples; shows the error in the status line */
	bool MeasureOne(unsigned int &samples);
	/** Mean of count measurements (blocking) */
	bool MeasureMean(unsigned int count, double &mean);
	void Refresh(void);
	void LoadSettings(void);
	void SaveSettings(void);
public:		// User declarations
	__fastcall TfrmHcSr04(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TfrmHcSr04 *frmHcSr04;
//---------------------------------------------------------------------------
#endif
