//---------------------------------------------------------------------------

#ifndef FormHx711H
#define FormHx711H
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ExtCtrls.hpp>
#include <stdint.h>
#include <deque>
#include "Hx711Conf.h"
//---------------------------------------------------------------------------
/** HX711 load cell used as a weight scale: tare, two point calibration with a known weight,
	averaging, polarity inversion. Settings (calibration included) are kept in appSettings.hx711
	(Hx711Conf), saved to the main settings file when the application closes.
*/
class TfrmHx711 : public TForm
{
__published:	// IDE-managed Components
	TMemo *memInfo;
	TLabel *lblWeight;
	TButton *btnRead;
	TButton *btnTare;
	TButton *btnCalibrate;
	TLabel *lblKnown;
	TEdit *edKnown;
	TCheckBox *chbAutoRead;
	TLabel *lblInfo;
	TLabel *lblStatus;
	TGroupBox *gbSettings;
	TLabel *lblGain;
	TComboBox *cbGain;
	TLabel *lblUnit;
	TEdit *edUnit;
	TLabel *lblDecimals;
	TComboBox *cbDecimals;
	TLabel *lblAverage;
	TComboBox *cbAverage;
	TButton *btnResetCal;
	TGroupBox *gbSets;
	TComboBox *cbSet;
	TLabel *lblSetName;
	TEdit *edSetName;
	TButton *btnLoadSet;
	TButton *btnStoreSet;
	TCheckBox *chbInvert;
	TTimer *tmrAutoRead;
	void __fastcall btnReadClick(TObject *Sender);
	void __fastcall btnTareClick(TObject *Sender);
	void __fastcall btnCalibrateClick(TObject *Sender);
	void __fastcall btnResetCalClick(TObject *Sender);
	void __fastcall tmrAutoReadTimer(TObject *Sender);
	void __fastcall chbAutoReadClick(TObject *Sender);
	void __fastcall SettingChanged(TObject *Sender);
	void __fastcall btnStoreSetClick(TObject *Sender);
	void __fastcall btnLoadSetClick(TObject *Sender);
	void __fastcall cbSetChange(TObject *Sender);
private:	// User declarations
	std::deque<double> window;	///< last raw readings (averaging window)
	double tare;				///< raw reading of the empty scale (after polarity inversion)
	double scale;				///< units per count
	bool calibrated;
	bool loading;
	double lastMean;
	bool haveMean;

	/** One sample (inverted when polarity inversion is selected), blocks up to timeoutMs */
	bool ReadOne(double &raw, unsigned int timeoutMs = 1000);
	/** Mean of "count" samples (blocking): tare, calibration and the Read button */
	bool ReadMean(unsigned int count, double &mean);
	unsigned int AverageCount(void) const;
	void Refresh(void);
	void LoadSettings(void);
	void ApplySet(const Hx711Set &s);	///< takes the calibration into use
	void CurrentToSet(Hx711Set &s) const;
	void FillSetList(void);
	void SaveSettings(void);
public:		// User declarations
	__fastcall TfrmHx711(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TfrmHx711 *frmHx711;
//---------------------------------------------------------------------------
#endif
